import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    self_ = 0x30000000 + rng.randrange(0, 0x100) * 4
    vt = 0x30010000 + rng.randrange(0, 0x40) * 4
    run.u.reg_write(UC_ARM_REG_R0, self_)
    put(vt + 0x38, struct.pack("<I", 0x0200136c))
    for i in range(40):
        put(self_ + 0x458 + i * 0x170, struct.pack("<I", vt))
    for i in range(47):
        put(self_ + 0x3eb0 + i * 0x170, struct.pack("<I", vt))
