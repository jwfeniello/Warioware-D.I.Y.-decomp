import struct
from unicorn.arm_const import UC_ARM_REG_R0

SELF = 0x30000000
VT = 0x32000000


def setup(run, rng, put):
    w = lambda a, v: put(a, struct.pack("<I", v & 0xFFFFFFFF))
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    w(SELF, VT)
    w(VT + 0xAC, 0x34000000)
    w(SELF + 0x3F824, VT + 0x100)
    w(VT + 0x108, 0x34000100)
    w(0x21A2C38, rng.choice([2, 2, 10, 10, rng.randrange(13)]))
    w(0x21A2C80, rng.choice([rng.randrange(5), rng.randrange(23)]))
    w(0x21A2C78, rng.randrange(23))
    w(0x21CAD24 + 0xB54, rng.randrange(8))


returns = {
    0x202BDDC: lambda rng: rng.randrange(2),
}
