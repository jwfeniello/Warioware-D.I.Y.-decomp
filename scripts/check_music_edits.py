"""Compare melody and drum edits with retail, including selection bounds and transposition."""

from struct import pack, pack_into
import random
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_PC, UC_ARM_REG_LR, UC_ARM_REG_SP
from modules import modules
from check_microgame_actions import compile_routine, regs

SCENE = 0x3000000
SONG = 0x3100000
SP = 0x380F000
ROUTINES = {
    0x21E99A8: "ClearMovedNotes",
    0x21E9B68: "ClearSelectedNoteRange",
    0x21E9DAC: "PasteSelectedNotes",
    0x21EB550: "RemoveDuplicateDrumNotes",
}


def main():
    mods = [m for m in modules("usa") if m.name in ("main", "ov018")]
    machines = []
    for rebuilt in (False, True):
        u = Uc(UC_ARCH_ARM, UC_MODE_ARM)
        for a, n in [
            (0x2000000, 0x400000),
            (SCENE, 0x30000),
            (SONG, 0x10000),
            (SP - 0xF000, 0x10000),
        ]:
            u.mem_map(a, n)
        for mod in mods:
            u.mem_write(mod.base, mod.data)
        if rebuilt:
            for a, name in ROUTINES.items():
                u.mem_write(
                    a, compile_routine(f"ov018_{a:08x}_usa_{name}", a, "nonmatching")
                )

        def cursor(cpu, pc, size, user):
            trace.append((pc, cpu.reg_read(regs[0])))
            cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

        u.hook_add(UC_HOOK_CODE, cursor, begin=0x21E9918, end=0x21E9918)
        machines.append(u)
    for case in range(200):
        rng = random.Random(case)
        track = case % 5
        bar = case // 5 % 4
        scene = bytearray(0x30000)
        song = bytes(
            rng.choice((255, 0, 1, 2, 3, 3, 6, 10, 12, 13)) for _ in range(276 * 4)
        )
        scene[0x2BDF9:0x2BE59] = bytes(
            rng.choice((0, 4, 13, 24, 25, 255)) for _ in range(96)
        )
        pack_into("<h", scene, 0x2D7A, case % 2)
        pack_into("<i", scene, 0x2B744, (0, 2, 3)[case % 3])
        pack_into("<i", scene, 0x2B74C, (-4, 0, 8, 28)[case // 3 % 4])
        pack_into(
            "<9i",
            scene,
            0x2BF00,
            12,
            case % 4 * 6,
            12 * (case % 10),
            0,
            case % 3 - 1,
            case % 7 - 3,
            case % 7 - 1,
            3,
            case % 16,
        )
        for a in ROUTINES:
            results = []
            for u in machines:
                trace = []
                u.mem_write(SCENE, bytes(scene))
                u.mem_write(SONG, song)
                for loc, val in [
                    (0x21A2C50, SONG),
                    (0x21A2BAC, bar),
                    (0x21A2C48, track),
                ]:
                    u.mem_write(loc, pack("<I", val))
                u.reg_write(regs[0], SCENE)
                u.reg_write(regs[1], case % 32)
                u.reg_write(UC_ARM_REG_SP, SP)
                u.reg_write(UC_ARM_REG_LR, SP)
                u.emu_start(a, SP, count=100000)
                if (u.reg_read(UC_ARM_REG_PC), u.reg_read(UC_ARM_REG_SP)) != (SP, SP):
                    raise ValueError("bad return")
                results.append(
                    (u.mem_read(SCENE, len(scene)), u.mem_read(SONG, len(song)), trace)
                )
            if results[0] != results[1]:
                raise ValueError(f"case {case} at {a:#x}")
    print(200 * len(ROUTINES), "music edit comparisons passed")


if __name__ == "__main__":
    main()
