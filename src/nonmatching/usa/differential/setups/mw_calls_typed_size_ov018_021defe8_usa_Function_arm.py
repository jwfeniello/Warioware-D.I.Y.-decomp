import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    self_ = 0x30000000 + rng.randrange(0, 0x100) * 4
    arg = 0x30100000 + rng.randrange(0, 0x100) * 4
    tab = 0x30200000
    run.u.reg_write(UC_ARM_REG_R0, self_)
    run.u.reg_write(UC_ARM_REG_R1, arg)
    mode = 4 if rng.random() < 0.5 else rng.randrange(8)
    row = rng.randrange(4)
    put(self_ + 0x8268, struct.pack("<III", tab, row, mode))
    flags = rng.randrange(256)
    put(self_ + 0x8274, bytes([flags]))
    b = rng.randrange(256)
    put(arg + 0xbc, bytes([b]))
    want = (b + (flags & ~7)) & 0xFF
    cur = want if rng.random() < 0.2 else rng.randrange(256)
    put(tab + row * 0x114 + mode + 0x111, bytes([cur]))
