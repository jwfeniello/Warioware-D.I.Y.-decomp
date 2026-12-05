import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    obj = 0x30000000
    run.u.reg_write(UC_ARM_REG_R0, obj)
    put(obj + 0x1c8, struct.pack("<I", rng.choice([0, 0, 1, 1, 2, 2, 3])))
    put(obj + 0x1c5, bytes([rng.choice([0, 1, rng.randrange(256)])]))
