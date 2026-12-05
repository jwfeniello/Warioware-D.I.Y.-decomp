import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    self = run.u.reg_read(UC_ARM_REG_R0)
    state = rng.choice([0, 0, 0, 1, 1, 1, rng.randrange(2, 6)])
    put(self + 0x44fe4, struct.pack("<I", state))
    put(self + 0x44fe3, bytes([0 if rng.random() < 0.6 else rng.randrange(1, 256)]))
    put(self + 0x44ff8, bytes([0 if rng.random() < 0.6 else rng.randrange(1, 256)]))
    put(self + 0x44fdc, struct.pack("<i", rng.randrange(-0x10000, 0x200000)))
    frame = rng.choice([rng.randrange(-3, 80), rng.randrange(150, 450)])
    run.u.reg_write(UC_ARM_REG_R1, ((frame << 12) | rng.randrange(4096)) & 0xFFFFFFFF)
