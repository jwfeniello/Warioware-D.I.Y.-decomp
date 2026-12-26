"""What a call leaves in the argument registers, read from the retail code.

A function on ARM gets its first four arguments in r0-r3. Decompiled C can
call a function with fewer arguments than it takes and still give the retail
bytes, because the register already holds the right value: often the caller's
own argument, untouched. On x86 the arguments are on the stack, so the port
has to pass such a value itself. The two questions it needs answered are

    needed(module, address, exact)     which arguments does the callee read?
    call_values(module, start, size)   what does each call pass in r0-r3?
"""
import struct
import sys
from functools import lru_cache
from pathlib import Path
from threading import Lock

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'scripts'))
import differential  # noqa: E402

UNKNOWN = None
LEFT = ('left', 0)
PC, LR, SP, IP = 15, 14, 13, 12


@lru_cache(maxsize=None)
def _module_of(module, address):
    """The module whose function a call from `module` reaches: its own or the
    always-loaded ones, else the one overlay that has a function there."""
    if (address & ~1) in differential.function_table(module):
        return module
    others = [m.name for m in differential.modules('usa') if any(a == address & ~1 for _, _, _, a in m.symbols)]
    return others[0] if len(others) == 1 else None


_PROBE = Lock()
# Parameters a function only passes on to one that never uses them.
IGNORED = {0x02016860: (1, 2)}  # UploadTileLayer


@lru_cache(maxsize=None)
def needed(module, address, exact=False):
    """The argument words the function at `address` reads: 0-3 are registers,
    4 and up the stack. The quick answer follows every path and can name too
    many; `exact` also runs the function with each register changed (see
    differential.inputs_of). A function nothing is known about reads all four."""
    module = _module_of(module, address)
    if module is None:
        return frozenset(range(4))
    ignored = IGNORED.get(address & ~1, ())
    with _PROBE:  # the scan keeps half-finished entries while it recurses
        used, words = (differential.inputs_of if exact else differential.callee_inputs)(module, address)
    return frozenset(used) - frozenset(ignored) | frozenset(range(4, 4 + words))


def _expand(w):
    """The immediate operand of a data processing instruction."""
    rot = (w >> 8 & 15) * 2
    v = w & 0xff
    return ((v >> rot) | (v << (32 - rot))) & 0xffffffff if rot else v


def _registers(w):
    return [i for i in range(16) if w >> i & 1]


