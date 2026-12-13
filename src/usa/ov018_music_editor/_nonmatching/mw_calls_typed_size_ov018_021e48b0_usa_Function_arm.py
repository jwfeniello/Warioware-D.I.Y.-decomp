import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    self_ = 0x30000000 + rng.randrange(0, 0x100) * 4
    run.u.reg_write(UC_ARM_REG_R0, self_)
    put(self_ + 0x26c2, struct.pack("<hh", rng.choice([0, 1, 2, 2, 3, 3, 4, rng.randrange(-8, 8)]),
                                    3 if rng.random() < 0.5 else rng.randrange(-4, 8)))
    put(self_ + 0x2b740, struct.pack("<ii", rng.choice([0, 1, 2, 3, rng.randrange(-4, 8)]),
                                     2 if rng.random() < 0.5 else rng.randrange(4)))
    put(0x021a2c40, struct.pack("<i", 1 if rng.random() < 0.5 else rng.randrange(4)))
