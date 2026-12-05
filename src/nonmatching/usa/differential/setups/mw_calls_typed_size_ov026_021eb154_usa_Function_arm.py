import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    self = run.u.reg_read(UC_ARM_REG_R0)
    put(self + 0x43e58, struct.pack("<i", rng.choice([0, 1, 2, 3, rng.randrange(-100, 100)])))


returns = {
    0x02039dbc: lambda rng: rng.choice([0, 1]),
    0x02007eb0: lambda rng: rng.randrange(0, 8),
}
