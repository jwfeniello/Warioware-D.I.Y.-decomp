import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    s, data = 0x30000000, 0x30001000
    run.u.reg_write(UC_ARM_REG_R0, s)
    run.u.reg_write(UC_ARM_REG_R1, rng.choice([0, 5, 10, 11, 12, 20, 31, 32, 47, 0x7FFFFFFE, 0x7FFFFFFF, rng.randrange(0, 80), rng.randrange(1 << 32)]))
    if rng.random() < 0.5:
        size = rng.randrange(0, 11)
        b = bytes([(size << 1) | (rng.randrange(2) * 0 )]) + bytes(rng.randrange(256) for _ in range(11))
        put(s, b)
    else:
        size = rng.randrange(0, 60)
        cap = rng.choice([11, 16, 32, 48, 64, (size + 0x10) & ~0xF])
        put(s, struct.pack("<III", (cap << 1) | 1, size, data))
    put(data, bytes(rng.randrange(256) for _ in range(128)))
