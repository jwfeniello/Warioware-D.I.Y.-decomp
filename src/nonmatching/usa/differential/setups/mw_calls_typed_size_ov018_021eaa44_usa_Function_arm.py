import struct
from unicorn.arm_const import UC_ARM_REG_R0

S = 0x30000000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, S)
    put(S + 0xAFC8, struct.pack("<h", rng.randrange(-100, 300)))
    put(0x021A2C48, struct.pack("<i", rng.choice([0, 1, 2, 3, 4, 4, 4])))
    put(0x021A2BAC, struct.pack("<i", rng.randrange(2)))
    put(S + 0x2B781, bytes(rng.choice([0xFF, rng.randrange(25)]) for _ in range(0x300)))
    for i in range(0x20):
        o = S + 0x175BC + i * 0x170
        put(o + 0x14, struct.pack("<h", rng.randrange(-200, 200)))
        put(o + 0x20, bytes([rng.randrange(256)]))
