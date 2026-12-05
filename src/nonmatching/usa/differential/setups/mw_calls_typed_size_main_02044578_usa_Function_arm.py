import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    self = 0x30000000
    run.u.reg_write(UC_ARM_REG_R0, self)
    f = self + 0x1000
    flags = rng.randrange(0x40) & ~1
    if rng.random() < 0.1:
        flags |= 1
    if rng.random() < 0.6:
        flags &= ~0x10
    if rng.random() < 0.6:
        flags &= ~4
    if rng.random() < 0.5:
        flags &= ~8
    put(f + 0x400, [flags])
    # 0x3f1 (s8) and 0x3f2: mostly skip the early fade steps.
    if rng.random() < 0.75:
        put(f + 0x3f1, [0, 0])
    else:
        put(f + 0x3f1, [rng.randrange(256), rng.randrange(8)])
    put(f + 0x3f3, [rng.choice([rng.randrange(0x18), 0x18, 0x30])])
    put(f + 0x3f4, [rng.randrange(256)])
    put(f + 0x3f5, [rng.randrange(4)])
    put(self + 0x13f6, [rng.randrange(6) for _ in range(4)])
    put(f + 0x3f8, [rng.randrange(3)])
    put(f + 0x3f0, [rng.randrange(8)])
    put(f + 0x38c, [0 if rng.random() < 0.7 else 1])

    def neg_or_small():
        return -1 if rng.random() < 0.7 else rng.randrange(4)

    put(f + 0x3e0, struct.pack("<i", neg_or_small()))
    put(f + 0x3e8, struct.pack("<i", neg_or_small()))
    put(f + 0x3ec, struct.pack("<i", neg_or_small()))
    text = 0x30008000
    put(f + 0x394, struct.pack("<I", 0 if rng.random() < 0.05 else text))
    put(f + 0x3e4, struct.pack("<i", rng.randrange(4)))
    put(text, [0 if rng.random() < 0.2 else rng.randrange(1, 128) for _ in range(32)])
    put(self + 0x13fa, struct.pack("<hhh", rng.randrange(4), rng.randrange(4), rng.choice([rng.randrange(0x14), 0x14, 0x30])))


returns = {
    0x02044AAC: lambda rng: 0 if rng.random() < 0.8 else 1,
    0x02042EBC: lambda rng: rng.randrange(3),
    0x020059D8: lambda rng: rng.randrange(2),
}
