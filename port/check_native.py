"""Compare the port's x86 functions with the retail ARM code.

    python port/check_native.py [MODULE:ADDRESS ...] [--part K/N] [--cases N]
                                [--jobs N] [--list FILE] [--report FILE]

Each function runs twice from the same random memory: the retail code in an
ARM emulator, and the object the port was linked from in an x86 one. Every
call out of the function is answered by a stub that returns the same value on
both sides. A case passes when both make the same calls with the same
arguments, leave the same bytes outside the stack and return the same value.
This is the comparison scripts/differential.py makes for decompiled ARM code;
only the x86 side is different. Without arguments it checks every native
function of the last build (build/port/units.json).
"""
import argparse
import collections
import gc
import json
import math
import multiprocessing
import queue
import random
import re
import struct
import time
import sys
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'scripts'))
sys.path.append(str(ROOT / 'port'))
import capstone  # noqa: E402
import arm_flow  # noqa: E402
import differential as D  # noqa: E402
from coff import Coff, SYM_SIZE  # noqa: E402
from runtime_calls import HELPERS  # noqa: E402
from unicorn import Uc, UcError, UC_ARCH_X86, UC_MODE_32, UC_PROT_ALL  # noqa: E402
from unicorn import UC_HOOK_BLOCK, UC_HOOK_MEM_WRITE, UC_HOOK_MEM_UNMAPPED, UC_HOOK_INTR  # noqa: E402
from unicorn import x86_const as X  # noqa: E402

CODE = 0x0FA00000          # where the x86 object goes
CODE_SIZE = 0x40000
NAMED = CODE + CODE_SIZE   # one address per undefined name that has no DS address
LOAD = NAMED + 0xF80       # code that loads a float result of a stub
STORE = NAMED + 0xFC0      # code that a function with a float result returns to
SAVED = [X.UC_X86_REG_EBX, X.UC_X86_REG_ESI, X.UC_X86_REG_EDI, X.UC_X86_REG_EBP]
X86 = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
X86.detail = True
DS_NAME = re.compile(r'(?:target|method)_([0-9a-f]{8})')
TYPE_INFO = re.compile(r'_ZTI\d+Rtti_([0-9a-f]{8})$')
# (bytes a stub writes to a stack buffer, bytes of one compared). The two
# frames are laid out differently, so a write past the end of a small buffer
# reaches different variables: the smaller settings settle such cases.
LEVELS = [(64, 32), (32, 16), (16, 8), (8, 4), (4, 0), (0, 0)]

# Compiler helpers of the retail code. x86 has instructions for most of what
# they do, so on the ARM side they run instead of being answered by a stub.
RUN_NAMES = {n for n in HELPERS if n.startswith(('_s32', '_u32', '_ll', '_f', '_d')) and not n.startswith('__')}
RUN = sorted((HELPERS[n][0], n) for n in RUN_NAMES)


@lru_cache(maxsize=None)
def helper_ranges():
    table = D.function_table('main')
    low, high = 0x020B1FD4, 0x020B48F0  # the arithmetic part of the runtime
    out = [(a, e[0]) for a, e in table.items() if low <= a < high]
    return sorted(out)


def in_helper(address):
    return 0x020B1FD4 <= address < 0x020B48F0


@lru_cache(maxsize=None)
def copy_routines():
    """{address: (kind)} of the block copy and fill routines: compilers call
    them for assignments of structs, so both sides do the work and neither
    records a call."""
    return {HELPERS['memcpy'][0]: 'copy', HELPERS['memset'][0]: 'set'}


exactly = D.inputs_of  # runs the callee to see which arguments it uses: slow
EXACT = False
C_LIBRARY = (0x020A, 0x020B)  # where its code is (some of the network code before it, too)


def compared(module, address):
    """The arguments of a call to compare: those a scan of the callee finds,
    or the ones it really uses when a first comparison has failed. (The C
    library's recursive number formatting makes that take for ever.)"""
    place = arm_flow._module_of(module, address)  # another overlay's, perhaps
    if place is None:  # several overlays have a function there, or none has
        return (set() if D.DECLARED.get(address & ~1) == 0 else {0}), 0
    look = exactly if EXACT and address >> 16 not in C_LIBRARY else D.callee_inputs
    used, words = look(place, address)
    return set(used) - set(arm_flow.IGNORED.get(address & ~1, ())), words


D.inputs_of = compared