def pool_addresses(module, start, size):
    """The addresses of data and code among the constants an ARM function
    loads from its literal pool."""
    data = differential.image_bytes(module, start, size)
    words = struct.unpack(f'<{size // 4}I', data[:size // 4 * 4])
    pool = set()
    for i, w in enumerate(words):
        if w & 0x0f7f0000 == 0x051f0000:  # ldr rX, [pc, #n]
            at = i + 2 + (1 if w >> 23 & 1 else -1) * (w & 0xfff) // 4
            if 0 <= at < len(words) and 0x01ff8000 <= words[at] < 0x02400000:
                pool.add(words[at])
    return sorted(pool)


@lru_cache(maxsize=None)
def call_values(module, start, size):
    """[(call address, target, [r0..r3], [stack words 0..3])] in address order
    for the ARM function at `start`. A value is ('in', i): the caller's own
    argument i, ('const', n), ('ret', call address): what that call returned,
    LEFT: whatever that call left in a register that is not its result; no
    caller relies on it. Or None. Targets reached through a register are left out."""
    data = differential.image_bytes(module, start, size)
    if data is None or start & 3:
        return []
    words = struct.unpack(f'<{size // 4}I', data[:size // 4 * 4])
    end = start + len(words) * 4
    entry = {r: UNKNOWN for r in range(16)}
    entry.update({i: ('in', i) for i in range(4)})
    entry[SP] = ('sp', 0)
    # Stack slots are kept under ('slot', offset from the entry sp).
    states = {start: entry}
    work = [start]
    calls = {}
    rounds = 0

    def after(target, pc):
        """r0-r3 after a call. A 64-bit result, mostly of the arithmetic
        helpers of the runtime, takes r1 too."""
        wide = not target or 0x020B1FD4 <= target < 0x020B48F0
        return {0: ('ret', pc), 1: UNKNOWN if wide else LEFT, 2: LEFT, 3: LEFT}

    def reach(at, state):
        if not start <= at < end:
            return
        old = states.get(at)
        if old is None:
            states[at] = dict(state)
            work.append(at)
            return
        new = {k: old.get(k) if old.get(k) == state.get(k) else UNKNOWN for k in set(old) | set(state)}
        if any(new.get(k) != old.get(k) for k in new):
            states[at] = new
            work.append(at)

    while work and rounds < 200000:
        rounds += 1
        pc = work.pop()
        s = dict(states[pc])
        w = words[(pc - start) // 4]
        cond = w >> 28
        always = cond == 14
        before = s if always else dict(s)
        nxt = True

        def put(r, v):
            s[r] = v if always or s.get(r) == v else UNKNOWN

        def call(target):
            sp = s[SP]
            out = []
            for k in range(4):
                out.append(s.get(('slot', sp[1] + 4 * k)) if sp else UNKNOWN)
            calls[pc] = (target, [s[r] for r in range(4)], out)

        if cond == 15:
            if (w & 0x0e000000) == 0x0a000000:  # blx imm (Thumb)
                call(pc + 8 + (((w & 0xffffff) ^ 0x800000) - 0x800000) * 4 + (w >> 23 & 2))
                for r in (0, 1, 2, 3, IP, LR):
                    s[r] = UNKNOWN
                s[0] = ('ret', pc)
        elif (w & 0x0e000000) == 0x0a000000:
            target = pc + 8 + (((w & 0xffffff) ^ 0x800000) - 0x800000) * 4
            if w >> 24 & 1:
                call(target)
                for r in (0, 1, 2, 3, IP, LR):
                    s[r] = UNKNOWN
                if always:
                    s.update(after(target, pc))
            elif start <= target < end:
                reach(target, s)
                nxt = not always
            else:
                call(target)  # a tail call
                nxt = not always
        elif (w & 0x0ffffff0) in (0x012fff10, 0x012fff30):  # bx, blx
            v = s[w & 15]
            if (w & 15) != LR and v and v[0] == 'const':
                call(v[1])
            if (w & 0x20):
                for r in (0, 1, 2, 3, IP, LR):
                    s[r] = UNKNOWN
                if always:
                    s.update(after(v[1] if v and v[0] == 'const' else 0, pc))
            else:
                nxt = not always
        elif (w & 0x0e000000) == 0x08000000:  # ldm, stm
            rn = w >> 16 & 15
            regs = _registers(w & 0xffff)
            base = s[rn]
            load, up, pre, wb = w >> 20 & 1, w >> 23 & 1, w >> 24 & 1, w >> 21 & 1
            count = 4 * len(regs)
            low = None
            if base and base[0] == 'sp':
                low = base[1] + (4 if pre else 0) if up else base[1] - count + (0 if pre else 4)
            for i, r in enumerate(regs):
                slot = ('slot', low + 4 * i) if low is not None else None
                if load:
                    put(r, before.get(slot) if slot else UNKNOWN)
                elif slot:
                    s[slot] = before[r] if always else UNKNOWN
            if wb and not (load and rn in regs):
                put(rn, ('sp', base[1] + (count if up else -count)) if low is not None else UNKNOWN)
            if load and PC in regs:
                nxt = not always
        elif (w & 0x0c000000) == 0x04000000:  # ldr, str
            rn, rd = w >> 16 & 15, w >> 12 & 15
            load, byte, up, pre, wb = w >> 20 & 1, w >> 22 & 1, w >> 23 & 1, w >> 24 & 1, w >> 21 & 1
            imm = None if w >> 25 & 1 else (w & 0xfff) * (1 if up else -1)
            base = s[rn]
            slot = None
            if base and base[0] == 'sp' and imm is not None:
                slot = ('slot', base[1] + (imm if pre else 0))
            if load:
                v = UNKNOWN
                if rn == PC and imm is not None and not byte:
                    lit = differential.image_bytes(module, pc + 8 + imm, 4)
                    if lit:
                        v = ('const', int.from_bytes(lit, 'little'))
                elif slot and not byte:
                    v = s.get(slot)
                    if v is None and slot not in s and slot[1] >= 0:
                        v = ('in', 4 + slot[1] // 4)
                put(rd, v)
                if rd == PC:
                    nxt = not always
            elif slot:
                s[slot] = before[rd] if always and not byte else UNKNOWN
            if not pre or wb:
                put(rn, ('sp', base[1] + imm) if base and base[0] == 'sp' and imm is not None else UNKNOWN)
        elif (w & 0x0e000090) == 0x00000090 and w & 0x60:  # halfword and doubleword transfers
            rn, rd = w >> 16 & 15, w >> 12 & 15
            if w >> 20 & 1 or (w & 0xf0) == 0xd0:
                put(rd, UNKNOWN)
                if (w & 0x100000) == 0 and (w & 0xf0) == 0xd0:
                    put(rd + 1 & 15, UNKNOWN)
            elif s[rn] and s[rn][0] == 'sp':
                for k in [k for k in s if isinstance(k, tuple)]:
                    s[k] = UNKNOWN
            if not w >> 24 & 1 or w >> 21 & 1:
                put(rn, UNKNOWN)
        elif (w & 0x0fc000f0) == 0x00000090 or (w & 0x0f8000f0) == 0x00800090:  # multiplies
            put(w >> 16 & 15, UNKNOWN)
            if w >> 23 & 1:
                put(w >> 12 & 15, UNKNOWN)
        elif (w & 0x0c000000) == 0x00000000:  # data processing
            op, rn, rd = w >> 21 & 15, w >> 16 & 15, w >> 12 & 15
            if w & 0x0ffffff0 == 0x008ff100:  # add pc, pc, rX, lsl #2: a table of branches
                for i in range((pc + 8 - start) // 4, len(words)):
                    if words[i] >> 24 != 0xea:
                        break
                    reach(start + 4 * i, s)
            if not 8 <= op <= 11:
                v = UNKNOWN
                if w >> 25 & 1:
                    imm = _expand(w)
                    base = s[rn]
                    if op == 13:
                        v = ('const', imm)
                    elif op == 15:
                        v = ('const', ~imm & 0xffffffff)
                    elif op in (2, 4) and base and base[0] == 'sp':
                        v = ('sp', base[1] + (imm if op == 4 else -imm))
                elif op == 13 and not w & 0xff0:
                    v = before[w & 15]
                put(rd, v)
                if rd == PC:
                    nxt = not always
            elif not w >> 20 & 1:  # mrs and friends
                put(rd, UNKNOWN)
        elif (w & 0x0f100010) == 0x0e100010:  # mrc
            put(w >> 12 & 15, UNKNOWN)
        if nxt and pc + 4 < end:
            reach(pc + 4, s)
    return [(pc, *calls[pc]) for pc in sorted(calls)]
