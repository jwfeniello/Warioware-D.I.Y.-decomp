import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

SELF = 0x02300000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    run.u.reg_write(UC_ARM_REG_R1, rng.choice([3, 3, 3, 4, 5, 5, rng.randrange(8)]))
    put(SELF + 0xd0b, bytes([rng.choice([0, 0, 0x10, 0x20, rng.randrange(256)])]))
    put(SELF + 0xd12, bytes([rng.choice([0, 0, 1, rng.randrange(256)])]))
    put(SELF + 0xd16, struct.pack("<H", rng.choice([0, 0, 1, rng.randrange(0x10000)])))


returns = {0x0220dae0: lambda rng: rng.choice([0, 1])}
