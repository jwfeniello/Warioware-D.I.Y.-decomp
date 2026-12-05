import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

P = 0x30000000        # self
Q = 0x30100000        # touch/param record
S = 0x30200000        # u16 returned through 02005950


def w32(put, address, value):
    put(address, struct.pack("<I", value & 0xFFFFFFFF))


def w16(put, address, value):
    put(address, struct.pack("<H", value & 0xFFFF))


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, P)
    run.u.reg_write(UC_ARM_REG_R1, Q)
    put(Q, bytes(rng.randrange(256) for _ in range(0x60)))
    w16(put, S, rng.randrange(0x10000))

    put(P + 0x1cda0, bytes([rng.choice([1, 1, 1, 1, 0]), rng.randrange(256),
                            rng.randrange(256), rng.choice([0, 1])]))
    put(P + 0x1cd9c, bytes([rng.choice([0, 0, 1]), 0, rng.randrange(256)]))
    put(P + 0x1cdcf, bytes([rng.choice([0, 1])]))
    put(P + 0x1cdab, bytes([rng.randrange(256)]))
    put(P + 0x90c4, bytes([rng.randrange(256)]))
    put(P + 0x1b990, bytes([rng.randrange(256)]))
    mode = rng.choice([0, 1, 2, 3, 4, 5, 6, 7, 8, 8, 8, 9, 9, 9, rng.randrange(-2, 12)])
    w16(put, P + 0x2c62, mode)
    w16(put, P + 0x5df6, rng.choice([0, 1, 2, 3, 4, 4, 5]))
    w16(put, P + 0x3bd2, rng.randrange(-1, 10))
    state = rng.choice([0, 1, 2, 3, 4, 5, 5, 5, 6, 8, 12, 16, 17, 0x12, 0x13,
                        rng.randrange(0, 20)])
    w32(put, P + 0x1cd94, state)
    w32(put, P + 0x1dd40, rng.randrange(4))
    for off in (0x1dda0, 0x1dda4, 0x1dda8, 0x1ddac):
        w32(put, P + off, rng.randrange(0, 32))
    for off in (0x1dd84, 0x1dd5c, 0x1dd60, 0x1dddc, 0x1dde0, 0x1dd64, 0x1dd68):
        w32(put, P + off, rng.randrange(-8, 64))
    w32(put, P + 0x1de48, rng.getrandbits(32))

    w32(put, 0x021A2C88, rng.randrange(4))
    put(0x020C975C + 0x78, bytes([rng.choice([0, 1, 1])]))
    w32(put, 0x020C975C, rng.choice([0, 0x100, 0x200, 0x300, rng.getrandbits(32)]))


returns = {
    0x021F5F7C: lambda rng: rng.choice([0, 0, 0, 0, 1]),
    0x021F4EA4: lambda rng: rng.choice([0, 0, 0, 0, 1]),
    0x02005950: lambda rng: S,
    0x021F5CD8: lambda rng: rng.randrange(-4, 36),
    0x021F5D20: lambda rng: rng.randrange(-4, 36),
    0x021F5D68: lambda rng: rng.randrange(-4, 36),
    0x021F5DA8: lambda rng: rng.randrange(-4, 36),
    0x01FF8A38: lambda rng: rng.randrange(2),
    0x021F5DE8: lambda rng: rng.randrange(2),
    0x021F50A8: lambda rng: rng.choice([0, 1]),
}
