import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

SELF = 0x02300000
VALUE = 0x02310000


def value(rng):
    # 0x02018080 returns a pointer to one history byte; cluster the values so
    # neighbours and repeats occur.
    return VALUE + rng.choice([0, 0, 1, 2, 3, 4, 5, 6, 7])


returns = {0x02018080: value, 0x020A7C48: lambda rng: rng.choice([0, 1, 1, 2, 5, -1])}


def setup(run, rng, put):
    put(VALUE, bytes([0, 10, 11, 12, 30, 10, 11, 200]))
    n = rng.randrange(1, 33)
    data = bytearray(rng.getrandbits(8) for _ in range(0x40))
    struct.pack_into("<I", data, 0x2c, rng.choice([n, n + 3, 40, max(0, n - 1)]))
    put(SELF, data)
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    run.u.reg_write(UC_ARM_REG_R1, n)
