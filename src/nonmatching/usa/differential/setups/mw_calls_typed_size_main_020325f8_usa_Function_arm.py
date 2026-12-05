import struct
from unicorn.arm_const import UC_ARM_REG_R0

SELF = 0x30000000


def setup(run, rng, put):
    if rng.random() < 0.1:
        return
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    d = bytearray(rng.randrange(256) for _ in range(0x120))
    if rng.random() < 0.9:
        d[0xCC] = rng.choice((1, rng.randrange(256)))
        d[0x20] |= 0x08
        d[0x40] |= 0x01
        d[0xC8:0xCC] = struct.pack("<I", rng.randrange(1, 1 << 32))
    d[0x114:0x118] = struct.pack("<I", rng.choice((0, 1, 2, 2, 3, 4)))
    for off in (0x10, 0x12):
        d[off:off + 2] = struct.pack("<h", rng.randrange(-0x60, 0x120))
    for off in (0xFC, 0xFE):
        d[off:off + 2] = struct.pack("<h", rng.randrange(-8, 8))
    d[0x102] = rng.choice((0, 1))
    d[0x103] = rng.choice((0, 1))
    put(SELF, bytes(d))
