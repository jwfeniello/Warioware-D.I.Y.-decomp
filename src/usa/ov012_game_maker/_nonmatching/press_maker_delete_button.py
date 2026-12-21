import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    self = 0x30000000
    run.u.reg_write(UC_ARM_REG_R0, self)
    put(self + 0x296A, struct.pack("<h", rng.choice([0, 0, 0, 1, 2, rng.randrange(-2, 5)])))
    put(0x021A2CA8, struct.pack("<i", rng.choice([0, 0, rng.randrange(1, 6)])))
    put(0x021A2CA4, struct.pack("<i", rng.randrange(0, 4)))


returns = {0x02030A34: lambda rng: 0 if rng.random() < 0.5 else rng.randrange(1, 4)}
