import struct
from unicorn.arm_const import UC_ARM_REG_R0


def _size(rng):
    # Retail size = (u16)((0x200 - n) * 2); favour the sizes the switches handle.
    size = rng.choice([0x10, 0x10, 0x10, 0x20, 0x30, 0x40, 0x80, 0x08, 0x12, 0])
    if size == 0:
        return rng.choice([0x200, rng.getrandbits(32)])
    return 0x200 - size // 2


def setup(run, rng, put):
    self = 0x30000000 + rng.randrange(0, 0x100) * 4
    run.u.reg_write(UC_ARM_REG_R0, self)
    put(0x021A2C94, struct.pack("<i", rng.choice([2, 5, 0, 1, 3, rng.getrandbits(31)])))
    put(self + 0x49CE, struct.pack("<h", rng.choice([3, 4, 4, rng.randrange(-2, 8)])))
    put(self + 0x1DE1C, struct.pack("<I", rng.choice([0, 1, 2, 3, 0, 1, 2, 3, 4, rng.getrandbits(32)])))
    put(self + 0x1DE18, bytes([rng.choice([0, 1, rng.randrange(256)])]))
    put(self + 0x1DE08, struct.pack("<h", rng.randrange(-4, 12)))
    put(self + 0x1DE0C, struct.pack("<i", rng.randrange(-4, 12)))
    put(self + 0x2648, struct.pack("<I", rng.choice([0, 2, 3, 4, rng.getrandbits(32)])))


returns = {0x0200AB8C: _size}
