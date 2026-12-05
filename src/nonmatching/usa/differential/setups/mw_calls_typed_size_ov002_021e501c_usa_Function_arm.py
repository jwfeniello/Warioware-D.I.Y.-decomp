import struct
from unicorn.arm_const import UC_ARM_REG_R0

def setup(run, rng, put):
    self = 0x30000000
    run.u.reg_write(UC_ARM_REG_R0, self)
    w = lambda a, v: put(a, struct.pack("<I", v & 0xFFFFFFFF))
    w(self + 0x2DC44, rng.choice([0, 1, 2, 2, 3, 4, 5, 6, 7, rng.randrange(1 << 32)]))
    w(0x021A2C60, rng.choice([0, 0, 1]))
    w(0x020C0B64, rng.choice([4, 4, 0]))
    put(0x021CAD24 + 0xB08, bytes([rng.choice([0, 1, 1])]))

returns = {0x020B6384: lambda rng: rng.choice([0, 0x30100000, 0x30100000, 0x30100000])}
