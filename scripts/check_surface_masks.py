"""Compare surface mask extraction and scaled drawing against retail ARM code."""

import random
from struct import pack, pack_into
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_SP, UC_ARM_REG_LR, UC_ARM_REG_PC
from check_microgame_actions import compile_routine, regs
from modules import modules

SURFACE, PIXELS, MASK, STACK = 0x3000000, 0x3001000, 0x3008000, 0x300F000
END = STACK + 0x100
EXTRACT, DRAW = 0x1FF8D74, 0x1FF8F88


def main():
    m = next(m for m in modules("usa") if m.name == "itcm")
    machines = []
    for rebuilt in (False, True):
        u = Uc(UC_ARCH_ARM, UC_MODE_ARM)
        u.mem_map(0x1FF0000, 0x100000)
        u.mem_map(SURFACE, 0x10000)
        u.mem_write(m.base, m.data)
        if rebuilt:
            for addr, name in [
                (EXTRACT, "ExtractSurfacePixelMask"),
                (DRAW, "DrawScaledTileMask"),
            ]:
                u.mem_write(
                    addr,
                    compile_routine(f"itcm_{addr:08x}_usa_{name}", addr, "nonmatching"),
                )

        def helper(cpu, pc, size, user):
            args = tuple(cpu.reg_read(r) for r in regs)
            if pc == 0x20080C8:
                trace.append((pc, args[:3]))
                cpu.reg_write(regs[0], PIXELS + (left + top * 8) * tile_size)
            else:
                trace.append((pc, args))
            cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

        for pc in (0x20080C8, 0x1FF89BC):
            u.hook_add(UC_HOOK_CODE, helper, begin=pc, end=pc)
        machines.append(u)
    rng = random.Random(495)
    for case in range(96):
        left, top = rng.randrange(3), rng.randrange(2)
        width, height = case % 5, case // 5 % 4
        tile_size = 64 if case % 2 else 32
        surface = bytearray(40)
        pack_into("<i", surface, 12, 8)
        pack_into("<H", surface, 20, int(tile_size == 64))
        pack_into(
            "<4i",
            surface,
            24,
            8 * left,
            8 * (left + width),
            8 * top,
            8 * (top + height),
        )
        pixels = rng.randbytes(0x4000)
        mask = rng.randbytes(0x5000)
        for addr in (EXTRACT, DRAW):
            results = []
            for u in machines:
                trace = []
                for base, data in [(SURFACE, surface), (PIXELS, pixels), (MASK, mask)]:
                    u.mem_write(base, bytes(data))
                for r, v in zip(
                    regs, (SURFACE, MASK, [15, 240, 0, 3, 255][case % 5], 129)
                ):
                    u.reg_write(r, v)
                u.reg_write(UC_ARM_REG_SP, STACK)
                u.reg_write(UC_ARM_REG_LR, END)
                u.mem_write(STACK, pack("<I", case % 4 + 1))
                u.emu_start(addr, END, count=1000000)
                if (u.reg_read(UC_ARM_REG_PC), u.reg_read(UC_ARM_REG_SP)) != (
                    END,
                    STACK,
                ):
                    raise ValueError("bad return")
                results.append((trace, u.mem_read(SURFACE, 0xD000)))
            if results[0] != results[1]:
                raise ValueError(f"surface case {case}, function {addr:#x}")
    print("192 surface comparisons passed")


if __name__ == "__main__":
    main()
