import struct
from unicorn.arm_const import UC_ARM_REG_R0

OBJ = 0x30000000

returns = {
    0x21e389c: lambda rng: rng.choice([0, 1, 1, 3, 3, 2]),
    0x202dde8: lambda rng: rng.randrange(-2, 6) & 0xFFFFFFFF,
    0x202de40: lambda rng: rng.randrange(-2, 6) & 0xFFFFFFFF,
}


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, OBJ)
    state = rng.randrange(0, 0x46) if rng.random() < 0.95 else rng.getrandbits(32)
    put(OBJ + 0x2b730, struct.pack("<I", state))
    put(OBJ + 0x2b82c, bytes([0 if rng.random() < 0.6 else 1]))
    put(OBJ + 0x2b7f0, bytes([rng.choice([0, 0, 1]), rng.choice([0, 0, 1])]))
    put(OBJ + 0x2b7e8, struct.pack("<ii", rng.randrange(-1, 6), rng.randrange(-1, 6)))
    put(OBJ + 0x2b768, struct.pack("<ii", rng.randrange(0, 4), rng.choice([0, 0, rng.randrange(1, 4)])))
