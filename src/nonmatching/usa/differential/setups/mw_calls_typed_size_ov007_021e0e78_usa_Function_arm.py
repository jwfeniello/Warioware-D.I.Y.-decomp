import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

S, W, P = 0x30000000, 0x30100000, 0x30200000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, S)
    run.u.reg_write(UC_ARM_REG_R1, W)
    a = rng.randrange(1 << 32)
    b = a if rng.random() < 0.85 else rng.randrange(1 << 32)
    put(S + 0x1192C, struct.pack("<II", a, b))
    put(S + 0x11C38, struct.pack("<I", 0 if rng.random() < 0.9 else rng.randrange(1, 1 << 32)))
    put(S + 0x11C3C, bytes([0 if rng.random() < 0.9 else rng.randrange(1, 256)]))
    put(S + 0x11940, struct.pack("<I", rng.randrange(0, 20)))
    put(W + 0xBC, bytes([rng.randrange(0x26, 0x30)]))
    x = rng.choice([rng.randrange(8, 0xF1), rng.randrange(8, 0xF1), 7, 8, 0xF0, 0xF1])
    y = rng.choice([rng.randrange(0x50, 0xA1), rng.randrange(0x50, 0xA1), 0x4F, 0x50, 0xA0, 0xA1])
    put(P, struct.pack("<HH", x, y))


returns = {0x020059B4: lambda rng: P}
