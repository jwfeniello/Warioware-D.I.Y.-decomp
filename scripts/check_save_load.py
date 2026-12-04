"""Compare save-copy selection, rollover and date handling against USA retail."""

import random
from struct import pack_into, pack
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_PC, UC_ARM_REG_LR, UC_ARM_REG_SP
from modules import modules
from check_microgame_actions import compile_routine, regs

ENTRY = 0x0202A80C
SAVE = 0x03000000
BUFFER = 0x03100000
STACK = 0x0380F000
HELPERS = {
    0x202B2C0: 1,
    0x2098A98: 1,
    0x2002730: 2,
    0x2006D1C: 4,
    0x202D2DC: 2,
    0x2028870: 1,
    0x202D37C: 0,
    0x202876C: 1,
    0x2095568: 3,
    0x200274C: 1,
    0x20060B8: 2,
}


def main():
    mod = next(m for m in modules("usa") if m.name == "main")
    patch = compile_routine("main_0202a80c_usa_LoadLatestSave", ENTRY, "nonmatching")
    machines = []
    for rebuilt in (False, True):
        u = Uc(UC_ARCH_ARM, UC_MODE_ARM)
        for a, n in [
            (0x2000000, 0x200000),
            (SAVE, 0x30000),
            (BUFFER, 0x6000),
            (STACK - 0xF000, 0x10000),
        ]:
            u.mem_map(a, n)
        u.mem_write(mod.base, mod.data)
        if rebuilt:
            u.mem_write(ENTRY, patch)

        def hook(cpu, pc, size, user):
            args = tuple(cpu.reg_read(r) for r in regs[: HELPERS[pc]])
            trace.append((pc, args))
            v = 0
            if pc == 0x2002730:
                v = BUFFER
            if pc == 0x2006D1C:
                cpu.mem_write(args[2], payload)
            if pc == 0x202D2DC:
                v = (valid >> ((args[1] - BUFFER) // 0x3000)) & 1
            if pc == 0x2028870:
                v = case % 2
            if pc == 0x202D37C:
                v = day
            if pc == 0x2095568:
                cpu.mem_write(args[1], bytes([args[0]]) * args[2])
            cpu.reg_write(regs[0], v)
            cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

        for pc in HELPERS:
            u.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
        machines.append(u)
    for case in range(64):
        rng = random.Random(case)
        valid = case % 4
        day = (20, 32, 40, 90)[case // 4 % 4]
        payload = bytearray(rng.randbytes(0x6000))
        initial = rng.randbytes(0x30000)
        for i in (0, 1):
            pack_into(
                "<I", payload, i * 0x3000 + 0x14, (255, 0, 2, 3)[(case // 4 + i) % 4]
            )
            pack_into("<H", payload, i * 0x3000 + 0x26, 32)
        payload = bytes(payload)
        results = []
        for u in machines:
            trace = []
            u.mem_write(SAVE, initial)
            u.mem_write(0x20C0DFC, pack("<I", 24))
            u.reg_write(regs[0], SAVE)
            u.reg_write(UC_ARM_REG_SP, STACK)
            u.reg_write(UC_ARM_REG_LR, STACK)
            u.emu_start(ENTRY, STACK, count=500000)
            if (u.reg_read(UC_ARM_REG_PC), u.reg_read(UC_ARM_REG_SP)) != (STACK, STACK):
                raise ValueError("bad return")
            results.append((u.mem_read(SAVE, len(initial)), trace))
        if results[0] != results[1]:
            off = next(
                (
                    i
                    for i, (a, b) in enumerate(zip(results[0][0], results[1][0]))
                    if a != b
                ),
                None,
            )
            raise ValueError(
                f"case {case}, offset {off}, calls agree {results[0][1] == results[1][1]}"
            )
    print("64 save-load comparisons passed")


if __name__ == "__main__":
    main()
