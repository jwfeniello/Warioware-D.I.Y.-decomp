import struct
from unicorn.arm_const import UC_ARM_REG_R0

ENTRY = 0x30100000

def setup(run, rng, put):
    self = 0x30000000
    run.u.reg_write(UC_ARM_REG_R0, self)
    w = lambda a, v: put(a, struct.pack("<I", v & 0xFFFFFFFF))
    w(0x021A2C7C, rng.choice([0, 1, 2]))
    w(0x021A2CC0, rng.choice([0, 1, 1, 1, 2]))
    put(0x021A2D24 + 0x26, struct.pack("<H", rng.choice([0, 3, 9, 13, rng.randrange(0x10000)])))
    for k in range(4):
        put(ENTRY + k * 0x10, bytes([rng.randrange(4), rng.choice([0, 1, 0xFF])]) + struct.pack("<H", rng.randrange(3)))

returns = {0x021EB42C: lambda rng: rng.choice([0, ENTRY, ENTRY + 0x10, ENTRY + 0x20, ENTRY + 0x30])}
