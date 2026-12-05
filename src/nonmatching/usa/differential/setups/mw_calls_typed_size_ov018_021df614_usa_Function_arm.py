import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    self_ = 0x30000000 + rng.randrange(0, 0x100) * 4
    tab = 0x30200000
    run.u.reg_write(UC_ARM_REG_R0, self_)
    if rng.random() < 0.2:
        run.u.reg_write(UC_ARM_REG_R1, 0)
    mode = 4 if rng.random() < 0.5 else rng.randrange(8)
    row = rng.randrange(4)
    put(self_ + 0x8268, struct.pack("<III", tab, row, mode))
    put(tab + row * 0x114 + mode + 0x111, bytes([rng.randrange(0x30)]))
