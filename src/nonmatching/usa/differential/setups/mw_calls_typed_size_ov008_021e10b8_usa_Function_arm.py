import struct
from unicorn.arm_const import UC_ARM_REG_R0

S = 0x30000000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, S)
    put(S + 0x2595C, bytes([rng.randrange(256)]))
    put(0x021A2C34, struct.pack("<i", rng.choice([0, 1, 2, 3, rng.randrange(0, 8)])))
    put(0x021A2BEC, struct.pack("<i", rng.randrange(0, 4)))
    put(0x021CB850, struct.pack("<I", 0x30100000))
returns = {0x0202DA58: lambda rng: int(rng.random() < 0.5)}
