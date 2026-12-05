import struct
from unicorn.arm_const import UC_ARM_REG_R0

T = 0x30000000
VT = 0x30100000
FN = 0x30200000
PAD = 0x30300000

TIMES = [0x14000, 0x1e000, 0x46000, 0x5a000, 0x78000, 0xd2000, 0xf0000, 0x1e0000]


def w(put, a, v):
    put(a, struct.pack("<I", v & 0xFFFFFFFF))


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, T)
    # vtable: [-3] = virtual base offset, [3] = method
    put(VT - 0x10, struct.pack("<IIII", 0, 0x200, 0, 0))
    put(VT, struct.pack("<4I", FN, FN, FN, FN))
    put(FN, bytes(64))
    w(put, T, VT)
    w(put, T + 0x200 + 0x1c, rng.getrandbits(32))
    for o in (0x38, 0x255c, 0x1418c, 0x146b4):
        w(put, T + o, VT)
    put(T + 0x14948, bytes([1 if rng.random() < 0.1 else 0]))
    w(put, T + 0x1494c, rng.randrange(11))
    t = rng.choice(TIMES) + rng.choice([-0x1000, 0, 0x1000, rng.randrange(-0x40000, 0x40000)])
    w(put, T + 0x14958, t)
    w(put, T + 0x14960, rng.randrange(5))
    w(put, T + 0x14964, rng.choice([rng.randrange(0x40), 0x3e, 0x3f, 0x40, 0, 1, 2]))
    n = rng.randrange(5)
    w(put, T + 0x14b64, n)
    for i in range(5):
        w(put, T + 0x149bc + i * 0x54, 0 if rng.random() < 0.6 else rng.getrandbits(32))
    put(T + 0x14b8c, bytes([rng.choice([0, 0, 1, rng.randrange(256)])]))
    w(put, T + 0x14bf8, -1 if rng.random() < 0.4 else rng.randrange(0x200))
    w(put, T + 0x14bfc, rng.randrange(0x200))
    w(put, T + 0x150a8, rng.randrange(0x7000))
    # touch sample returned by 0x020059b4
    put(PAD, struct.pack("<HHH", rng.randrange(0x200), rng.randrange(0x200),
                         0 if rng.random() < 0.3 else rng.randrange(1, 0x10000)))


returns = {0x020059B4: lambda rng: PAD}
