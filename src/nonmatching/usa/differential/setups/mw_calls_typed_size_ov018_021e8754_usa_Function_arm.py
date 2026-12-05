import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

S, W, PREV, TAB, POS = 0x30000000, 0x30200000, 0x30300000, 0x30400000, 0x30500000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, S)
    run.u.reg_write(UC_ARM_REG_R1, W)
    put(S + 0x4B8D, bytes([rng.choice([0, 0, 0, 0x40, rng.randrange(256)])]))
    put(S + 0x26C2, struct.pack("<h", rng.choice([0, 0, 2, 2, 1])))
    put(S + 0x2B744, struct.pack("<i", rng.choice([1, 3, 0])))
    put(S + 0x2B74C, struct.pack("<i", rng.randrange(0, 4)))
    put(S + 0x2B754, struct.pack("<iiii", rng.choice([-1, *range(16)]),
                                 rng.choice([0, PREV, PREV]), rng.randrange(-5, 5), rng.randrange(3)))
    put(S + 0x2BEF8, struct.pack("<8i", *[rng.randrange(-60, 200) for _ in range(8)]))
    put(PREV + 0x38, struct.pack("<hh", rng.randrange(-30, 30), rng.randrange(-30, 30)))
    put(W + 0x10, struct.pack("<h", rng.randrange(-50, 50)))
    put(W + 0x1E, bytes([rng.randrange(4)]))
    put(POS, struct.pack("<H", rng.randrange(0, 256)))
    put(0x021A2C48, struct.pack("<i", rng.choice([0, 1, 2, 3, 4, 4, 4])))
    put(0x021A2C50, struct.pack("<I", TAB))
    put(0x021A2BAC, struct.pack("<i", rng.randrange(2)))
    put(TAB, bytes(rng.choice([0xFF, 0xFF, rng.randrange(25)]) for _ in range(0x300)))


returns = {
    0x2005950: lambda r: POS,
    0x21EC028: lambda r: r.randrange(4),
}
