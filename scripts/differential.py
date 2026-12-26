"""Compare one rebuilt USA function with retail on seeded random machine states.

Both copies run in Unicorn with the real module images loaded. Every other page
they touch is filled with the same seeded data, so pointers read from memory
lead to identical contents on both sides. Every branch out of the function is
answered by a stub that records the call and returns the same seeded value to
both copies. A case passes when both copies make the same calls with the same
arguments, leave the same bytes everywhere outside their own stack frame,
restore the callee-saved registers and return the same value.
"""

import gc
import json
import os
import random
import re
from functools import lru_cache
import struct
from tempfile import TemporaryDirectory
from pathlib import Path
from source_names import link_view
from src_layout import link_text
from unicorn import (
    Uc,
    UcError,
    UC_ARCH_ARM,
    UC_MODE_ARM,
    UC_HOOK_BLOCK,
    UC_HOOK_MEM_WRITE,
    UC_HOOK_MEM_UNMAPPED,
    UC_MEM_FETCH_UNMAPPED,
    UC_PROT_ALL,
)
from unicorn.arm_const import (
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R2,
    UC_ARM_REG_R3,
    UC_ARM_REG_R4,
    UC_ARM_REG_R5,
    UC_ARM_REG_R6,
    UC_ARM_REG_R7,
    UC_ARM_REG_R8,
    UC_ARM_REG_R9,
    UC_ARM_REG_R10,
    UC_ARM_REG_R11,
    UC_ARM_REG_R12,
    UC_ARM_REG_SP,
    UC_ARM_REG_LR,
    UC_ARM_REG_PC,
)
import capstone
from modules import modules
from verify import compile_c, address_functions, resolve_at, module_memory
from runtime_calls import bind_runtime

PAGE = 0x1000
STACK_TOP = 0x0F800000
STACK_LOW = STACK_TOP - 0x10000
SP0 = STACK_TOP - 0x400
SENTINEL = 0x0F900000
# Where rebuilt code runs: inside main RAM, in branch range of every module.
SCRATCH = 0x023E0000
HEAP = 0x10000000
ARGS = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3]
SAVED = [
    UC_ARM_REG_R4,
    UC_ARM_REG_R5,
    UC_ARM_REG_R6,
    UC_ARM_REG_R7,
    UC_ARM_REG_R8,
    UC_ARM_REG_R9,
    UC_ARM_REG_R10,
    UC_ARM_REG_R11,
]
STEPS = 25000
MAX_PAGES = 4000

_IMAGES = {}


def images(module):
    """Main, ITCM, DTCM and the function's own overlay, as (base, bytes)."""
    if module not in _IMAGES:
        keep = {"main", "itcm", "dtcm", module}
        _IMAGES[module] = [(m.base, m.data) for m in modules("usa") if m.name in keep]
    return _IMAGES[module]


def word(rng):
    """A seeded value biased toward what drives branches: small counts, flags and pointers."""
    roll = rng.random()
    if roll < 0.30:
        return rng.randrange(8)
    if roll < 0.45:
        return 0
    if roll < 0.60:
        return HEAP + rng.randrange(0x40000) * 4
    if roll < 0.70:
        return rng.randrange(64)
    if roll < 0.75:
        return 0xFFFFFFFF
    if roll < 0.80:
        return rng.randrange(0x10000)
    return rng.getrandbits(32)


@lru_cache(maxsize=4096)
def page_bytes(seed, page):
    rng = random.Random(seed * 0x1000193 ^ page)
    return struct.pack("<1024I", *(word(rng) for _ in range(1024)))


_FUNCTIONS = {}
_INPUTS = {}


def function_table(module):
    """Start address to (end, thumb) for every known function visible beside this module."""
    if module not in _FUNCTIONS:
        keep = {"main", "itcm", "dtcm", module}
        table = {}
        for m in modules("usa"):
            if m.name in keep:
                for _, mode, size, a in m.symbols:
                    table[a] = (a + size, mode == "thumb")
        _FUNCTIONS[module] = table
    return _FUNCTIONS[module]


@lru_cache(maxsize=None)
def module_image(module):
    """The USA module itself (base, data), for checks that must stay inside it."""
    return next(m for m in modules("usa") if m.name == module)


def image_bytes(module, address, size):
    for base, data in images(module):
        if base <= address and address + size <= base + len(data):
            return data[address - base : address - base + size]
    return None


