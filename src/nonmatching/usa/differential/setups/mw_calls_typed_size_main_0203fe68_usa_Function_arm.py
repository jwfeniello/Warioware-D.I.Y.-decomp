import struct
from unicorn.arm_const import UC_ARM_REG_R0

SELF = 0x30000000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    put(SELF + 0x9988, struct.pack("<i", rng.choice([0, 1, 1, 1, 2, rng.randrange(-3, 6)])))
    put(SELF + 0x9984, struct.pack("<i", rng.choice([0, 0, 0, 1])))
    put(0x021A2D24 + 0x2A82, [rng.choice([0, 1, 7]) for _ in range(5)])


returns = {0x02029620: lambda rng: rng.choice([0, 1])}
