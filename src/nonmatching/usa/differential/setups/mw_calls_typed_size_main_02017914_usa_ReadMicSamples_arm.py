import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2

SELF = 0x02300000
DST = 0x02310000
BASE = 0x02320000

# 0x02093934 busy flag, 0x0209b2dc last sampled address inside the ring buffer.
returns = {
    0x02093934: lambda rng: rng.choice([0, 0, 0, 1]),
    0x0209B2DC: lambda rng: rng.choice([0, BASE - 4, BASE + rng.randrange(0, 0x400), BASE + rng.randrange(0, 0x400)]),
}


def setup(run, rng, put):
    data = bytearray(rng.getrandbits(8) for _ in range(0x40))
    length = 0x400
    struct.pack_into("<II", data, 4, BASE, length)
    struct.pack_into("<I", data, 0x10, rng.choice([3, 3, 3, 2]))
    data[0x2c] = rng.choice([1, 1, 1, 0]) | (rng.getrandbits(7) << 1)
    put(SELF, data)
    put(DST, bytes(rng.getrandbits(8) for _ in range(0x200)))
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    run.u.reg_write(UC_ARM_REG_R1, DST + rng.choice([0, 0, 0, 2]))
    run.u.reg_write(UC_ARM_REG_R2, rng.choice([0x40, 0x100, 0x200, 0x800, 0x42]))