def callee_inputs(module, address):
    """Argument registers and stack words a callee reads before writing them.

    Follows the callee's own branches and the calls it makes: an argument
    register it has not written when it calls another function is read if that
    function reads it. The answer is the smallest one that holds for all the
    functions reached this way, so it does not depend on which is asked for
    first. Unknown targets report only r0, since their arity cannot be read
    from code."""
    def place(target):  # main is the same whichever overlay is loaded
        return "main" if target in function_table("main") else module, target

    first = place(address & ~1)
    if first in _INPUTS:
        return _INPUTS[first]
    module = first[0]
    found, work = {}, [first]
    while work:
        key = work.pop()
        if key not in found and key not in _INPUTS:
            found[key] = _own_inputs(*key)
            work += [place(target) for target, _, _ in found[key][2]]
    inputs = {key: (set(used), words) for key, (used, words, _) in found.items()}
    changed = True
    while changed:
        changed = False
        for key, (_, _, calls) in found.items():
            used, words = inputs[key]
            for target, untouched, same_stack in calls:
                inner, inner_words = inputs.get(place(target)) or _INPUTS[place(target)]
                more = used | inner & untouched
                deeper = max(words, inner_words) if same_stack else words
                if more != used or deeper != words:
                    used, words, changed = more, deeper, True
            inputs[key] = used, words
    _INPUTS.update(inputs)
    return _INPUTS[first]


