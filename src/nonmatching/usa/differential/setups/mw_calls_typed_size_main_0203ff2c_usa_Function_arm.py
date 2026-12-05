import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

SELF = 0x30000000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    row = rng.randrange(5)
    put(SELF + 0x9998, struct.pack("<i", row))
    idx = rng.choice([-1, row * 0x12, rng.randrange(0x5A), rng.randrange(0x5A), rng.getrandbits(32) - (1 << 31)])
    run.u.reg_write(UC_ARM_REG_R1, idx & 0xFFFFFFFF)
