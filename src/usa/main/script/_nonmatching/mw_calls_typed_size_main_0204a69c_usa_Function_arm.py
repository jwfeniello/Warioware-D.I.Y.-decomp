import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    obj = 0x30000000
    run.u.reg_write(UC_ARM_REG_R0, obj)
    put(obj + 8, struct.pack("<I", 0 if rng.random() < 0.1 else 0x30001000))
    put(obj + 0xd5, bytes([0 if rng.random() < 0.9 else 1]))
    v = rng.choice([4, 7, 10, 11, 12, 15, 16, 17, 18, 19, 0x41, 0x42, 0x43, 0x43, 0x43, 5, 0x44, 0, rng.randrange(256)])
    put(0x21cc990 + 0xd0, struct.pack("<i", v))
    put(0x21a4d24 + 0xa82, bytes([rng.choice([0, 0, 1])]))
    put(0x21a4d24 + 0xc31, bytes([rng.choice([0, 0, 1])]))
    for o in (0xb1d, 0xb1e, 0xb1f):
        put(0x21a4d24 + o, bytes([rng.choice([0, 1])]))
    put(0x20b8398 + 0x18, struct.pack("<I", 0x30002000))


returns = {
    0x20b6384: lambda rng: 0 if rng.random() < 0.15 else 0x30003000,
    0x202a48c: lambda rng: rng.choice([0, 0, 1]),
    0x202a4b4: lambda rng: rng.choice([0, 1]),
}
