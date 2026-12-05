import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    obj = run.u.reg_read(UC_ARM_REG_R0)
    put(obj + 0xB4D8, struct.pack("<i", rng.choice([0, 1, 2, 3, 5, -1])))


returns = {0x020011EC: lambda rng: rng.choice([0, 1, 2, 3, 3, 3])}
