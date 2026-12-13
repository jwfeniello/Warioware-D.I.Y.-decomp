import struct
from unicorn.arm_const import UC_ARM_REG_R0

T = 0x021EF7C0


def setup(run, rng, put):
    self = 0x30000000
    run.u.reg_write(UC_ARM_REG_R0, self)
    w = lambda a, v: put(a, struct.pack("<I", v & 0xFFFFFFFF))
    x = rng.choice([0, rng.randrange(1 << 32)])
    y = rng.randrange(1 << 32)
    w(self + 0x6BF8, x)
    w(self + 0x6BFC, y)
    for o in (0x1A8, 0x300):
        k = rng.randrange(4)
        tx = x if k else rng.randrange(1 << 32)
        ty = (y + 0x70) if k == 1 else rng.randrange(1 << 32)
        w(T + o, tx)
        w(T + o + 4, ty)
