import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    p, q = 0x30000000, 0x30008000
    run.u.reg_write(UC_ARM_REG_R0, p)
    run.u.reg_write(UC_ARM_REG_R1, q)
    put(q + 0x2c, bytes([rng.randrange(256)]))
    b = rng.randrange(256)
    if rng.random() < 0.85:
        b |= 4
    put(p + 0x24b4, bytes([b]))
    v = rng.choice([0] + list(range(12)) * 3 + [rng.randrange(1 << 32)])
    put(p + 0x2b50, struct.pack("<I", v))
