import struct
from unicorn.arm_const import UC_ARM_REG_R0

SELF = 0x02300000


def setup(run, rng, put):
    data = bytearray(rng.getrandbits(8) for _ in range(0x60))
    flags = rng.choice([0x10, 0x20, 0x30, 0]) | rng.choice([4, 4, 4, 8]) | rng.randrange(4)
    struct.pack_into("<I", data, 0, flags | (rng.getrandbits(24) << 8))
    data[0x50] = rng.choice([0, 0, 1])
    data[0x51] = rng.choice([0, 1, 1])
    if rng.random() < 0.2:
        struct.pack_into("<I", data, 0x44, 0)
    put(SELF, data)
    run.u.reg_write(UC_ARM_REG_R0, SELF)
