import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    self_, p = 0x30000000, 0x31000000
    run.u.reg_write(UC_ARM_REG_R0, self_)
    run.u.reg_write(UC_ARM_REG_R1, p)
    flags = rng.randrange(256)
    flags = flags | 0x40 if rng.random() < 0.9 else flags & ~0x40
    put(p + 0x21, bytes([flags]))
    put(p + 0x1E, bytes([rng.randrange(256)]))
    for off in (0x10, 0x54, 0x56):
        put(p + off, struct.pack("<h", rng.randrange(-300, 300)))
    put(self_ + 0x2B82C, bytes([0 if rng.random() < 0.1 else rng.randrange(1, 256)]))
    put(self_ + 0x2B83E, bytes([0 if rng.random() < 0.3 else rng.randrange(1, 256)]))
    for off in range(0x2B82E, 0x2B83E, 2):
        put(self_ + off, struct.pack("<h", rng.randrange(-500, 500)))
    put(self_ + 0x2B730, struct.pack("<i", rng.choice([9, 0x2D, 0x33, 9, 0x2D, 0x33, rng.randrange(64)])))
    cur = rng.randrange(15)
    put(self_ + 0x2B768, struct.pack("<i", cur))
    put(self_ + 0x2B7F4, struct.pack("<i", rng.randrange(1 << 32) - (1 << 31)))
    put(self_ + cur * 0x2A14 + 0x2B9F4, struct.pack("<ii", rng.randrange(-5000, 5000), rng.randrange(-5000, 5000)))
    put(0x020C975C, struct.pack("<I", rng.randrange(1 << 32)))
    put(0x020C975C + 0x78, bytes([rng.choice([0, 1, rng.randrange(256)])]))
    put(0x32000000, struct.pack("<HH", rng.randrange(65536), rng.randrange(65536)))
    put(0x32000100, struct.pack("<HH", rng.randrange(65536), rng.randrange(65536)))


returns = {
    0x02005950: lambda rng: rng.choice([0x32000000, 0x32000100]),
}
