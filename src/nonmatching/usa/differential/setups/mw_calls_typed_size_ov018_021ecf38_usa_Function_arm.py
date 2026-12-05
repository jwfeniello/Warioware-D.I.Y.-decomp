import struct
from unicorn.arm_const import UC_ARM_REG_R0

S, T, TAB, ALT = 0x30000000, 0x30300000, 0x30400000, 0x30500000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, S)
    put(S + 0x10, struct.pack("<I", T))
    n = rng.randrange(0, 4)
    put(T + 0x6C, struct.pack("<i", n))
    put(T + 0x4C, struct.pack("<4i", *[rng.choice([10, 10, rng.randrange(20)]) for _ in range(4)]))
    put(0x021A2B75, bytes([rng.choice([0, 1, 1])]))
    put(0x021A2BFC, struct.pack("<i", rng.randrange(0, 5)))
    put(0x021A2C1C, struct.pack("<I", rng.choice([0, TAB])))
    put(0x021A2C48, struct.pack("<i", rng.randrange(6)))
    put(0x021CAD24 + 0xB2C, struct.pack("<I", ALT))
    put(TAB + 6, bytes([rng.randrange(0, 8)]))
    put(ALT + 0x106, bytes([rng.randrange(0, 8)]))
    put(0x021A5E24 + 6, bytes([rng.randrange(0, 8)]))


returns = {
    0x21ED3C8: lambda r: r.choice([0, 0, 0, 1]),
}
