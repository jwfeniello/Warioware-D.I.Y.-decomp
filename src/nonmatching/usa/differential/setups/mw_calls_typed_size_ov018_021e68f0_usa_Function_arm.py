import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    self_ = 0x30000000 + rng.randrange(0, 0x100) * 4
    run.u.reg_write(UC_ARM_REG_R0, self_)
    if rng.random() < 0.3:
        run.u.reg_write(UC_ARM_REG_R1, 0)
    put(self_ + 0x4fdd, bytes([rng.randrange(256) & (0xFF if rng.random() < 0.15 else 0xEF)]))
    put(self_ + 0x26c2, struct.pack("<h", rng.choice([0, 1, 2, 3, 3, rng.randrange(-4, 8)])))
    put(self_ + 0x2b774, struct.pack("<i", 1 if rng.random() < 0.5 else rng.randrange(-3, 6)))
    put(0x021a2c48, struct.pack("<i", 4 if rng.random() < 0.5 else rng.randrange(8)))
