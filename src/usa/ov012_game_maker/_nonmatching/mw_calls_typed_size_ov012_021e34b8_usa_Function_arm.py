import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    self, obj = 0x30000000, 0x34000000
    run.u.reg_write(UC_ARM_REG_R0, self)
    run.u.reg_write(UC_ARM_REG_R1, obj)
    put(obj + 0xC, struct.pack("<i", rng.randrange(-4, 0x40) << 12 | rng.randrange(0x1000)))
    put(0x021A2CA8, struct.pack("<i", rng.randrange(0, 15)))


returns = {0x02031188: lambda rng: rng.randrange(-4, 0x20)}
