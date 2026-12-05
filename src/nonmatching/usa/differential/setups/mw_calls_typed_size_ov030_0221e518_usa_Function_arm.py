import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3

GAME = 0x30000000
SUB = 0x30001000
SP0 = 0x0F800000 - 0x400


def small(rng):
    return rng.choice([0, 0, 1, 2, 3, 4, rng.randrange(8)])


def setup(run, rng, put):
    u = run.u
    ident = rng.randrange(1, 8)
    u.reg_write(UC_ARM_REG_R0, ident)
    u.reg_write(UC_ARM_REG_R1, rng.choice([0, 0, 1, rng.randrange(8)]))
    u.reg_write(UC_ARM_REG_R2, rng.choice([0, 0, 1, rng.randrange(8)]))
    mode = rng.choice([0, 1, 2, 3, 3, rng.randrange(8)])
    u.reg_write(UC_ARM_REG_R3, mode)
    u.mem_write(SP0, struct.pack("<I", rng.choice([0, 0, 1])))

    g = bytearray(rng.randrange(256) for _ in range(0x210))
    struct.pack_into("<I", g, 0x10, SUB)
    state = rng.choice([0, 0, 1, 1, 2, 2, 3])
    g[0x15] = state
    g[0x14] = rng.randrange(3)
    g[0x16] = rng.randrange(3)
    g[0x17] = rng.choice([0, 1])
    g[0x1a9] = rng.choice([0, 0, 0, 1])
    struct.pack_into("<H", g, 0x1a, rng.choice([0, 0, 1]))
    struct.pack_into("<I", g, 0x1c, rng.choice([0, 0, 1]))
    struct.pack_into("<I", g, 0x1a0, rng.choice([3, 4, 10, 10, rng.randrange(12)]))
    struct.pack_into("<i", g, 0x200, ident + rng.choice([-2, -1, 0, 1]))
    struct.pack_into("<i", g, 0x20, rng.choice([ident, ident + 1, rng.randrange(8)]))
    struct.pack_into("<i", g, 0x204, rng.choice([0, ident, ident, ident + 1]))
    struct.pack_into("<i", g, 0x208, rng.choice([0, 0, ident, ident + 1]))
    if rng.random() < 0.5:
        # Keep mode consistent with the state often enough to reach deeper checks.
        u.reg_write(UC_ARM_REG_R3, state)
    put(GAME, g)
    put(SUB + 0xb4, struct.pack("<I", rng.choice([0, 0, 1])))
    put(0x02252A1C + 0x1C, bytes([rng.choice([0, 1, 1]), rng.choice([0, 1, 1])]))


returns = {
    0x022209F4: lambda rng: 0xFF if rng.random() < 0.9 else rng.randrange(0x100),
    0x02221B20: lambda rng: GAME,
    0x0205DD50: lambda rng: rng.choice([0, 1, 1, 1]),
    0x02219704: lambda rng: rng.choice([-1, 0, 1, 2]),
    0x02220984: lambda rng: rng.choice([0, 1, 1]),
    0x0221EA68: lambda rng: rng.choice([0, 1]),
}
