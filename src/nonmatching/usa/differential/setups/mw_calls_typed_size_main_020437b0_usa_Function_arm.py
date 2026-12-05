import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    obj, text = 0x30000000, 0x31000000
    run.u.reg_write(UC_ARM_REG_R0, obj)
    cc = rng.randrange(256) & ~1
    if rng.random() < 0.6:
        cc &= ~8
    if rng.random() < 0.05:
        cc |= 1
    if rng.random() < 0.5:
        cc &= ~4
    put(obj + 0xcc, bytes([cc, rng.choice([0, 1])]))
    put(obj + 0xc5, bytes([rng.choice([0, 2, 5, 20, 26, 28, 30, rng.randrange(256)])]))
    put(obj + 0xbc, struct.pack("<i", rng.choice([-1, -1, -1, 0, 1, 5])))
    put(obj + 0x68, struct.pack("<I", 0 if rng.random() < 0.05 else text))
    put(obj + 0xb8, struct.pack("<i", rng.randrange(16)))
    put(obj + 0xca, struct.pack("<h", rng.choice([0, 5, 19, 20, 100])))
    t = [rng.choice([0, 10, 65, rng.randrange(256)]) for _ in range(64)]
    put(text, bytes(t))


returns = {
    0x20059D8: lambda rng: rng.choice([0, 0, 0, 1]),
    0x2042EBC: lambda rng: rng.randrange(4),
}
