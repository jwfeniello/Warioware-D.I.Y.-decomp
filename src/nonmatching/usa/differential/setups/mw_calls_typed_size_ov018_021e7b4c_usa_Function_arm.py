import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

HP = 0x35000000


def w32(put, a, v):
    put(a, struct.pack("<I", v & 0xFFFFFFFF))


def setup(run, rng, put):
    self_ = 0x30000000 + rng.randrange(0x100) * 4
    p = 0x33000000 + rng.randrange(0x100) * 4
    run.u.reg_write(UC_ARM_REG_R0, self_)
    run.u.reg_write(UC_ARM_REG_R1, p)
    put(self_ + 0x4B8D, [0 if rng.random() < 0.9 else 0x40])
    put(self_ + 0x2B770, [rng.choice([0, 1]), 0 if rng.random() < 0.9 else 1])
    put(self_ + 0x26C2, struct.pack("<h", rng.choice([0, 0, 1, 1, 2, 2, 3])))
    w32(put, self_ + 0x2B74C, rng.randrange(8))
    w32(put, self_ + 0x2B744, rng.choice([0, 1, 2, 2, 3, 4]))
    lo_x, lo_y = rng.randrange(0x40, 0x80), rng.randrange(0x30, 0x60)
    wide = rng.random() < 0.6
    w32(put, self_ + 0x2BF00, lo_x if wide else 0x1000)
    w32(put, self_ + 0x2BF04, lo_y if wide else 0x1000)
    w32(put, self_ + 0x2BF08, lo_x + 0x80)
    w32(put, self_ + 0x2BF0C, lo_y + 0x80)
    put(p + 0x10, struct.pack("<h", rng.randrange(-0x20, 0x20)))
    put(p + 0x1E, [rng.randrange(8)])
    put(HP, struct.pack("<H", rng.randrange(0x40)))
    w32(put, 0x021A2C48, rng.choice([0, 1, 2, 3, 4, 4, 4]))
    base = 0x34000000
    w32(put, 0x021A2C50, base)
    bac = rng.randrange(2)
    w32(put, 0x021A2BAC, bac)
    region = base + bac * 0x114
    vals = [rng.choice([0xFF, 0xFF, 0, 1, 2, 3, rng.randrange(0x19)]) for _ in range(0x200)]
    put(region, vals)


def _small(hi):
    return lambda rng: rng.randrange(hi)


returns = {
    0x021EC084: lambda rng: 0 if rng.random() < 0.9 else 1,
    0x02005950: lambda rng: HP,
    0x021E6D90: lambda rng: rng.randrange(0x60),
    0x020B3F68: _small(4),
    0x021EC028: lambda rng: -1 if rng.random() < 0.3 else rng.randrange(4),
}
