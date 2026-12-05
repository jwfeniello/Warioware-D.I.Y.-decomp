import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    obj, msg, this = 0x30000000, 0x30008000, 0x30009000
    run.u.reg_write(UC_ARM_REG_R0, obj)
    run.u.reg_write(UC_ARM_REG_R1, msg)
    t = rng.randrange(26)
    arg = rng.choice([0, 1, 3, 8, 9, rng.randrange(256), rng.randrange(1 << 32)])
    put(msg, struct.pack("<HHi", t, 0, arg if arg < (1 << 31) else arg - (1 << 32)))
    put(obj + 0x58, struct.pack("<I", 0 if rng.random() < 0.1 else this))
    fn = rng.choice([0, 0x02001000, 0x02001000, 0x8])
    put(obj + 0xa4, struct.pack("<Ii", fn, rng.choice([0, 1, 4, 5])))
    put(this, struct.pack("<I", this + 0x100))
    put(this + 0x108, struct.pack("<I", 0x02002000))
    put(this + 0x2, struct.pack("<I", this + 0x100))
    put(obj + 0x13dc, struct.pack("<i", rng.choice([-1, 0, 5, rng.randrange(1 << 16)])))
    put(obj + 0x13f5, bytes([rng.randrange(4)]))
