import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    self = 0x30000000
    run.u.reg_write(UC_ARM_REG_R0, self)
    put(self + 0x296A, struct.pack("<h", rng.choice([0, 0, 1, 2, 2, 3, 3, rng.randrange(-2, 6)])))
    put(0x021A2CA8, struct.pack("<i", rng.choice([0, 0, rng.randrange(1, 6), rng.randrange(-2, 6)])))
    put(0x021A2CA4, struct.pack("<i", rng.choice([0, 0, 1, 1, rng.randrange(-2, 4)])))
    put(0x021A2BD4, struct.pack("<i", rng.choice([0, 0, 1, 1, rng.randrange(-2, 4)])))


def zero_mostly(rng):
    return 0 if rng.random() < 0.6 else rng.randrange(1, 4)


returns = {0x02030964: zero_mostly, 0x0203135C: zero_mostly, 0x0203137C: zero_mostly}
