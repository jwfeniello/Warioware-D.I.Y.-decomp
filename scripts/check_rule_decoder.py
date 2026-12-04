"""Compare packed rule decoding and object setup order with the USA ARM9."""

from struct import pack
import random
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_SP, UC_ARM_REG_LR, UC_ARM_REG_PC
from modules import modules
from check_microgame_actions import compile_routine, regs

ENTRY = 0x01FF9E48
RUNTIME = 0x3000000
GAME = 0x3100000
STACK = 0x3800000
END = STACK + 0xFF00
HELPERS = {
    0x20346E8: 2,
    0x1FF90E4: 1,
    0x1FF93BC: 2,
    0x1FF94C8: 2,
    0x1FFABD0: 2,
    0x1FFD420: 3,
}


def run(mods, code, runtime, game):
    u = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    for address, size in [
        (0x1FF0000, 0x100000),
        (RUNTIME, 0x34000),
        (GAME, 0x10000),
        (STACK, 0x10000),
    ]:
        u.mem_map(address, size)
    for m in mods:
        u.mem_write(m.base, m.data)
    for address, routine in (code or {}).items():
        u.mem_write(address, routine)
    u.mem_write(RUNTIME, runtime)
    u.mem_write(GAME, game)
    calls = []

    def stub(cpu, pc, size, user):
        args = tuple(u.reg_read(r) for r in regs[: HELPERS[pc]])
        calls.append((pc, args))
        if pc not in (0x1FF90E4, 0x1FF94C8, 0x1FFABD0):
            u.reg_write(UC_ARM_REG_PC, u.reg_read(UC_ARM_REG_LR))

    for pc in HELPERS:
        u.hook_add(UC_HOOK_CODE, stub, begin=pc, end=pc)
    u.reg_write(regs[0], RUNTIME)
    u.reg_write(UC_ARM_REG_SP, END)
    u.reg_write(UC_ARM_REG_LR, END)
    try:
        u.emu_start(ENTRY, END, count=12000000)
    except Exception as e:
        raise RuntimeError(hex(u.reg_read(UC_ARM_REG_PC))) from e
    if (u.reg_read(UC_ARM_REG_PC), u.reg_read(UC_ARM_REG_SP)) != (END, END):
        raise ValueError("bad return")
    return u.mem_read(RUNTIME, len(runtime)), calls, u.mem_read(GAME, len(game))


def main():
    mods = [m for m in modules("usa") if m.name in ("main", "itcm")]
    rebuilt = compile_routine(
        "itcm_01ff9e48_usa_DecodeMicrogameRulesAndInitializeObjects",
        ENTRY,
        "nonmatching",
    )
    rebuilt = {ENTRY: rebuilt}
    for address, symbol in [
        (0x1FFABD0, "itcm_01ffabd0_usa_InitializeMicrogameObject"),
        (0x1FF94C8, "itcm_01ff94c8_usa_FindAnimationContactBounds"),
    ]:
        rebuilt[address] = compile_routine(symbol, address, "nonmatching")
    for seed in range(18):
        rng = random.Random(seed)
        game = bytearray(rng.randbytes(0x10000))
        if seed == 1:
            game[:] = bytes(len(game))
        # Rotate all trigger and action kinds through all six slots.
        if seed >= 2:
            for obj in range(15):
                for rule in range(6):
                    record = 0xBB89 + obj * 720 + rule * 120
                    for slot in range(6):
                        for off, limit in [
                            (record + slot * 8, 7),
                            (record + 48 + slot * 12, 8),
                        ]:
                            game[off] = (
                                game[off] & 240 | (seed + obj + rule + slot) % limit
                            )
        for obj in range(15):
            game[0xB104 + obj * 0x88] = (obj + seed) % 4
            game[0xB105 + obj * 0x88] = int((obj + seed) % 5 != 0)
        runtime = bytearray(rng.randbytes(0x34000))
        runtime[0x2779C:0x277C0] = pack(
            "<QQQIII", seed + 1, 0x5D588B656C078965, 0x269EC3, 0, 0, 0
        )
        runtime[:4] = pack("<I", GAME if seed else 0)
        retail = run(mods, None, bytes(runtime), bytes(game))
        actual = run(mods, rebuilt, bytes(runtime), bytes(game))
        if retail != actual:
            offset = next(
                (i for i, (a, b) in enumerate(zip(retail[0], actual[0])) if a != b),
                None,
            )
            if offset is not None:
                print(
                    hex(offset),
                    retail[0][offset : offset + 16].hex(),
                    actual[0][offset : offset + 16].hex(),
                )
            raise ValueError(
                f"seed {seed} first runtime difference {offset}, helper trace agrees {retail[1] == actual[1]}"
            )
    print("18 decoder comparisons passed")


if __name__ == "__main__":
    main()
