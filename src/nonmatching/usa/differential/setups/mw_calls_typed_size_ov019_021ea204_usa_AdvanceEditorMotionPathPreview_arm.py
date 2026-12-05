import struct
from unicorn.arm_const import UC_ARM_REG_R0

OBJ = 0x30000000

returns = {
    0x21e389c: lambda rng: rng.choice([0, 1, 2, 2]),
}


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, OBJ)
    state = rng.choice([0x27, 0x28, 0x34, 0x37, rng.randrange(0, 0x40)])
    put(OBJ + 0x2b730, struct.pack("<I", state))
    put(OBJ + 0x2b81c, struct.pack("<iI", rng.randrange(0, 0x10000), rng.randrange(0, 8)))
    put(OBJ + 0x2b840, struct.pack("<ii", rng.randrange(-0x80000, 0x80000), rng.randrange(-0x80000, 0x80000)))
    put(OBJ + 0x2b7ec, struct.pack("<i", rng.randrange(0, 8)))
    put(OBJ + 0xf5cc, struct.pack("<h", rng.randrange(-0x40, 0x80)))
    put(OBJ + 0xf5f0, struct.pack("<h", rng.randrange(-0x40, 0x140)))
