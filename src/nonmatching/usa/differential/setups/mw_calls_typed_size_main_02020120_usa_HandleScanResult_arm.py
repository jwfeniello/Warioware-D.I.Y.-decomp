import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

S, E, BUF = 0x30000000, 0x30010000, 0x30020000

returns = {
    0x0201F390: lambda rng: 0 if rng.random() < 0.15 else 1,
    0x020A8D1C: lambda rng: 0 if rng.random() < 0.3 else rng.choice([1, -1 & 0xFFFFFFFF]),
}


def setup(run, rng, put):
    u = run.u
    u.reg_write(UC_ARM_REG_R0, S)
    u.reg_write(UC_ARM_REG_R1, E)
    put(E + 2, struct.pack("<H", 0 if rng.random() < 0.9 else 1))
    put(E + 8, struct.pack("<H", rng.choice([5, 5, 5, 5, 4, 3])))
    put(E + 0x36, struct.pack("<H", rng.randrange(0x100)))
    put(E + 0x43, bytes([rng.choice([1, 1, 5, 0, 2])]))
    key = rng.randrange(1 << 32)
    put(E + 0x48, struct.pack("<I", key))
    put(S + 0x1754, struct.pack("<I", key if rng.random() < 0.7 else key ^ 1))
    put(S + 0x1C30, struct.pack("<I", BUF))
    put(S + 0x25, bytes([rng.randrange(0, 6)]))
    for i in range(6):
        put(S + 0x1FA4 + i * 0xC4 + 0xC0, struct.pack("<H", rng.choice([0, 1, 1, 2])))
