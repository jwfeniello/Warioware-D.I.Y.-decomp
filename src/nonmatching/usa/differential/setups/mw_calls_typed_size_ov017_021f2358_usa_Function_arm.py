# The tile loops run about 11x16x16 iterations; give both copies room to finish.
steps = 400000
import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    self = run.u.reg_read(UC_ARM_REG_R0)
    put(0x021A2C94, struct.pack("<i", rng.choice([2, 5, 0, 1, rng.randrange(8)])))
    put(self + 0x49CE, struct.pack("<h", rng.choice([3, 4, 3, 4, rng.randrange(5)])))
