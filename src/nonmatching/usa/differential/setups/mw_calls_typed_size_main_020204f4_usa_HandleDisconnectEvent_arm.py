import struct
from unicorn.arm_const import UC_ARM_REG_R1

E = 0x30010000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R1, E)
    status = rng.choice([0, 0, 0, 0, 9, 0xD, 0xF, 1, 0xE])
    kind = rng.choice([9, 0xA, 0xA, 0xB, 0xC, 0xD, 0xE, 0x1A])
    put(E + 2, struct.pack("<HH", status, kind))
