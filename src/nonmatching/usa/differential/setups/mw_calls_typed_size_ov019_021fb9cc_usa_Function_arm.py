import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3


def setup(run, rng, put):
    self_ = 0x30000000
    run.u.reg_write(UC_ARM_REG_R0, self_)
    x, y = rng.randrange(-50, 300), rng.randrange(-50, 250)
    run.u.reg_write(UC_ARM_REG_R1, x & 0xFFFFFFFF)
    run.u.reg_write(UC_ARM_REG_R2, y & 0xFFFFFFFF)
    run.u.reg_write(UC_ARM_REG_R3, 0 if rng.random() < 0.2 else rng.randrange(1, 256))
    cur = rng.randrange(15)
    put(self_ + 0x2B768, struct.pack("<i", cur))
    put(self_ + 0x1F508, struct.pack("<i", rng.randrange(15)))
    put(self_ + 0x2B730, struct.pack("<i", rng.choice([0xB, 0x24, 0x2F, 0x36, 0x23, 0x25, 0x30, rng.randrange(64)])))
    put(self_ + 0x2B82E, struct.pack("<hh", x, y))
    if rng.random() < 0.5:
        put(self_ + 0x1F324, struct.pack("<hh", x + 0x20, y + 0x20))
    put(self_ + 0x29E4, bytes([rng.choice([0, 1])]))
    put(0x020C975C, struct.pack("<I", rng.choice([0, 0, rng.randrange(1 << 32)])))
    put(0x020C975C + 0x78, bytes([rng.choice([0, 1])]))


returns = {
    0x02030FEC: lambda rng: rng.randrange(-3, 8) & 0xFFFFFFFF,
}
