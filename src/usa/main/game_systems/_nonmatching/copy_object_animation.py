import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3

SP0 = 0x0F800000 - 0x400
S = 0x30000000


def pick(rng, n):
    return rng.randrange(n) if rng.random() < 0.95 else rng.choice([-1, n, n + 3])


def setup(run, rng, put):
    a, b = pick(rng, 15), pick(rng, 15)
    if rng.random() < 0.3:
        b = a
    run.u.reg_write(UC_ARM_REG_R0, S)
    run.u.reg_write(UC_ARM_REG_R1, a & 0xFFFFFFFF)
    run.u.reg_write(UC_ARM_REG_R2, b & 0xFFFFFFFF)
    run.u.reg_write(UC_ARM_REG_R3, pick(rng, 4) & 0xFFFFFFFF)
    d = pick(rng, 4)
    flag = rng.choice([0, 1, rng.randrange(256)])
    dx, dy = rng.randrange(-20, 20), rng.randrange(-20, 20)
    run.u.mem_write(SP0, struct.pack("<iIii", d, flag, dx, dy))
    for g in range(15):
        put(S + 0xB104 + g * 0x88, bytes([rng.randrange(3)]))
        for e in range(4):
            put(S + 0xB11A + g * 0x88 + e * 0x1C, bytes([rng.randrange(4)]))


returns = {
    0x2031458: lambda r: 0 if r.random() < 0.1 else 1,
    0x202ED94: lambda r: 0 if r.random() < 0.1 else 1,
    0x20318E8: lambda r: r.randrange(2),
    0x2030FEC: lambda r: r.randrange(2),
    0x202EED8: lambda r: 0 if r.random() < 0.1 else 1,
}
