import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

def setup(run, rng, put):
    self = 0x30000000
    run.u.reg_write(UC_ARM_REG_R0, self)
    run.u.reg_write(UC_ARM_REG_R1, rng.choice(list(range(8)) + [rng.randrange(1 << 32)]))
    put(self + 0x2DC7C, struct.pack("<I", rng.choice([0x1000, rng.randrange(1 << 32)])))
