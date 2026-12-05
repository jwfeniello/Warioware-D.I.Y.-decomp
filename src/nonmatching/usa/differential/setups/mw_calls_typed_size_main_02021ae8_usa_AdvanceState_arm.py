import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

S = 0x30000000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, S)
    run.u.reg_write(UC_ARM_REG_R1, rng.choice([0, 1, 2, 3, 4]))
    put(S + 0xF80, struct.pack("<I", rng.choice(list(range(11)) + [11, 0x80000000])))
    put(S + 0x31A9, bytes([rng.choice([0, 1]), rng.choice([0, 1])]))
