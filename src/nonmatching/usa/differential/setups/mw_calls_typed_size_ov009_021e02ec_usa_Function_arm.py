import struct
from unicorn.arm_const import UC_ARM_REG_R0

SELF = 0x30000000
VT = 0x30020000


def w(put, a, v):
    put(a, struct.pack("<i", v))


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    w(put, SELF, VT)
    w(put, VT - 0xC, rng.randrange(0, 0x40) * 4)
    w(put, SELF + 0x11244, rng.choice([0, 1, 2, 3, 4, 0, 1, 2, 3, 4, rng.randrange(5, 100)]))
    w(put, SELF + 0x11250, rng.choice([rng.randrange(-0x1000, 0x90000), 0x78000, 0x10000, 0x18000, 0x2000,
                                       rng.randrange(0, 0x3000), rng.randrange(0xe000, 0x1a000)]))
    w(put, SELF + 0x11258, rng.choice([0, rng.randrange(0, 0x90)]))
    w(put, SELF + 0x1125c, rng.randrange(0, 0x80))
    w(put, SELF + 0x11264, rng.choice([rng.randrange(-100, 3000), rng.randrange(0, 0x900)]))
    w(put, SELF + 0x112b0, rng.choice([0, 1, 1, rng.randrange(0, 9)]))
    w(put, SELF + 0x112a4, rng.choice([0, rng.randrange(1, 1000)]))
    k = rng.choice([0, 1, rng.randrange(0, 128)])
    flags = bytearray(rng.randrange(1, 256) for _ in range(128))
    for i in rng.sample(range(128), k):
        flags[i] = 0
    put(SELF + 0x24e8, bytes(flags))
    put(SELF + 0x3b68, bytes(rng.choice([0, 0, 0, rng.randrange(256)]) for _ in range(256)))