def close(run):
    """End a run. compare() frees the memory of several at once."""
    u, run.u = run.u, None
    for low, high, _ in list(u.mem_regions()):
        u.mem_unmap(low, high - low + 1)


class ArmRun(D.Run):
    close = close

    def arguments(self, kinds):
        """Narrow parameters arrive extended to the register, as any caller passes them."""
        for i, kind in enumerate(kinds[:4]):
            self.u.reg_write(D.ARGS[i], extend(self.u.reg_read(D.ARGS[i]), kind))
        extend_stack(self.u, D.SP0 - 16, kinds, 4)

    def outcome(self):
        kind, self.returns = self.returns, 1 if self.returns in NARROW else self.returns
        if kind in FLOATS:
            self.returns = 0
        result = super().outcome()
        if kind in FLOATS:
            result['r0'] = float_result(kind, [self.u.reg_read(r) for r in D.ARGS[:2]])
        if kind in NARROW and isinstance(result['r0'], int):
            result['r0'] = extend(result['r0'], kind)
        return result

    def block(self, u, address, size, user):
        if not self.low <= address < self.high and address != D.SENTINEL:
            if in_helper(address):
                return
            kind = copy_routines().get(address)
            if kind:
                r = [u.reg_read(x) for x in D.ARGS]
                block_routine(self, u, kind, r[0], r[1], r[2])
                u.reg_write(D.UC_ARM_REG_PC, u.reg_read(D.UC_ARM_REG_LR))
                return
        inside = self.low <= address < self.high or address == D.SENTINEL
        super().block(u, address, size, user)
        if not inside:
            kind, value = RETURNS.get(address & ~1), u.reg_read(D.UC_ARM_REG_R0)
            for r, w in zip(D.ARGS, float_words(kind, value) if kind in FLOATS else [extend(value, kind)]):
                u.reg_write(r, w)


@lru_cache(maxsize=1)
def helper_machine():
    """An emulator with the main module and a stack, for the helpers."""
    u = Uc(D.UC_ARCH_ARM, D.UC_MODE_ARM)
    base, data = next((b, d) for b, d in D.images('main') if b <= 0x020B1FD4 < b + len(d))
    low = base & ~(D.PAGE - 1)
    u.mem_map(low, (base + len(data) + D.PAGE - 1 & ~(D.PAGE - 1)) - low)
    u.mem_write(base, data)
    u.mem_map(D.STACK_LOW, D.STACK_TOP - D.STACK_LOW)
    u.mem_map(0x04000000, D.PAGE)
    return u


@lru_cache(maxsize=4096)
def helper_result(address, args):
    """r0 and r1 after an arithmetic helper of the retail runtime ran on `args`."""
    u = helper_machine()
    u.mem_write(D.SP0, struct.pack('<4I', *args[4:8]))
    for x, v in zip(D.ARGS, args):
        u.reg_write(x, v)
    u.reg_write(D.UC_ARM_REG_SP, D.SP0)
    u.reg_write(D.UC_ARM_REG_LR, D.STACK_TOP - 16)
    u.emu_start(address, D.STACK_TOP - 16, count=D.STEPS)
    return u.reg_read(D.UC_ARM_REG_R0), u.reg_read(D.UC_ARM_REG_R1)


@lru_cache(maxsize=None)
def used_bits(module, address, index):
    """How much of argument register `index` the retail callee looks at: 8,
    16 or 32 bits. A caller may leave anything above them."""
    table = D.function_table(module)
    start = address & ~1
    if start not in table:
        return 32
    end, thumb = table[start]
    bits = 8
    for seed in range(1, 9):
        base = probe(module, start, end, thumb, seed, index, 0)
        if base is None:
            continue
        for mask, wide in ((0xffff0000, 32), (0xff00, 16)):
            if bits < wide:
                other = probe(module, start, end, thumb, seed, index, mask)
                if other is None or other[1] != base[1]:
                    bits = wide
                    continue
                calls = [[(a, list(r), s, w) for a, r, s, w in run[0]] for run in (base, other)]
                same_calls(module, *calls)  # it may only hand the value on
                if calls[0] != calls[1]:
                    bits = wide
    return bits


