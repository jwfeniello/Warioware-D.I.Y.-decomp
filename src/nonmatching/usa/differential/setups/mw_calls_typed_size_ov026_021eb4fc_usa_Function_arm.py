import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

SELF = 0x02300000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    f = rng.choice([rng.randrange(0, 0x23), rng.randrange(0x23, 0x78), rng.randrange(0x78, 0x100), rng.randrange(0x100)])
    run.u.reg_write(UC_ARM_REG_R1, (f << 12) | rng.randrange(0x1000))
    put(SELF + 0x43e54, struct.pack("<ii", rng.randrange(6), rng.choice([-1, -1, 0, rng.randrange(8)])))
    put(SELF + 0x43e66, bytes([rng.choice([0, 1])]))
    put(0x021a2c44, struct.pack("<i", rng.randrange(6)))
