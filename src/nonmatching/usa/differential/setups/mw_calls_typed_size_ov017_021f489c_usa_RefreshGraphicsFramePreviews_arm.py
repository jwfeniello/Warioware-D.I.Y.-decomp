import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    self = 0x30000000
    run.u.reg_write(UC_ARM_REG_R0, self)
    run.u.reg_write(UC_ARM_REG_R1, rng.choice([0, 1, rng.getrandbits(32)]))
    sel = rng.randrange(4)
    put(self + 0x1CDBC, struct.pack("<i", sel))
    put(0x021A2C8C, struct.pack("<i", sel if rng.random() < 0.7 else rng.randrange(4)))
    put(0x021A2C88, struct.pack("<i", rng.randrange(4)))
    put(self + 0x1DD40, struct.pack("<i", rng.randrange(4)))


returns = {0x02031458: lambda rng: rng.randrange(-1, 6)}
