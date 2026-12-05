import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

ENG = 0x30000000
SIZE = 0x2A14


def w32(put, a, v):
    put(a, struct.pack("<I", v & 0xFFFFFFFF))


def w16(put, a, v):
    put(a, struct.pack("<H", v & 0xFFFF))


def setup(run, rng, put):
    idx = rng.randrange(15)
    run.u.reg_write(UC_ARM_REG_R0, ENG)
    run.u.reg_write(UC_ARM_REG_R1, idx)
    w32(put, ENG, rng.randrange(1 << 32))
    for j in range(15):
        o = ENG + 0x50 + j * SIZE
        put(o, bytes([0 if rng.random() < 0.05 else 1]))
        k = rng.randrange(4)
        w32(put, o + 0x54, k)
        for f in (0xB0, 0xC0, 0xD0, 0xE0):
            w32(put, o + k * 4 + f, rng.randrange(-4, 20))
        if j != idx and rng.random() < 0.15:
            w32(put, o + 0x8, 0x10000000)
        else:
            w32(put, o + 0x8, (rng.randrange(-20, 280) << 12) + rng.randrange(0x1000))
        if j != idx and rng.random() < 0.1:
            w32(put, o + 0xC, 0x10000000)
        else:
            w32(put, o + 0xC, (rng.randrange(-20, 220) << 12) + rng.randrange(0x1000))
    o = ENG + 0x50 + idx * SIZE
    w32(put, o + 0x18, rng.choice([0, 1, 2, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 5, 6]))
    w32(put, o + 0x1C, rng.randrange(4))
    w32(put, o + 0x20, rng.randrange(15))
    w32(put, o + 0x10, rng.randrange(-0x20000, 0x20000))
    w32(put, o + 0x14, rng.randrange(-0x20000, 0x20000))
    w32(put, o + 0x24, rng.randrange(0, 256))
    w32(put, o + 0x28, rng.randrange(0, 192))
    w32(put, o + 0x2C, rng.choice([0, 1, 2, 2, 2, 3, 3, 3, 4]))
    w32(put, o + 0x30, rng.choice([0, 1, 1]))
    # Rectangle: sometimes degenerate (hi <= lo) so both layouts are tested.
    x0 = rng.randrange(0, 200)
    y0 = rng.randrange(0, 150)
    w32(put, o + 0x34, x0)
    w32(put, o + 0x3C, x0 + rng.choice([rng.randrange(0, 80), rng.randrange(-20, 5)]))
    w32(put, o + 0x38, y0)
    w32(put, o + 0x40, y0 + rng.choice([rng.randrange(0, 60), rng.randrange(-20, 5)]))
    # Position near the rectangle, inside or outside.
    w32(put, o + 0x8, ((x0 + rng.randrange(-30, 100)) << 12) + rng.randrange(0x1000))
    w32(put, o + 0xC, ((y0 + rng.randrange(-30, 80)) << 12) + rng.randrange(0x1000))
    w16(put, o + 0x44, rng.randrange(0x10000))
    w32(put, o + 0x48, rng.randrange(-0x3000, 0x3000))
    w32(put, o + 0x4C, rng.randrange(-0x3000, 0x3000))


def _bool(rng):
    return 0 if rng.random() < 0.4 else 1


returns = {
    0x02030FEC: lambda rng: rng.randrange(4),
    0x02030964: _bool,
    0x01FF97F0: _bool,
    0x01FFD500: _bool,
    0x01FF909C: lambda rng: rng.choice([0, 1, 2, rng.randrange(100)]),
    0x020B3F68: lambda rng: rng.randrange(0x10000),
    0x01FF80B4: lambda rng: rng.randrange(-0x4000, 0x4000) if rng.random() < 0.5 else rng.randrange(256),
    0x01FF8024: lambda rng: rng.randrange(1 << 32),
    0x020A7C48: lambda rng: rng.randrange(0x3000),
    0x02032284: lambda rng: rng.randrange(0x100),
    0x0208F860: lambda rng: rng.randrange(-0x8000, 0x8000),
}
