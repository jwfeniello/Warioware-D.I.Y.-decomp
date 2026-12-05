import struct
from unicorn.arm_const import UC_ARM_REG_R0


def w32(put, a, v):
    put(a, struct.pack("<I", v & 0xFFFFFFFF))


def setup(run, rng, put):
    self_ = 0x30000000 + rng.randrange(0x100) * 4
    run.u.reg_write(UC_ARM_REG_R0, self_)
    w32(put, self_ + 0x2B730, rng.choice([0, 0, 1, 0xD, 0xD, 0x40, 0x41, 2, rng.randrange(0x50)]))
    w32(put, self_ + 0x2B808, rng.randrange(3, 9))
    w32(put, self_ + 0x2B76C, rng.randrange(4))


returns = {
    0x02030D4C: lambda rng: 0 if rng.random() < 0.5 else rng.randrange(1, 4),
    0x02030D60: lambda rng: 0 if rng.random() < 0.5 else rng.randrange(1, 4),
}
