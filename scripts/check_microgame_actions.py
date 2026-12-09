"""Compare USA microgame rule dispatch against retail ARM code on generated runtime states."""

from pathlib import Path
from struct import pack, unpack
from math import isqrt
import random, argparse
from tempfile import TemporaryDirectory
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_CODE, UC_HOOK_MEM_READ
from unicorn.arm_const import *
from verify import compile_c, address_functions, resolve_at
from runtime_calls import bind_runtime
from modules import ROOT
from modules import modules

SYMBOL = "itcm_01ffb8ac_usa_ExecuteMicrogameRuleActions"
a = 0x01FFB8AC


def compile_routine(symbol, address, directory):
    source = (
        ROOT
        / "src"
        / directory
        / "usa"
        / ("mw_calls_typed_size_" + symbol + "_arm.cpp")
    )
    if not source.exists():
        # Routines later tuned to the exact retail bytes move to src/exact.
        exact = ROOT / "src/exact/usa" / ("mw_calls_typed_size_exact_" + symbol + "_arm.cpp")
        if exact.exists():
            source = exact
    with TemporaryDirectory() as folder:
        obj = compile_c(source, "arm", Path(folder) / "dispatcher.o", True)
        return resolve_at(bind_runtime(symbol, address_functions(obj)[symbol]), address)


R = 0x3000000
N = 0x34000
ST = 0x400000
display = 0x3810000
effect = display + 0x800
end = display + 0x900
regs = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3]

counts = {
    0x1FF80B4: 3,
    0x20B3F68: 2,
    0x208F860: 2,
    0x1FF909C: 2,
    0x1FFD5A8: 8,
    0x1FFD420: 3,
    0x1FFD948: 2,
    effect: 3,
}


