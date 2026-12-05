import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    self_ = 0x30000000
    run.u.reg_write(UC_ARM_REG_R0, self_)
    put(self_ + 0x2B768, struct.pack("<i", rng.randrange(8)))
    put(self_ + 0x2504, struct.pack("<I", rng.randrange(1 << 32)))
    put(self_ + 0x257C, struct.pack("<I", rng.randrange(1 << 32)))
    put(0x021CB850, struct.pack("<I", 0x31000000))


returns = {
    0x021F3FD4: lambda rng: rng.choice([0, 0, 1, 2]),
    0x021F4ABC: lambda rng: rng.choice([0, 0, 0, 1, 3]),
    0x0202DDE8: lambda rng: rng.randrange(8),
}