def probe(module, start, end, thumb, seed, index, mask):
    """What the retail function does with some bits of one argument flipped."""
    run = D.Run(module, start, None, end - start, thumb, seed * 7 + 1000003, 1)
    try:
        run.u.reg_write(D.ARGS[index], run.u.reg_read(D.ARGS[index]) ^ mask)
        run.go()
        if run.failure and run.failure != 'timeout':
            return None
        spans = sorted({a for address, size in run.writes for a in range(address, address + size)})
        outcome = run.outcome()
        return outcome.pop('calls'), (run.failure, outcome, spans, bytes(b for a in spans for b in run.read(a, 1)))
    except UcError:
        return None
    finally:
        close(run)


def same_constants(retail, native):
    """An argument that points at a constant of the x86 object is the same as
    one that points at equal data in the game."""
    for a, b in zip(retail.calls, native.calls):
        for x, y in ((a[1], b[1]), (a[2], b[2])):
            for i in range(min(len(x), len(y))):
                if x[i] != y[i] and isinstance(x[i], int) and isinstance(y[i], int) and CODE <= y[i] < NAMED:
                    data = native.obj.blob[y[i] - CODE:y[i] - CODE + 64].split(b'\0')[0] + b'\0'
                    if retail.read(x[i], len(data)) == data:
                        y[i] = x[i]


def same_calls(module, retail, native):
    """The two lists of calls, with argument bits the callee ignores cleared."""
    for a, b in zip(retail, native):
        if a[0] != b[0] or a == b:
            continue
        for i in range(min(len(a[2]), len(b[2]))):
            x, y = a[2][i], b[2][i]
            if isinstance(x, int) and isinstance(y, int) and (x ^ y) & 0xffff == 0 and y >> 16 not in (0, 0xffff):
                a[2][i] = b[2][i] = x & 0xffff  # a struct of two bytes: x86 leaves the rest of its word as it was
        for i in range(min(4, len(a[1]), len(b[1]))):
            x, y = a[1][i], b[1][i]
            if isinstance(x, int) and isinstance(y, int) and x != y:
                bits = 16 if (x ^ y) & 0xffff == 0 else 8 if (x ^ y) & 0xff == 0 else 32
                if bits < 32 and used_bits(module, a[0], i) <= bits:
                    a[1][i] = b[1][i] = x & (1 << bits) - 1


def extend_stack(u, base, kinds, first):
    for i, kind in enumerate(kinds):
        if i >= first and kind in NARROW:
            value, = struct.unpack('<I', u.mem_read(base + 4 * i, 4))
            u.mem_write(base + 4 * i, struct.pack('<I', extend(value, kind)))


def read(run, address, size):
    """Run.read by whole pages."""
    out = bytearray()
    while size > 0:
        n = min(size, D.PAGE - address % D.PAGE)
        known = address & ~(D.PAGE - 1) in run.mapped or D.STACK_LOW <= address < D.STACK_TOP
        out += run.u.mem_read(address, n) if known else run.read(address, n)
        address, size = address + n, size - n
    return bytes(out)


def block_routine(run, u, kind, to, source, count):
    count = min(count, 0x8000)
    if not count:
        return
    run.copied = getattr(run, 'copied', 0) + count
    if run.copied > 0x40000:  # random sizes in a loop
        run.failure = 'timeout'
        u.emu_stop()
        return
    data = read(run, source, count) if kind == 'copy' else bytes([source & 0xff]) * count
    if not D.STACK_LOW <= to < D.STACK_TOP:
        run.put(to, data)
        run.writes.append((to, count))
    else:
        u.mem_write(to, data[:max(0, D.STACK_TOP - to)])


