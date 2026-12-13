import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    self = run.u.reg_read(UC_ARM_REG_R0)
    state = rng.choice([0, 0, 1, 1, 1, 2, 2, rng.randrange(3, 8)])
    put(self + 0x45bc4, struct.pack("<I", state))
    put(self + 0x45bc8, bytes([0 if rng.random() < 0.7 else rng.randrange(1, 256)]))
    put(self + 0x411fc, struct.pack("<I", rng.randrange(5)))
    put(self + 0x4475c, struct.pack("<i", rng.randrange(-1, 4)))
    put(self + 0x411f8, struct.pack("<i", rng.choice([rng.randrange(0, 1100), rng.randrange(-5, 2000)])))
    frame = rng.choice([rng.randrange(-5, 200), rng.randrange(300, 650)])
    run.u.reg_write(UC_ARM_REG_R1, ((frame << 12) | rng.randrange(4096)) & 0xFFFFFFFF)
