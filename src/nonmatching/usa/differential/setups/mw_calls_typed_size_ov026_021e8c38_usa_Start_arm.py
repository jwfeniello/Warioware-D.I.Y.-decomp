import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    self = run.u.reg_read(UC_ARM_REG_R0)
    put(self + 0x43e64, bytes([0 if rng.random() < 0.85 else rng.randrange(1, 256)]))
    put(self + 0x43e66, bytes([rng.choice([0, 1, rng.randrange(256)])]))
    put(self + 0x43e58, struct.pack("<i", rng.choice([-1, 0, 1, 2, 3, rng.randrange(-100, 100)])))
    put(0x021a2c44, struct.pack("<i", rng.choice([0, 1, 2, 3, 4, -1])))


returns = {
    0x02039dbc: lambda rng: rng.choice([0, 1]),
}