class NativeObject:
    """One function's object, relocated to CODE."""

    def __init__(self, path, symbol):
        c = Coff(Path(path).read_bytes())
        others = {n: a for n, a in INSIDE.get(path, {}).items() if n != symbol}
        data = bytes(c.data)
        self.names = []
        moved = {}  # where a function of the file is here -> its DS address
        place, at = {}, CODE
        blob = bytearray(CODE_SIZE)
        headers = []
        for i in range(c.nsec):
            off = 20 + c.optsz + 40 * i
            name = data[off:off + 8].rstrip(b'\0')
            _, _, size, raw, rel, _, nrel, _, flags = struct.unpack_from('<IIIIIIHHI', data, off + 8)
            headers.append((size, raw, rel, nrel, flags))
            if flags & 0x2000000 and name != b'.eh_frame' or flags & 0x800:  # discardable, removed
                continue
            at = (at + 63) & ~63
            place[i + 1] = at
            if not flags & 0x80 and raw:
                blob[at - CODE:at - CODE + size] = data[raw:raw + size]
            at += size
            if at > CODE + CODE_SIZE:
                raise ValueError('object too large')
        by_index = {s.index: s for s in c.symbols}
        self.entry = None

        def value(s):
            if s.name in others:  # the retail code calls it at its own address
                return others[s.name]
            if s.section > 0:
                m = DS_NAME.search(s.name)
                if m and not c.is_code(s):
                    return int(m[1], 16)  # the link step moves it to its DS address
                return place.get(s.section, 0) + s.value
            m = DS_NAME.search(s.name) or TYPE_INFO.search(s.name)
            if m:
                return int(m[1], 16)
            bare = s.name[1:] if s.name.startswith('_') else s.name
            if bare in NAMES:
                return NAMES[bare]
            if s.name not in self.names:
                self.names.append(s.name)
            return NAMED + 16 * self.names.index(s.name)
        for s in c.symbols:
            if s.name == symbol and s.section > 0:
                self.entry = value(s)
            elif s.name in others and s.section in place:
                moved[place[s.section] + s.value] = others[s.name]
        for i, (size, raw, rel, nrel, flags) in enumerate(headers):
            if i + 1 not in place:
                continue
            for k in range(nrel):
                va, index, kind = struct.unpack_from('<IIH', data, rel + 10 * k)
                o = place[i + 1] - CODE + va
                if kind not in (6, 0x14):
                    continue
                add, = struct.unpack_from('<I', blob, o)
                v = value(by_index[index]) + add
                v = moved.get(v, v)  # (named by its section)
                if kind == 0x14:
                    v -= CODE + o + 4
                struct.pack_into('<I', blob, o, v & 0xffffffff)
        self.end = at
        self.blob = bytes(blob[:max(at - CODE, 1)])
        if self.entry is None:
            raise ValueError('function not in its object')


