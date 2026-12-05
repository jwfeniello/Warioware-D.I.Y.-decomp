import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    p, obj, vt, fn = 0x30000000, 0x3F000000, 0x3F001000, 0x3F002000
    run.u.reg_write(UC_ARM_REG_R0, p)
    run.u.reg_write(UC_ARM_REG_R1, obj)
    put(fn, struct.pack("<I", 0xE12FFF1E))
    put(vt + 0x1C, struct.pack("<I", fn))
    put(obj, struct.pack("<I", vt))
    put(p + 0x2B49, bytes([rng.choice([0, 1, 1, rng.randrange(256)])]))
    put(p + 0x2B3E, bytes([rng.choice([0, 4, rng.randrange(256)])]))
    put(p + 0x2B3F, bytes([rng.choice([0, rng.randrange(256)])]))
    put(p + 0x2B58, struct.pack("<HHH", rng.randrange(0x200), rng.randrange(0x200),
                                rng.choice([0, rng.randrange(0x200)])))
    put(p + 0x2B40, struct.pack("<h", rng.choice([-5, -1, 0, 3, 4, 10, rng.randrange(-0x8000, 0x8000)])))
    put(p + 0x2B4C, struct.pack("<I", rng.choice([0, 1, 2, rng.randrange(1 << 32)])))
    put(0x021A2B5D, bytes([rng.choice([4, 4, 4, rng.randrange(256)])]))
    put(0x021A2B71, bytes([rng.choice([0, 1, 2, 3])]))


returns = {
    0x0200EEEC: lambda rng: rng.choice([-5, -4, -3, 0, 7, rng.randrange(1 << 32)]),
    0x021EA4B8: lambda rng: rng.choice([0, 1, 2, 3, rng.randrange(1 << 32)]),
    0x021E7C00: lambda rng: rng.randrange(0x400),
    0x0208F6D8: lambda rng: rng.randrange(-0x3000, 0x3000),
}
