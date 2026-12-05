import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    self = run.u.reg_read(UC_ARM_REG_R0)
    put(self + 0x1DE00, struct.pack("<i", rng.choice([0, 1, 2, 3, 0, 1, 2, 3, rng.randrange(1 << 31)])))
    put(self + 0x1DDFC, bytes([rng.choice([0, 1, rng.randrange(256)])]))
    half = rng.randrange(4, 40)
    put(self + 0x2534, struct.pack("<i", half))
    put(0x021A2C94, struct.pack("<i", rng.choice([2, 5, 0, 1, rng.randrange(8)])))
    idx = rng.randrange(0, half) if rng.random() < 0.9 else rng.randrange(1 << 32)
    put(0x021A2BB4, struct.pack("<I", idx))
