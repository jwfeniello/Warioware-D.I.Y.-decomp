import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    self = 0x30000000
    run.u.reg_write(UC_ARM_REG_R0, self)
    run.u.reg_write(UC_ARM_REG_R1, rng.choice([0, 0, 1, rng.getrandbits(32)]))
    put(self + 0x1CD9C, [0 if rng.random() < 0.9 else rng.randrange(1, 256)])
    put(0x021A2C94, struct.pack("<i", 1 if rng.random() < 0.9 else rng.randrange(-3, 4)))
    put(self + 0x1CDA8, [rng.choice([0, 0, 1, rng.randrange(256)]), rng.choice([0, 0, 1, rng.randrange(256)])])
    put(0x021A2C88, struct.pack("<i", rng.randrange(-1, 5)))
    put(self + 0xEF7C, struct.pack("<I", 0 if rng.random() < 0.5 else rng.getrandbits(32)))


returns = {0x02031458: lambda rng: rng.randrange(-1, 6)}
