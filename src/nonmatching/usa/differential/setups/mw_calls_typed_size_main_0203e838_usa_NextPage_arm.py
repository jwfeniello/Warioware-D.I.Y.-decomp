import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

SELF, OBJ, CAST, LINK = 0x30000000, 0x30020000, 0x30040000, 0x30050000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    run.u.reg_write(UC_ARM_REG_R1, rng.choice([OBJ, OBJ, OBJ, 0]))
    put(SELF + 0x998C, struct.pack("<i", rng.choice([0, 1, 2, 3, rng.randrange(8), -1])))
    put(SELF + 0x9998, struct.pack("<i", rng.randrange(1, 6)))
    put(0x020C975C + 0x78, [rng.choice([0, 1, 1, 1])])
    put(0x020C975C, struct.pack("<I", rng.choice([0, 0, 0x100, 0x1, 0x10, 0x20, 0x800, rng.getrandbits(32)])))
    put(CAST + 4, struct.pack("<I", LINK))
    put(0x4, struct.pack("<I", LINK))
    put(LINK + 0x14, struct.pack("<h", rng.choice([-1, rng.randrange(-100, 400)])))
    put(SELF + 0x99C8, struct.pack("<I", rng.choice([0, 0x02100000 + 4 * rng.randrange(64)])))
    put(SELF + 0x99CC, struct.pack("<i", rng.randrange(-8, 8)))
    put(SELF + 0x58, struct.pack("<I", rng.choice([0, 0x30060000])))


returns = {
    0x020B6384: lambda rng: CAST,
    0x0200EED4: lambda rng: rng.randrange(-0x400, 0x100),
}
