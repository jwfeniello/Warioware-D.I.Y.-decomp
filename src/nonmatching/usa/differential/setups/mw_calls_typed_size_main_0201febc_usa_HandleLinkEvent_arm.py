import struct
from unicorn.arm_const import UC_ARM_REG_R1


def setup(run, rng, put):
    e = 0x30000000
    run.u.reg_write(UC_ARM_REG_R1, e)
    kind = rng.choice([0x15, 0x15, 0x15, 7, 8, 9, 0x19, 0x1A, 0x14, 0x16, 0x1B, 3, 0x8015])
    put(e + 2, struct.pack("<HH", 0 if rng.random() < 0.85 else 1, kind))