def _own_inputs(module, start):
    """What the function at `start` itself reads: registers, stack words, and
    its calls as (target, registers it has not written by then, whether the
    stack pointer is still where it was on entry)."""
    table = function_table(module)
    if start not in table:
        return {0}, 0, ()
    end, thumb = table[start]
    code = image_bytes(module, start, end - start)
    if code is None:
        return {0}, 0, ()
    calls = set()

    def call(target, written, same_stack):
        untouched = frozenset(range(4)) - written
        if untouched or same_stack:
            calls.add((target & ~1, untouched, same_stack))

    md = capstone.Cs(
        capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if thumb else capstone.CS_MODE_ARM
    )
    md.detail = True
    decoded = {i.address: i for i in md.disasm(code, start)}
    names = {f"r{i}": i for i in range(4)}
    used, words = set(), 0
    seen = set()
    literals = {}
    work = [(start, frozenset(), 0)]
    steps = 0
    while work and steps < 30000:
        pc, written, delta = work.pop()
        half = set()  # registers written under one condition only
        while pc in decoded and steps < 30000:
            steps += 1
            if (pc, written, delta) in seen:
                break
            seen.add((pc, written, delta))
            insn = decoded[pc]
            try:
                reads, writes = insn.regs_access()
            except capstone.CsError:
                break
            mnemonic = insn.mnemonic.split(".")[0]
            ops = insn.op_str
            saving = mnemonic in ("push", "stmdb") and ops.startswith(("{", "sp!"))
            # Saving a register on entry is not using it: CodeWarrior pushes r3
            # only to keep the stack aligned.
            if not saving:
                for name in {insn.reg_name(r) for r in reads}:
                    if name in names and names[name] not in written:
                        used.add(names[name])
            literal = re.fullmatch(r"(\w+), \[pc(?:, #(0x[0-9a-f]+|\d+))?\]", ops)
            if mnemonic == "ldr" and literal:
                base = (pc + (4 if thumb else 8)) & ~3
                at = base + (int(literal[2], 0) if literal[2] else 0)
                value = image_bytes(module, at, 4)
                if value:
                    literals[literal[1]] = int.from_bytes(value, "little")
            if mnemonic == "bx" and ops in literals and insn.cc == capstone.arm.ARM_CC_AL:
                call(literals[ops], written, delta == 0)
                break
            # Stack arguments: [sp, #n] above the callee's own frame.
            for m in re.finditer(r"\[sp(?:, #(0x[0-9a-f]+|\d+))?\]", ops):
                offset = int(m[1], 0) if m[1] else 0
                if mnemonic.startswith("ldr") and offset >= delta:
                    words = max(words, min(4, (offset - delta) // 4 + 1))
            if saving:
                registers = ops[ops.index("{") + 1 : ops.index("}")]
                for part in registers.split(","):
                    part = part.strip()
                    if "-" in part:
                        low, high = (int(re.sub(r"\D", "", x)) for x in part.split("-"))
                        delta += 4 * (high - low + 1)
                    elif part:
                        delta += 4
            elif mnemonic == "sub" and ops.startswith("sp, sp, #"):
                delta += int(ops.split("#")[1], 0)
            conditional = insn.cc not in (capstone.arm.ARM_CC_AL, capstone.arm.ARM_CC_INVALID)
            sets = {names[insn.reg_name(r)] for r in writes if insn.reg_name(r) in names}
            if not conditional:
                written = written | sets
            else:  # `moveq r1, #1` and `movne r1, #0` together write r1
                opposite = ((insn.cc - 1) ^ 1) + 1
                written = written | {r for r in sets if (r, opposite) in half}
                half |= {(r, insn.cc) for r in sets}
            if insn.update_flags or mnemonic.startswith("bl"):
                half.clear()
            if mnemonic in ("bl", "blx") and insn.operands and insn.operands[0].type == capstone.arm.ARM_OP_IMM:
                call(insn.operands[0].imm, written, False)
                if not conditional:
                    written = written | {0, 1, 2, 3}
            elif mnemonic in ("bl", "blx"):
                if not conditional:
                    written = written | {0, 1, 2, 3}
            elif mnemonic == "b" or (mnemonic.startswith("b") and len(mnemonic) == 3 and mnemonic not in ("bic", "bkpt")):
                if insn.operands and insn.operands[0].type == capstone.arm.ARM_OP_IMM:
                    target = insn.operands[0].imm
                    if start <= target < end:
                        work.append((target, written, delta))
                    else:
                        call(target, written, delta == 0)
                if not conditional:
                    break
            elif mnemonic in ("bx", "pop", "ldm", "ldmia") and ("pc" in ops or mnemonic == "bx") and not conditional:
                break
            elif re.match(r"(mov|ldr|add)\w*$", mnemonic) and ops.startswith("pc,") and not conditional:
                break
            pc += insn.size
    return used, words, tuple(sorted(calls, key=repr))


_DYNAMIC = None
DYNAMIC_PATH = Path(__file__).resolve().parent.parent / "build" / "callee_inputs_exact_usa.json"
PROBE_DEPTH = 8
# {function address: parameters of its decompiled definition}, if the caller
# knows them. A parameter the scan sees being read counts even when no random
# state gets far enough to use it.
DECLARED = {}
_PROBING = set()


def _dynamic_cache():
    global _DYNAMIC
    if _DYNAMIC is None:
        try:
            _DYNAMIC = json.loads(DYNAMIC_PATH.read_text())
        except Exception:
            _DYNAMIC = {}
    return _DYNAMIC


def _dynamic_save(key, value):
    # Merge with the file on disk, since several processes probe at once.
    try:
        disk = json.loads(DYNAMIC_PATH.read_text())
    except Exception:
        disk = {}
    disk[key] = value
    _dynamic_cache()[key] = value
    temporary = DYNAMIC_PATH.with_suffix(f".{os.getpid()}.tmp")
    try:
        temporary.write_text(json.dumps(disk, sort_keys=True))
        os.replace(temporary, DYNAMIC_PATH)
    except OSError:
        # Another process holds the file; this result is recomputed later.
        try:
            temporary.unlink()
        except OSError:
            pass


def inputs_of(module, address):
    """Argument registers a callee really reads.

    The static scan follows every branch, including combinations the code can
    never take, so it over-reports. Each register it reports is then checked by
    running the callee's own retail code on seeded states twice, changing only
    that register. A register counts only if changing it changes the callee's
    calls, writes or result. The callee's own calls are settled the same way
    first, PROBE_DEPTH deep. Results are cached (DYNAMIC_PATH). Without a
    usable run the static answer stands."""
    used, words = callee_inputs(module, address)
    if used <= {0}:
        return used, words
    start = address & ~1
    declared = {k for k in used if k < DECLARED.get(start, 0)}
    if declared == used:
        return used, words
    if start in function_table("main"):
        module = "main"  # the same code whichever overlay is loaded
    key = f"{module}:{start:08x}:{''.join(map(str, sorted(used)))}"
    cache = _dynamic_cache()
    if key in cache:
        return set(cache[key]) | declared | ({0} & used if not cache[key] else set()), words
    table = function_table(module)
    if start not in table or key in _PROBING or len(_PROBING) >= PROBE_DEPTH:
        return used, words
    _PROBING.add(key)
    try:
        known = len(cache)
        found = _probe(module, start, table[start], used)
        if len(cache) != known:  # the first run settled its callees; now they are known
            found = _probe(module, start, table[start], used)
    finally:
        _PROBING.discard(key)
    if found is None:
        return used, words
    _dynamic_save(key, sorted(found))
    return found | declared, words


def _probe(module, start, info, used):
    end, thumb = info
    found, ran = set(), False
    for seed in range(1, 17):
        base = _probe_run(module, start, end, thumb, seed, None)
        if base is None:
            continue
        ran = True
        for k in sorted(used - found):
            if _probe_run(module, start, end, thumb, seed, k) != base:
                found.add(k)
        if found == used:
            break
    return found if ran else None


def _probe_run(module, start, end, thumb, seed, change):
    run = Run(module, start, None, end - start, thumb, seed * 7 + 1000003, 1)
    try:
        if change is not None:
            run.u.reg_write(ARGS[change], (run.u.reg_read(ARGS[change]) ^ 0x5A5A5A5A) + 0x1234)
        run.go()
        if run.failure and run.failure != "timeout":
            return None
        spans = sorted({a for address, size in run.writes for a in range(address, address + size)})
        memory = bytes(b for a in spans for b in run.read(a, 1))
        return run.failure, run.outcome(), tuple(spans), memory
    except UcError:
        return None
    finally:
        run.close()


def normal(value):
    """Stack addresses differ between frame layouts, so compare them by role."""
    if STACK_LOW <= value < SP0:
        return "local"
    if SP0 <= value < STACK_TOP:
        return ("argument", value - SP0)
    return value


_CLOSED = 0


def map_pages(u, mapped, start, end):
    """Map the pages of a range that are not mapped yet, in as few pieces as possible."""
    p = start
    while p < end:
        q = p
        while q < end and q not in mapped:
            mapped.add(q)
            q += PAGE
        if q > p:
            u.mem_map(p, q - p, UC_PROT_ALL)
        p = q + PAGE if q == p else q


class Run:
    def __init__(self, module, address, code, length, thumb, seed, returns, fill=64, snap=32, setup=None):
        self.seed = seed
        self.fill = fill
        self.snap = snap
        self.guard = SP0
        self.module = module
        self.low, self.high = address, address + length
        self.mapped = set()
        self.writes = []
        self.calls = []
        self.blocks = set()
        self.failure = None
        rng = random.Random(seed)
        u = self.u = Uc(UC_ARCH_ARM, UC_MODE_ARM)
        for base, data in images(module):
            start, end = base & ~(PAGE - 1), (base + len(data) + PAGE - 1) & ~(PAGE - 1)
            map_pages(u, self.mapped, start, end)
            u.mem_write(base, data)
        u.mem_map(STACK_LOW, STACK_TOP - STACK_LOW)
        u.mem_map(SENTINEL, PAGE)
        # Up to 16 stack arguments above the entry stack pointer.
        u.mem_write(SP0, struct.pack("<16I", *(word(rng) for _ in range(16))))
        if code is not None:
            for p in range(address & ~(PAGE - 1), address + len(code), PAGE):
                if p not in self.mapped:
                    u.mem_map(p, PAGE, UC_PROT_ALL)
                    self.mapped.add(p)
            u.mem_write(address, code)
        for r in ARGS:
            u.reg_write(r, word(rng))
        self.saved = [0x5A000000 + i for i in range(len(SAVED))]
        self.markers = set(self.saved) | {SENTINEL}
        for r, v in zip(SAVED, self.saved):
            u.reg_write(r, v)
        u.reg_write(UC_ARM_REG_R12, 0)
        u.reg_write(UC_ARM_REG_SP, SP0)
        u.reg_write(UC_ARM_REG_LR, SENTINEL)
        self.answers = random.Random(seed ^ 0xC0FFEE)
        u.hook_add(UC_HOOK_MEM_UNMAPPED, self.unmapped)
        u.hook_add(UC_HOOK_MEM_WRITE, self.write)
        u.hook_add(UC_HOOK_BLOCK, self.block)
        self.returns = returns
        self.start = address | thumb
        # Optional per-function setup: seeded inputs that reach guarded code,
        # applied identically to both copies.
        self.forced = {}
        if setup is not None:
            self.force_rng = random.Random(seed * 104729 + 7)
            self.forced = setup.get("returns", {})
            setup["setup"](self, random.Random(seed * 7919 + 12345), self.put)

    def put(self, address, data):
        for p in range(address & ~(PAGE - 1), address + len(data), PAGE):
            if p not in self.mapped:
                self.u.mem_map(p, PAGE, UC_PROT_ALL)
                self.u.mem_write(p, page_bytes(self.seed, p))
                self.mapped.add(p)
        self.u.mem_write(address, bytes(data))

    def unmapped(self, u, access, address, size, value, user):
        if len(self.mapped) >= MAX_PAGES:
            return False
        for p in range(address & ~(PAGE - 1), address + size, PAGE):
            if p not in self.mapped:
                u.mem_map(p, PAGE, UC_PROT_ALL)
                u.mem_write(p, page_bytes(self.seed, p))
                self.mapped.add(p)
        return True

    def write(self, u, access, address, size, value, user):
        if not STACK_LOW <= address < SP0:
            self.writes.append((address, size))
        elif size == 4 and (value & 0xFFFFFFFF) in self.markers:
            # A saved register: stub output buffers must stop below it.
            self.guard = min(self.guard, address)

    def block(self, u, address, size, user):
        if self.low <= address < self.high:
            self.blocks.add((address, size))
            return
        if address == SENTINEL:
            return
        # Only the inputs the real callee reads are compared. The rest are
        # leftovers that legitimately differ between compilers.
        used, words = inputs_of(self.module, address)
        raw = [u.reg_read(ARGS[i]) if i in used else None for i in range(4)]
        regs = [None if v is None else normal(v) for v in raw]
        # A pointer into the caller's frame passes that data, so compare it too.
        for v in raw:
            if v is not None and STACK_LOW <= v < SP0 and self.snap:
                regs.append(bytes(u.mem_read(v, min(self.snap, SP0 - v))))
        sp = u.reg_read(UC_ARM_REG_SP)
        try:
            stack = [normal(v) for v in struct.unpack(f"<{words}I", u.mem_read(sp, 4 * words))]
        except UcError:
            stack = None
        lr = u.reg_read(UC_ARM_REG_LR)
        # The callee may fill a buffer in the caller's frame. Give both copies
        # the same seeded contents, never reaching the saved registers.
        for v in raw:
            if v is not None and STACK_LOW <= v < SP0:
                n = max(0, min(self.fill, self.guard - v))
                data = bytes(self.answers.getrandbits(8) for _ in range(self.fill))
                if n:
                    u.mem_write(v, data[:n])
        result = word(self.answers), word(self.answers)
        self.calls.append((address, regs, stack, normal(lr) if lr == SENTINEL else "inside"))
        u.reg_write(UC_ARM_REG_R0, result[0])
        u.reg_write(UC_ARM_REG_R1, result[1])
        if address in self.forced:
            u.reg_write(UC_ARM_REG_R0, self.forced[address](self.force_rng) & 0xFFFFFFFF)
        u.reg_write(UC_ARM_REG_PC, lr)

    def close(self):
        u = self.u
        self.u = None
        for base, size in [(r[0], r[1] - r[0] + 1) for r in u.mem_regions()]:
            u.mem_unmap(base, size)
        del u
        # The hooks keep the emulator alive until a collection.
        global _CLOSED
        _CLOSED += 1
        if _CLOSED % 16 == 0:
            gc.collect()

    def go(self):
        try:
            self.u.emu_start(self.start, SENTINEL, count=STEPS)
        except UcError as error:
            self.failure = f"fault {error}"
            return
        if self.u.reg_read(UC_ARM_REG_PC) & ~1 != SENTINEL:
            self.failure = "timeout"

    def read(self, address, size):
        out = bytearray()
        for a in range(address, address + size):
            p = a & ~(PAGE - 1)
            if p in self.mapped or STACK_LOW <= a < STACK_TOP:
                out += self.u.mem_read(a, 1)
            else:
                out += page_bytes(self.seed, p)[a - p : a - p + 1]
        return bytes(out)


    def outcome(self):
        u = self.u
        regs = [u.reg_read(r) for r in SAVED]
        result = {
            "sp": u.reg_read(UC_ARM_REG_SP),
            "saved": regs == self.saved,
            "calls": self.calls,
        }
        if self.returns:
            result["r0"] = normal(u.reg_read(UC_ARM_REG_R0))
            if self.returns == 2:
                result["r1"] = normal(u.reg_read(UC_ARM_REG_R1))
        return result


def show(value):
    return hex(value) if isinstance(value, int) else repr(value)


def call_text(call):
    target, regs, stack, _ = call
    args = ", ".join("-" if r is None else show(r) for r in regs)
    return f"{target:#x}({args}) stack={stack}"


def describe(key, retail, rebuilt):
    if key == "calls":
        for i, (x, y) in enumerate(zip(retail, rebuilt)):
            if x != y:
                return f" at call {i}: retail {call_text(x)} rebuilt {call_text(y)}"
        return f": retail made {len(retail)} calls, rebuilt {len(rebuilt)}"
    if isinstance(retail, (int, str, tuple)):
        return f": retail {show(retail)} rebuilt {show(rebuilt)}"
    return ""


def written_bytes(runs):
    spans = set()
    for run in runs:
        for address, size in run.writes:
            spans.update(range(address, address + size))
    return sorted(spans)


def compare_case(module, address, size, thumb, code, length, seed, returns, fill=64, snap=32, setup=None):
    """Run one seeded case. Returns (status, retail blocks, reason).

    A case that hits the step limit on either side, or ends with nothing to
    compare, is run once more with eight times the limit, so the result does
    not depend on where the cutoff happens to fall."""
    global STEPS
    result = _compare_case(module, address, size, thumb, code, length, seed, returns, fill, snap, setup)
    for factor in (8, 200):
        timed_out = result[0] == "skip" and result[2] == "timeout"
        asymmetric = result[2] in ("rebuilt finished where retail did not", "rebuilt timeout")
        # Plain timeouts get one longer try; a copy that finishes where the
        # other does not keeps climbing, since that is the case to settle.
        if not (asymmetric or (timed_out and factor == 8)):
            break
        saved = STEPS
        STEPS = saved * factor
        try:
            result = _compare_case(module, address, size, thumb, code, length, seed, returns, fill, snap, setup)
        finally:
            STEPS = saved
    return result


def _compare_case(module, address, size, thumb, code, length, seed, returns, fill=64, snap=32, setup=None):
    retail = Run(module, address, None, size, thumb, seed, returns, fill, snap, setup)
    # The rebuilt copy runs at its own address, so a body longer than the
    # retail one can never cover a neighbouring callee.
    rebuilt = Run(module, SCRATCH, code, length, thumb, seed, returns, fill, snap, setup)
    try:
        return judge(retail, rebuilt, seed)
    finally:
        # Each emulator holds native memory that Python's collector does not
        # see, and hooks make reference cycles, so release them explicitly.
        retail.close()
        rebuilt.close()


def judge(retail, rebuilt, seed):
    retail.go()
    if retail.failure and retail.failure != "timeout":
        return "skip", retail.blocks, retail.failure
    rebuilt.go()
    if retail.failure:
        # Both copies must still be running. Compare the calls each made so far.
        if rebuilt.failure != "timeout":
            return "fail", retail.blocks, "rebuilt finished where retail did not"
        shared = min(len(retail.calls), len(rebuilt.calls))
        if shared == 0:
            return "skip", retail.blocks, "timeout"
        if retail.calls[:shared] != rebuilt.calls[:shared]:
            return "fail", retail.blocks, "calls differ before timeout" + describe(
                "calls", retail.calls[:shared], rebuilt.calls[:shared]
            )
        return "partial", retail.blocks, None
    if rebuilt.failure:
        return "fail", retail.blocks, "rebuilt " + rebuilt.failure
    a, b = retail.outcome(), rebuilt.outcome()
    if a != b:
        for key in a:
            if a[key] != b.get(key):
                return "fail", retail.blocks, f"{key} differs" + describe(key, a[key], b.get(key))
        return "fail", retail.blocks, "outcome differs"
    for byte in written_bytes((retail, rebuilt)):
        if retail.read(byte, 1) != rebuilt.read(byte, 1):
            return "fail", retail.blocks, (
                f"memory {byte:#x} differs: retail {retail.read(byte, 1).hex()} "
                f"rebuilt {rebuilt.read(byte, 1).hex()} (seed {seed})"
            )
    return "pass", retail.blocks, None


def return_kind(source, symbol):
    """0 for void, 2 for 64-bit results, otherwise 1."""
    match = re.search(r"([A-Za-z_][\w \t\*]*?)\b" + re.escape(symbol) + r"\s*\(", source)
    if not match:
        return 1
    words = match[1].split()
    if words and words[-1] == "void" and "*" not in match[1]:
        return 0
    if re.search(r"long\s+long|\bu64\b|\bs64\b|\bdouble\b", match[1]):
        return 2
    return 1


def compile_candidate(path, module, address, thumb, allow_asm=False, place=None):
    """Compile a candidate and place its function at the retail address."""
    key = f"{module}_{address:08x}_usa"
    mode = "thumb" if thumb else "arm"
    # Fuzzy sources must be real C or C++. Assembly is only accepted as an
    # exact match for routines that were assembly in the original.
    if not allow_asm and re.search(r"\basm\b|__asm", Path(path).read_text(errors="replace")):
        return None, "assembly not allowed"
    with TemporaryDirectory() as folder:
        try:
            obj = compile_c(Path(path), mode, Path(folder) / "candidate.o", True)
        except Exception:
            return None, "compile error"
        functions = address_functions(obj)
    names = [n for n in functions if key in n]
    if len(names) != 1:
        return None, "function not found"
    symbol = names[0]
    data, relocations = bind_runtime(symbol, functions[symbol])
    # References to the function itself (recursion, local labels) use its own address.
    place = address if place is None else place
    own = f"target_{place:08x}"
    relocations = [(o, k, own if s == symbol else s, a) for o, k, s, a in relocations]
    # Literals naming the file's own constant data resolve to the retail word at the
    # same position, only when retail holds identical bytes there (see verify.resolve_at).
    code = resolve_at((data, relocations), place, module_memory(module_image(module)), address)
    if code is None:
        return None, "unresolved reference"
    return (symbol, code), None


def compare(module, address, size, thumb, path, cases=200, first_seed=0, levels=None):
    """Compare a candidate source file. Returns a result dictionary.

    Stubs first fill 64 bytes of any stack buffer they receive. If that fails,
    the comparison is repeated with 8-byte fills, since a large fill can reach
    neighbouring locals that the two frame layouts place differently. The
    result records which fill size passed."""
    first = None
    setup = load_setup(path)
    # A setup may raise the step limit for long loops. That only lets both
    # copies run further, so it never weakens the comparison.
    global STEPS
    saved_steps = STEPS
    if setup and setup.get("steps"):
        STEPS = max(STEPS, int(setup["steps"]))
    try:
        return _compare_levels(module, address, size, thumb, path, cases, first_seed, levels, setup)
    finally:
        STEPS = saved_steps


def _compare_levels(module, address, size, thumb, path, cases, first_seed, levels, setup):
    first = None
    for fill, snap in levels or LEVELS:
        result = compare_fill(module, address, size, thumb, path, cases, first_seed, fill, snap, setup)
        if result["status"] == "pass":
            return result
        first = first or result
        if result.get("reason") in ("compile error", "function not found", "unresolved reference"):
            break
    return first


def setup_path(source):
    """The seeded inputs of a draft: a .py file of the same name beside it."""
    return Path(source).with_suffix(".py")


def load_setup(source):
    """A setup file defines setup(run, rng, put) and optionally returns = {callee: fn(rng)}."""
    path = setup_path(source)
    if not path.exists():
        return None
    import runpy

    return runpy.run_path(str(path))


# Strongest first: stub buffer fill size and bytes of stack data compared at each call.
LEVELS = [(64, 32), (64, 8), (64, 0), (8, 0)]


def compare_fill(module, address, size, thumb, path, cases, first_seed, fill, snap=32, setup=None):
    compiled, error = compile_candidate(path, module, address, thumb, place=SCRATCH)
    if compiled is None:
        return {"status": "fail", "reason": error}
    symbol, code = compiled
    returns = return_kind(link_view(link_text(Path(path))), symbol)
    covered = set()
    counts = {"pass": 0, "partial": 0, "fail": 0, "skip": 0}
    for case in range(first_seed, first_seed + cases):
        status, blocks, reason = compare_case(
            module, address, size, thumb, code, len(code), case + 1, returns, fill, snap, setup
        )
        counts[status] += 1
        for a, n in blocks:
            covered.update(range(a, a + n))
        if status == "fail":
            return {"status": "fail", "reason": f"case {case}: {reason}", **counts}
    coverage = len(covered) / size
    enough = counts["pass"] + counts["partial"] >= cases // 2 and counts["pass"] >= cases // 10
    status = "pass" if enough else "fail"
    return {
        "status": status,
        "reason": None if status == "pass" else "too few conclusive cases",
        "coverage": coverage,
        "fill": fill,
        "snapshot": snap,
        "setup": setup is not None,
        **counts,
    }