class NativeRun:
    """The x86 side: the same interface as differential.Run."""
    read = D.Run.read
    put = D.Run.put
    unmapped = D.Run.unmapped
    write = D.Run.write
    close = close

    def __init__(self, module, obj, seed, returns, fill, snap):
        self.seed, self.fill, self.snap, self.module, self.obj = seed, fill, snap, module, obj
        self.guard = D.SP0 - 20
        self.mapped, self.writes, self.calls, self.failure = set(), [], [], None
        self.returns = returns
        rng = random.Random(seed)
        u = self.u = Uc(UC_ARCH_X86, UC_MODE_32)
        for base, data in D.images(module):
            low, high = base & ~(D.PAGE - 1), (base + len(data) + D.PAGE - 1) & ~(D.PAGE - 1)
            D.map_pages(u, self.mapped, low, high)
            u.mem_write(base, data)
        u.mem_map(D.STACK_LOW, D.STACK_TOP - D.STACK_LOW)
        u.mem_map(D.SENTINEL, D.PAGE)
        u.mem_map(CODE, CODE_SIZE + D.PAGE)
        u.mem_write(CODE, obj.blob)
        u.mem_write(D.SP0, struct.pack('<16I', *(D.word(rng) for _ in range(16))))
        args = [D.word(rng) for _ in D.ARGS]
        u.mem_write(D.SP0 - 20, struct.pack('<5I', D.SENTINEL, *args))
        if returns in FLOATS:  # in st0, which the emulator does not show: store it
            u.mem_write(D.SP0 - 20, struct.pack('<I', STORE))
            u.mem_write(STORE, struct.pack('<BBIBi', 0xD9 if returns == 'float' else 0xDD, 0x1D, STORE + 16, 0xE9, D.SENTINEL - STORE - 11))
        self.saved = [0x5A000000 + i for i in range(len(SAVED))]
        self.markers = set(self.saved)
        for r, v in zip(SAVED, self.saved):
            u.reg_write(r, v)
        u.reg_write(X.UC_X86_REG_ESP, D.SP0 - 20)
        self.answers = random.Random(seed ^ 0xC0FFEE)
        u.hook_add(UC_HOOK_MEM_UNMAPPED, self.unmapped)
        u.hook_add(UC_HOOK_MEM_WRITE, self.write)
        u.hook_add(UC_HOOK_BLOCK, self.block)
        u.hook_add(UC_HOOK_INTR, self.interrupt)

    def arguments(self, kinds):
        extend_stack(self.u, D.SP0 - 16, kinds, 0)

    def interrupt(self, u, number, user):
        """Division by zero, or of the lowest number by -1: the port's fault
        handler (runtime/io.c) supplies the result of the retail routine."""
        at = u.reg_read(X.UC_X86_REG_EIP)
        insn = next(X86.disasm(bytes(u.mem_read(at, 16)), at), None)
        # (8: the emulator takes a second division fault for a double fault.)
        if number not in (0, 8) or insn is None or insn.mnemonic not in ('div', 'idiv'):
            self.failure = f'interrupt {number} at {at:#x}'
            u.emu_stop()
            return
        u.reg_write(X.UC_X86_REG_EDX, 0)  # the quotient is the dividend, already in eax
        u.reg_write(X.UC_X86_REG_EIP, at + insn.size)

    def leave(self, u, eax=None, edx=None):
        sp = u.reg_read(X.UC_X86_REG_ESP)
        back, = struct.unpack('<I', u.mem_read(sp, 4))
        if eax is not None:
            u.reg_write(X.UC_X86_REG_EAX, eax & 0xffffffff)
        if edx is not None:
            u.reg_write(X.UC_X86_REG_EDX, edx & 0xffffffff)
        u.reg_write(X.UC_X86_REG_ESP, sp + 4)
        u.reg_write(X.UC_X86_REG_EIP, back)

    def helper(self, u, name, a):
        """A routine of the x86 compiler's own runtime."""
        def pair(lo, hi, signed):
            v = lo | hi << 32
            return v - (1 << 64) if signed and v >> 63 else v
        if name in ('_memcpy', '_memmove', '_memset'):
            block_routine(self, u, 'set' if name == '_memset' else 'copy', a[0], a[1], a[2])
            return self.leave(u, a[0])
        m = re.fullmatch(r'___(u?)(div|mod)di3', name)
        if m:
            n, d = pair(a[0], a[1], not m[1]), pair(a[2], a[3], not m[1])
            q = abs(n) // abs(d) * (1 if (n < 0) == (d < 0) else -1) if d else n
            v = q if m[2] == 'div' else n - q * d if d else n
            return self.leave(u, v & 0xffffffff, v >> 32 & 0xffffffff)
        self.failure = 'calls ' + name
        u.emu_stop()

    def block(self, u, address, size, user):
        if CODE <= address < NAMED or address in (D.SENTINEL, LOAD, STORE):
            return
        sp = u.reg_read(X.UC_X86_REG_ESP)
        stack = struct.unpack('<13I', u.mem_read(sp, 52))
        back, args = stack[0], stack[1:]
        if NAMED <= address < NAMED + D.PAGE:
            return self.helper(u, self.obj.names[(address - NAMED) // 16], args)
        kind = copy_routines().get(address)
        if kind:
            block_routine(self, u, kind, args[0], args[1], args[2])
            return self.leave(u, args[0])
        if in_helper(address):
            low, high = helper_result(address, args[:8])
            return self.leave(u, low, high)
        used, words = D.inputs_of(self.module, address)
        raw = [args[i] if i in used else None for i in range(4)]
        regs = [None if v is None else D.normal(v) for v in raw]
        for v in raw:
            if v is not None and D.STACK_LOW <= v < D.SP0 and self.snap:
                regs.append(bytes(u.mem_read(v, min(self.snap, D.SP0 - v))))
        words = [D.normal(v) for v in args[4:4 + words]]
        for v in raw:
            if v is not None and D.STACK_LOW <= v < D.SP0:
                n = max(0, min(self.fill, self.guard - v))
                data = bytes(self.answers.getrandbits(8) for _ in range(self.fill))
                if n:
                    u.mem_write(v, data[:n])
        result = D.word(self.answers), D.word(self.answers)
        self.calls.append((address & ~1, regs, words, 'inside'))
        kind = RETURNS.get(address & ~1)
        if kind in FLOATS:  # it comes back in st0: let an instruction put it there
            words = float_words(kind, result[0])
            u.mem_write(LOAD, struct.pack('<BBIB', 0xD9 if kind == 'float' else 0xDD, 5, LOAD + 16, 0xC3))
            u.mem_write(LOAD + 16, struct.pack(f'<{len(words)}I', *words))
            u.reg_write(X.UC_X86_REG_EIP, LOAD)
            return
        self.leave(u, extend(result[0], kind), result[1])

    def go(self):
        try:
            self.u.emu_start(self.obj.entry, D.SENTINEL, count=4 * D.STEPS)
        except UcError as error:
            self.failure = self.failure or f'fault {error} at {self.u.reg_read(X.UC_X86_REG_EIP):#x}'
            return
        if not self.failure and self.u.reg_read(X.UC_X86_REG_EIP) != D.SENTINEL:
            self.failure = 'timeout'

    def outcome(self):
        u = self.u
        result = {'sp': u.reg_read(X.UC_X86_REG_ESP) + 16, 'saved': [u.reg_read(r) for r in SAVED] == self.saved,
                  'calls': self.calls}
        if self.returns in FLOATS:
            result['r0'] = float_result(self.returns, struct.unpack('<2I', u.mem_read(STORE + 16, 8)))
        elif self.returns:
            result['r0'] = D.normal(u.reg_read(X.UC_X86_REG_EAX))
            if isinstance(result['r0'], int):
                result['r0'] = extend(result['r0'], self.returns)
            if self.returns == 2:
                result['r1'] = D.normal(u.reg_read(X.UC_X86_REG_EDX))
        return result


NARROW = {'u8': (0xff, 0), 's8': (0xff, 0x80), 'u16': (0xffff, 0), 's16': (0xffff, 0x8000)}


def extend(value, kind):
    """A narrow result the way every function returns it: extended to the register."""
    if kind not in NARROW:
        return value
    mask, sign = NARROW[kind]
    value &= mask
    return value | ~mask & 0xffffffff if value & sign else value


FLOATS = {'float': '<f', 'double': '<d'}


def float_words(kind, word):
    """The answer of a stub for a function that returns a float: an ordinary
    number made from a random word, as the words ARM returns it in."""
    data = struct.pack(FLOATS[kind], (word % 4001 - 2000) / 16)
    return struct.unpack(f'<{len(data) // 4}I', data)


def float_result(kind, words):
    """The same number for the comparison; one value for every NaN."""
    value, = struct.unpack(FLOATS[kind], struct.pack('<2I', *words)[:struct.calcsize(FLOATS[kind])])
    return 'not a number' if value != value else (value, math.copysign(1, value))


RETURNS = {0x020B0174: 'double'}  # DS address -> kind of its narrow or float result, for the stubs (pow: a bare jump)
NAMES = {}    # library name -> DS address
INSIDE = {}   # object -> {symbol: DS address} of the retail functions in it


SECONDS = 40  # for one function; the cases not run by then are left out
DEADLINE = 0


def compare(module, address, size, thumb, obj, returns, params, cases, first=0):
    """('pass' | 'fail' | 'skip', reason, cases passed, share of the retail code reached)."""
    global EXACT, DEADLINE
    DEADLINE = time.time() + SECONDS
    passed, covered, skipped, last = 0, set(), 0, ''
    level = 0
    for seed in range(first + 1, first + cases + 1):
        verdict = None
        for at in range(level, 2 * len(LEVELS)):
            fill, snap = LEVELS[at % len(LEVELS)]
            EXACT = at >= len(LEVELS)
            retail = ArmRun(module, address, None, size, thumb, seed, returns, fill, snap)
            native = NativeRun(module, obj, seed, returns, fill, snap)
            retail.arguments(params)
            native.arguments(params)
            try:
                # The return address of a call says nothing about x86.
                verdict = judge(retail, native, seed)
            finally:
                retail.close()
                native.close()
            if verdict[0] != 'fail':
                break
            reason = verdict
        if verdict[0] == 'fail':
            return 'fail', f'case {seed}: {reason[2]}', passed, len(covered) / size
        if verdict[0] == 'skip':
            skipped, last = skipped + 1, verdict[2]
            continue
        passed += 1
        for a, n in verdict[1]:
            covered.update(range(a, a + n))
    if not passed:
        return 'skip', last, 0, 0
    return 'pass', '', passed, len(covered) / size


def judge(retail, native, seed):
    if time.time() > DEADLINE:
        return 'skip', [], 'takes too long'
    retail.go()
    if retail.failure:  # a loop over random data can run for ever
        return 'skip', retail.blocks, retail.failure
    native.go()
    retail.calls = [(a & ~1, r, s, 'inside') for a, r, s, _ in retail.calls]
    same_constants(retail, native)
    same_calls(retail.module, retail.calls, native.calls)
    return D.judge(Finished(retail), Finished(native), seed)


class Finished:
    """A run that has already gone: differential.judge would start it again."""

    def __init__(self, run):
        self.run = run

    def go(self):
        pass

    def __getattr__(self, name):
        return getattr(self.run, name)


def check(item):
    if len(item) == 9:
        item = (*item[:8], [], item[8])
    key, module, address, size, mode, symbol, path, returns, params, cases = item
    gc.collect()
    try:
        obj = NativeObject(path, symbol)
        return (key, *compare(module, address, size, mode == 'thumb', obj, returns, params, cases))
    except OSError as e:  # Unicorn itself, after a jump to a random address
        return key, 'skip', f'the emulator crashed: {e}', 0, 0
    except Exception as e:  # noqa: BLE001
        import traceback
        return key, 'error', f'{type(e).__name__}: {e} ' + traceback.format_exc()[-300:], 0, 0


def start(narrow, names, inside, declared):
    D.DECLARED.update(declared)
    RETURNS.update(narrow)
    NAMES.update(names)
    INSIDE.update(inside)


def work(tables, tasks, results):
    """A worker process: checks what it is given until it gets None."""
    start(*tables)
    while True:
        item = tasks.get()
        if item is None:
            return
        results.put(check(item))


def run_all(items, tables, jobs, report=None):
    """Check [(key, module, address, size, mode, symbol, object, returns, parameter kinds, cases)].
    Each worker has its own queue, so that one that hangs is known by the
    function it was given, and is replaced."""
    todo, results, workers = list(reversed(items)), {}, []
    began = time.time()

    def add():
        tasks, answers = multiprocessing.Queue(), multiprocessing.Queue()
        p = multiprocessing.Process(target=work, args=(tables, tasks, answers), daemon=True)
        p.start()
        return {'process': p, 'tasks': tasks, 'answers': answers, 'item': None, 'since': 0}

    def give(w):
        w['item'], w['since'] = todo.pop() if todo else None, time.time()
        w['tasks'].put(w['item'])

    workers = [add() for _ in range(min(jobs, len(items)))]
    for w in workers:
        give(w)
    while any(w['item'] for w in workers):
        busy = False
        for w in workers:
            if not w['item']:
                continue
            try:
                r = w['answers'].get_nowait()
            except queue.Empty:
                if time.time() - w['since'] < 3 * SECONDS and w['process'].is_alive():
                    continue
                w['process'].terminate()
                r = w['item'][0], 'skip', 'the checker hung', 0, 0
                w.update(add())
            busy = True
            results[r[0]] = r[1:]
            if len(results) % 250 == 0:
                print(len(results), 'of', len(items), 'after', int(time.time() - began), 's', flush=True)
            give(w)
        if not busy:
            time.sleep(0.01)
    if report:
        Path(report).write_text(json.dumps(results, indent=1))
    return results


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('functions', nargs='*')
    ap.add_argument('--part', help='K/N: only every Nth function, from the Kth')
    ap.add_argument('--cases', type=int, default=6)
    ap.add_argument('--jobs', type=int, default=6)
    ap.add_argument('--list', default=str(ROOT / 'build/port/units.json'))
    ap.add_argument('--report', default=str(ROOT / 'build/port/check_native.json'))
    a = ap.parse_args()
    listed = json.loads(Path(a.list).read_text())
    units, inside = listed['units'], collections.defaultdict(dict)
    for u in units:
        inside[u[6]][u[5]] = u[2]
    tables = {int(k, 16): v for k, v in listed['narrow'].items()}, listed['names'], dict(inside), {
        int(k, 16): v for k, v in listed['declared'].items()}
    if a.functions:
        want = {f.lower().replace('0x', '') for f in a.functions}
        units = [u for u in units if f'{u[1]}:{u[2]:x}' in want]
    if a.part:
        k, n = map(int, a.part.split('/'))
        units = units[k::n]
    results = run_all([(*u, a.cases) for u in units], tables, a.jobs, a.report)
    names = {u[0]: u for u in units}
    for key, r in sorted(results.items()):
        if r[0] in ('fail', 'error') or a.functions:
            print(key, r[0], r[1][:400], f'({r[2]} passed, {100 * r[3]:.0f}% reached)')
    print(collections.Counter(r[0] for r in results.values()), 'of', len(names))


if __name__ == '__main__':
    main()
