import struct
from unicorn.arm_const import UC_ARM_REG_R2, UC_ARM_REG_R3

SP0 = 0x0F800000 - 0x400


def setup(run, rng, put):
    if rng.random() < 0.85:
        run.u.reg_write(UC_ARM_REG_R2, rng.randrange(-1, 16) & 0xFFFFFFFF)
        run.u.reg_write(UC_ARM_REG_R3, rng.randrange(-1, 5) & 0xFFFFFFFF)
        run.u.mem_write(SP0, struct.pack("<i", rng.randrange(-1, 5)))


returns = {0x02031458: lambda rng: rng.randrange(0, 6)}
