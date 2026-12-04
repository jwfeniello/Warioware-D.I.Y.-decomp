"""Compare object bounds and object-to-object pixel collisions with USA retail."""

from struct import pack_into, unpack_from
import random
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_SP, UC_ARM_REG_LR, UC_ARM_REG_PC
from check_microgame_actions import compile_routine, regs
from modules import modules

A, B, GAME, SP, END = 0x3000000, 0x3003000, 0x3007000, 0x300E000, 0x300F000
BOUNDS, OVERLAP = 0x1FF94C8, 0x1FF97F0


def main():
    mod = next(m for m in modules("usa") if m.name == "itcm")
    machines = []
    for rebuilt in (False, True):
        u = Uc(UC_ARCH_ARM, UC_MODE_ARM)
        u.mem_map(0x1FF0000, 0x100000)
        u.mem_map(A, 0x10000)
        u.mem_write(mod.base, mod.data)
        if rebuilt:
            for addr, name in [
                (BOUNDS, "FindAnimationContactBounds"),
                (OVERLAP, "TestMicrogameObjectOverlap"),
            ]:
                u.mem_write(
                    addr,
                    compile_routine(f"itcm_{addr:08x}_usa_{name}", addr, "nonmatching"),
                )

        def query(cpu, pc, n, user):
            obj = cpu.reg_read(regs[1])
            if cpu.reg_read(regs[0]) != GAME or obj not in (0, 1):
                raise ValueError("invalid size lookup")
            cpu.reg_write(regs[0], sides[obj] // 16 - 1)
            cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

        u.hook_add(UC_HOOK_CODE, query, begin=0x2030FEC, end=0x2030FEC)
        machines.append(u)

    def call(u, addr, *args):
        for reg, val in zip(regs, args):
            u.reg_write(reg, val)
        u.reg_write(UC_ARM_REG_SP, SP)
        u.reg_write(UC_ARM_REG_LR, END)
        u.emu_start(addr, END, count=50000)
        if (u.reg_read(UC_ARM_REG_PC), u.reg_read(UC_ARM_REG_SP)) != (END, SP):
            raise ValueError("bad return")
        return u.reg_read(regs[0])

    rng = random.Random(298)
    hits = 0
    for case in range(1024):
        sides = [16 * (1 + case % 4), 16 * (1 + case // 4 % 4)]
        positions = [
            (0, 0),
            (rng.randrange(-64, 65), rng.randrange(-64, 65)) if case % 3 else (0, 0),
        ]
        points = []
        objects = []
        bounds = []
        all_frames = case // 16 % 2
        for obj, (side, (ox, oy)) in enumerate(zip(sides, positions)):
            data = bytearray(0x2A14)
            bank = rng.randrange(4)
            frame = rng.randrange(4)
            pack_into(
                "<ii",
                data,
                8,
                (ox + side // 2) * 4096 + 53,
                (oy + side // 2) * 4096 + 37,
            )
            pack_into("<ii", data, 0x50, obj, bank)
            pack_into("<i", data, 0x60, frame)
            expected = []
            for animation in range(4):
                union = set()
                for f in range(4):
                    pts = {
                        (rng.randrange(side), rng.randrange(side))
                        for _ in range(case % 7)
                    }
                    if case % 3 == 0:
                        pts.add((0, 0))
                    for x, y in pts:
                        data[0xF0 + animation * 0xA00 + f * 512 + y * 8 + x // 8] |= (
                            1 << (x % 8)
                        )
                    union.update(pts)
                    if animation == bank and f == frame and not all_frames:
                        points.append({(ox + x, oy + y) for x, y in pts})
                for x, y in union:
                    data[0x8F0 + animation * 0xA00 + y * 8 + x // 8] |= 1 << (x % 8)
                if animation == bank and all_frames:
                    points.append({(ox + x, oy + y) for x, y in union})
                expected.append(
                    (
                        side - 1 - max(x for x, y in union),
                        min(x for x, y in union),
                        min(y for x, y in union),
                        side - 1 - max(y for x, y in union),
                    )
                    if union
                    else (0, 0, 0, 0)
                )
            objects.append(bytes(data))
            bounds.append(expected)
        hit = bool(points[0] & points[1])
        hits += hit
        for u in machines:
            for obj, addr in enumerate((A, B)):
                u.mem_write(addr, objects[obj])
                call(u, BOUNDS, addr, GAME)
                data = u.mem_read(addr, 0xF0)
                for bank in range(4):
                    if (
                        tuple(
                            unpack_from("<i", data, o + 4 * bank)[0]
                            for o in (0xB0, 0xC0, 0xD0, 0xE0)
                        )
                        != bounds[obj][bank]
                    ):
                        raise ValueError(f"wrong bounds on {case}")
            if call(u, OVERLAP, A, GAME, B, all_frames) != hit:
                raise ValueError(f"wrong overlap on {case}")
    print(f"1024 object pairs passed, including {hits} collisions")


if __name__ == "__main__":
    main()
