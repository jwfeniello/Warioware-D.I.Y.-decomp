import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

KEYS = [0, 5, 10, 11, 0x6e, 0x6f, 0x78, 0x79, 0xd2, 0xd3, 0xf0, 0xf1, 0x12c,
        0x12d, 0x186, 0x187, 0x1a4, 0x1a5, 0x1b9, 0x1c3, 0x1cd, 0x1e0, 0x1e1,
        0x21c, 0x21d, 0x227, 0x258, 0x259, 0x262, 0x2a3, 0x2d0, 0x2d1, 0x30c,
        0x30d, 0x348, 0x349, 0x400, 0x437, 0x438]


def setup(run, rng, put):
    p = 0x30000000 + rng.randrange(16) * 4
    run.u.reg_write(UC_ARM_REG_R0, p)
    if rng.random() < 0.7:
        t = rng.choice(KEYS) + rng.choice([-1, 0, 0, 1])
    else:
        t = rng.randrange(-0x20, 0x500)
    run.u.reg_write(UC_ARM_REG_R1, ((t << 12) | rng.randrange(0x1000)) & 0xFFFFFFFF)
    put(p + 0x45BB4, struct.pack("<I", rng.randrange(6) if rng.random() < 0.95 else rng.randrange(1 << 32)))
    put(p + 0x45BB8, struct.pack("<I", rng.randrange(12) if rng.random() < 0.95 else rng.randrange(1 << 32)))
    put(p + 0x45BC0, bytes([rng.choice([0, 0, 1, rng.randrange(256)]) for _ in range(2)]))
    put(p + 0x46304, bytes([rng.choice([0, 0, 1, rng.randrange(256)]) for _ in range(3)]))
    put(p + 0x44F6E, struct.pack("<h", rng.randrange(-200, 100)))
    put(p + 0x44F92, struct.pack("<h", rng.randrange(-200, 100)))
    put(p + 0x4475C, struct.pack("<I", rng.randrange(8)))
