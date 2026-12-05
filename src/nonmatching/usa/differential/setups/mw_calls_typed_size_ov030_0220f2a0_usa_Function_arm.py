import struct
from unicorn.arm_const import UC_ARM_REG_R0

MSG = 0x02300000
ENT = 0x02301000
GBL = 0x02310000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, MSG)
    n = rng.randrange(1, 5)
    put(MSG + 2, struct.pack("<H", 0 if rng.random() < 0.9 else 1))
    put(MSG + 8, struct.pack("<H", 5 if rng.random() < 0.9 else 4))
    put(MSG + 0xe, struct.pack("<H", n))
    put(MSG + 0x10, struct.pack("<4I", *(ENT + k * 0x100 for k in range(4))))
    for k in range(4):
        e = ENT + k * 0x100
        put(e + 2, struct.pack("<H", rng.randrange(0x10000)))
        put(e + 0x40, struct.pack("<H", 1 if rng.random() < 0.85 else 2))
        put(e + 0x44, struct.pack("<I", 0x857 if rng.random() < 0.85 else 0x856))
        put(e + 0x48, struct.pack("<H", rng.randrange(6)))
    put(0x02252734, struct.pack("<I", GBL))
    cnt = rng.choice([0, 1, 2, 3, 15, 16])
    put(GBL + 0x1a88, struct.pack("<II", cnt, rng.randrange(16)))
    put(GBL + 0x1a68, struct.pack("<16H", *(rng.randrange(6, 12) if rng.random() < 0.8 else rng.randrange(6) for _ in range(16))))
    for s in range(16):
        put(GBL + s * 0x70 + 0x13b6, struct.pack("<H", rng.choice([0, 7, 7, 9])))
    put(GBL + 0x1344, struct.pack("<I", rng.choice([0, 0x0220f28c])))


returns = {0x020a6360: lambda rng: rng.choice([7, 7, 7, 8])}
