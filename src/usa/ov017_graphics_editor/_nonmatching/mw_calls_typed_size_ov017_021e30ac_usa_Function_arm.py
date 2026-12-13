import struct
from unicorn.arm_const import UC_ARM_REG_R0

SELF = 0x30000000
VT = 0x32000000
BUF = 0x33000000


def setup(run, rng, put):
    w = lambda a, v: put(a, struct.pack("<I", v & 0xFFFFFFFF))
    b = lambda a, v: put(a, bytes([v & 0xFF]))
    h = lambda a, v: put(a, struct.pack("<H", v & 0xFFFF))
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    # vtable with a virtual-base offset at -0xc
    w(SELF, VT + 0x10)
    w(VT + 4, rng.choice([0, 0x40, 0x100]))
    w(SELF + 0x38, VT + 0x100)
    w(SELF + 0x1B970, VT + 0x100)
    w(VT + 0x10C, 0x34000000)
    w(VT + 0x12C, 0x34000100)
    b(SELF + 0x1DDEC, rng.choice([0, 0, 1]))
    b(SELF + 0x14A38, rng.randrange(256) & ~8 if rng.random() < 0.85 else 8)
    w(SELF + 0x1BEF4, 0 if rng.random() < 0.8 else 1)
    b(SELF + 0x58, rng.randrange(256) & 0x7F if rng.random() < 0.75 else 0x80)
    b(SELF + 0x8E70, rng.randrange(256) & 0x7F if rng.random() < 0.75 else 0x80)
    # pad state
    put(0x20C975C, struct.pack("<I", rng.getrandbits(12)))
    b(0x20C975C + 0x78, rng.choice([0, 1, 1, 1]))
    for off in (0x1DD7C, 0x1DD80, 0x1DD74, 0x1DD78):
        w(SELF + off, rng.choice([-1, 0, 0, 1]))
    w(SELF + 0x1CD94, rng.randrange(20))
    for off in (0xB788, 0xB8F8, 0xBBD8, 0xBA68):
        b(SELF + off, rng.randrange(256))
    x = rng.randrange(-50, 50)
    y = rng.randrange(-50, 50)
    w(SELF + 0x1DD64, x)
    w(SELF + 0x1DD68, y)
    w(SELF + 0x1DD4C, x if rng.random() < 0.5 else rng.randrange(-50, 50))
    w(SELF + 0x1DD50, y if rng.random() < 0.5 else rng.randrange(-50, 50))
    w(SELF + 0x1DD84, rng.randrange(1, 8))
    w(SELF + 0x1CDC8, rng.randrange(0, 100))
    for off in (0x1DDE4, 0x1DDE8):
        w(SELF + off, rng.choice([0, 0, 1, -1, 3]))
    gidx = rng.randrange(3)
    w(0x21A2C88, gidx)
    w(0x21A2BCC, rng.randrange(3))
    w(0x21A2C8C, rng.randrange(3))
    w(0x21A2C94, rng.randrange(7))
    w(0x21CAD24 + 0xB2C, BUF)
    for off in (0x1CD9E, 0x23E54, 0x23E55, 0x23E56, 0x1CD9C, 0x1CD9D, 0x1CDA7,
                0x1CDAA, 0x1CDA9, 0x1CDA5):
        b(SELF + off, rng.choice([0, 0, 1]))
    page = rng.randrange(16)
    w(SELF + 0x44, (rng.getrandbits(32) & ~(0xF << 14)) | (page << 14))
    w(SELF + 0x1CDD0, page if rng.random() < 0.5 else rng.randrange(16))
    w(SELF + 0x1DE38, rng.randrange(8))
    w(SELF + 0x1DD40, rng.randrange(2))
    # nibble-merge buffers
    w(SELF + (gidx << 7) + 0x1D244, 0 if rng.random() < 0.15 else BUF + 0x100)
    w(SELF + (gidx << 7) + 0x1D248, rng.randrange(0, 9))
    w(SELF + 0x1D944, 0 if rng.random() < 0.15 else BUF + 0x200)
    w(SELF + 0x1D8C4, 0 if rng.random() < 0.15 else BUF + 0x300)
    for g in range(3):
        for l in range(2):
            w(SELF + (g << 8) + (l << 7) + 0x1CE44, BUF + 0x400)
    put(BUF + 0x100, bytes(rng.randrange(256) for _ in range(0x400)))
    hv = rng.randrange(2)
    put(BUF + 0x800, struct.pack("<4H", hv, 1, hv, rng.randrange(2)))
    w(BUF + 0xEA6C, rng.choice([0, 5, 0x9E33F, 0x9E340, 0x9E341]))


returns = {
    0x2031458: lambda rng: rng.randrange(-1, 4),
    0x2005950: lambda rng: BUF + 0x800 + 4 * rng.randrange(2),
}