def execute(mods, patches, mem, obj, rule):
    m = mods["itcm"]
    u = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    u.mem_map(0x1FF0000, 0x100000)
    u.mem_map(R, 0x35000)
    u.mem_map(ST, 0x10000)
    u.mem_map(display, 0x1000)
    u.mem_map(0x4000000, 0x1000)
    u.mem_write(mods["main"].base, bytes(mods["main"].data))
    u.mem_write(m.base, bytes(m.data))
    u.mem_map(0x3900000, 0x20000)
    for address, code in patches.items():
        u.mem_write(address, code)
    u.mem_write(R, bytes(mem))
    u.mem_write(display, pack("<I", display + 0x100))
    u.mem_write(display + 0x148, pack("<I", effect))
    calls = []

    def hook(u, address, size, user):
        n = counts[address]
        args = [u.reg_read(r) for r in regs[: min(n, 4)]]
        if n > 4:
            args += list(
                unpack(
                    "<" + "I" * (n - 4),
                    u.mem_read(u.reg_read(UC_ARM_REG_SP), 4 * (n - 4)),
                )
            )
        calls.append((address, tuple(args)))
        if address != effect:
            return
        u.reg_write(regs[0], 0)
        u.reg_write(UC_ARM_REG_PC, u.reg_read(UC_ARM_REG_LR))

    def read_math(u, access, addr, size, value, user):
        if 0x40002B4 <= addr < 0x40002B8:
            n = int.from_bytes(u.mem_read(0x40002B8, 8), "little")
            u.mem_write(0x40002B4, pack("<I", isqrt(n)))
        if 0x40002A0 <= addr < 0x40002B0:
            mode = int.from_bytes(u.mem_read(0x4000280, 2), "little") & 3
            numerator = int.from_bytes(
                u.mem_read(0x4000290, 4 if mode == 0 else 8), "little", signed=True
            )
            divisor = int.from_bytes(
                u.mem_read(0x4000298, 8 if mode >= 2 else 4), "little", signed=True
            )
            quotient = (
                (abs(numerator) // abs(divisor))
                * (-1 if (divisor < 0) != (numerator < 0) else 1)
                if divisor
                else (-1 if numerator >= 0 else 1)
            )
            u.mem_write(
                0x40002A0,
                pack(
                    "<QQ",
                    quotient % (1 << 64),
                    (numerator - quotient * divisor) % (1 << 64),
                ),
            )

    u.hook_add(UC_HOOK_MEM_READ, read_math, begin=0x4000280, end=0x40002BF)
    for address in counts:
        u.hook_add(UC_HOOK_CODE, hook, begin=address, end=address)
    u.reg_write(UC_ARM_REG_SP, ST + 0xFF80)
    u.reg_write(UC_ARM_REG_LR, end)
    for reg, val in zip(regs, [R, obj, rule]):
        u.reg_write(reg, val)
    u.emu_start(a, end, count=100000)
    if u.reg_read(UC_ARM_REG_PC) != end or u.reg_read(UC_ARM_REG_SP) != ST + 0xFF80:
        raise RuntimeError("Dispatcher failed to return with its stack restored")
    return u.mem_read(R, N), calls


def check(mods, recovered, seed):
    rng = random.Random(seed)
    serial = 0

    def compare(action, seq=None, iterations=4):
        nonlocal serial
        for k in range(iterations):
            mem = bytearray(N)
            obj = rng.randrange(15)
            rule = rng.randrange(6)

            def word(off, val):
                mem[off : off + 4] = pack("<I", val & 0xFFFFFFFF)

            mem[0x2779C : 0x2779C + 24] = pack(
                "<QQQ", 9371 + serial, 0x5D588B656C078965, 0x269EC3
            )
            word(0, 0x3900000)
            word(4, display)
            word(0x3C, 100 + k)
            mem[0x29] = k % 2
            mem[0x40] = k == 2
            mem[0x41] = k == 3
            word(0x277C0, [0, 7, 8, 19][k % 4])
            for j in range(15):
                state = 0x50 + j * 0x2A14
                for off in range(8, 0x68, 4):
                    word(state + off, rng.randrange(0x100000))
                word(state + 0x18, 5 if k == 3 else k)
                if k % 2 == 0:
                    word(state + 0x48, 0)
                    word(state + 0x4C, 0)
                word(state + 0x54, j % 4)
                word(state + 0x1C, j % 4)
                word(state + 0x20, rng.randrange(15))
            actions = [(0, 0, [0] * 10)] * 6
            if seq is None:
                actions[k % 6] = action
            else:
                actions = seq
            for i, (kind, mode, pars) in enumerate(actions):
                off = 0x2BB84 + obj * 0x6C0 + rule * 0x120 + i * 48
                mem[off : off + 48] = pack("<12i", kind, mode, *pars)
            expected = execute(mods, {}, mem, obj, rule)
            actual = execute(mods, recovered, mem, obj, rule)
            if expected != actual:
                offset = next(
                    (
                        i
                        for i, (x, y) in enumerate(zip(expected[0], actual[0]))
                        if x != y
                    ),
                    None,
                )
                raise RuntimeError(
                    f"Seed {seed}, case {serial}, object {obj}, rule {rule}, actions {actions}, first differing runtime offset {offset}, retail calls {expected[1]}, candidate calls {actual[1]}"
                )
            serial += 1

    def add(kind, mode, params):
        return kind, mode, (params + [0] * 10)[:10]

    cases = [add(0, 0, []), add(7, 0, [])]
    for start in range(2):
        for relative in range(2):
            for aim in range(3):
                for direction in range(8):
                    cases.append(
                        add(
                            1,
                            0,
                            [start, relative, 3, 106, 67, aim, 150, 90, direction, 2],
                        )
                    )
    for how in range(2):
        for loc in range(2):
            for avoid in range(2):
                cases.append(add(1, 2, [how, loc, avoid, 4, 112, 75, 146, 98]))
    for mode, params in [
        (1, []),
        (3, [2]),
        (4, [2, 1, 10, 20, 70, 90, 2]),
        (4, [3, 1, 10, 20, 70, 90, 2]),
        (5, [3, 99, 70, 3]),
        (9, []),
    ]:
        cases.append(add(1, mode, params))
    for k in [2, 3, 4, 6]:
        for mode in range(5):
            cases.append(add(k, mode, [3, 2, 1]))
    for mode, index in [(-1, 2), (0, 0), (3, 2), (7, 7), (15, 4)]:
        cases.append(add(5, mode, [index]))
    for action in cases:
        compare(action)
    for _ in range(48):
        compare(None, [rng.choice(cases) for i in range(6)])
    print(
        serial,
        "differential executions agreed on runtime memory and external call arguments",
    )


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--seed", type=int, default=753)
    args = parser.parse_args()
    mods = {m.name: m for m in modules("usa") if m.name in {"main", "itcm"}}
    attached = "itcm_01ffd420_usa_UpdateAttachedObjectPositions"
    patches = {
        a: compile_routine(SYMBOL, a, "nonmatching"),
        0x1FFD420: compile_routine(attached, 0x1FFD420, "guided_codegen"),
    }
    patches[0x01FFD948] = compile_routine(
        "itcm_01ffd948_usa_StartMicrogameBoundedMotion", 0x01FFD948, "nonmatching"
    )
    patches[0x01FFD5A8] = compile_routine(
        "itcm_01ffd5a8_usa_PlaceMicrogameObjectInRegion", 0x01FFD5A8, "nonmatching"
    )
    check(mods, patches, args.seed)
