import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3

S, PKT, VT, G, ITEMS = 0x30000000, 0x30010000, 0x30020000, 0x30030000, 0x30040000
RECV = 0x02000100
LEN = 0x40

returns = {
    0x0201D3EC: lambda rng: LEN,
    0x0201D454: lambda rng: LEN,
    0x0201D380: lambda rng: rng.choice([0xD, 0xE, 0xD, 0xE, 0, 3, 5, 0xC, 0xC, 0x20]),
    0x02018BE8: lambda rng: rng.choice([0, 0, 1]),
}


def chan(rng, p, x28=0, x2c=0):
    put_vals = [0] * 14
    put_vals[0] = VT
    put_vals[3] = rng.choice([0, 1, 1])
    x1c = 0x100
    put_vals[5] = rng.choice([0x50, 0x100, 0x200])
    put_vals[6] = rng.randrange(8)
    put_vals[10] = x28
    put_vals[11] = x2c
    data = struct.pack("<14I", *put_vals)
    data = bytearray(data)
    data[0x20] = rng.choice([0, 1, 1])
    data[0x21] = 0
    data[0x34] = rng.choice([0, 1, 1])
    return bytes(data)


def setup(run, rng, put):
    u = run.u
    idx = rng.choice([0, 0, 1, 2, 3])
    u.reg_write(UC_ARM_REG_R0, S)
    u.reg_write(UC_ARM_REG_R1, idx)
    u.reg_write(UC_ARM_REG_R2, PKT)
    u.reg_write(UC_ARM_REG_R3, LEN if rng.random() < 0.9 else LEN + 1)
    put(0x021A2B34, struct.pack("<I", G))
    put(G + 0x24, bytes([rng.randrange(3), 0, 0, 0]) + struct.pack("<I", rng.randrange(8)))
    put(VT, struct.pack("<5I", 0, 0, 0, 0, RECV))
    put(S + 4, bytes([rng.randrange(16)]))
    put(PKT, bytes([rng.randrange(256) for _ in range(4)]))
    if rng.random() < 0.5:
        put(PKT + 2, struct.pack("<H", 0xFFFF))
    put(S + 0x1515, bytes([rng.choice([0, 1, 1])]))
    for base in (0x994, 0xF54):
        put(S + base + idx * 0x5C, chan(rng, 0))
    slots = []
    for i in range(16):
        if rng.random() < 0.5:
            p = ITEMS + i * 0x100
            put(p, chan(rng, p, rng.choice([0, 3, 5, 0xC]), rng.choice([idx, idx, rng.randrange(4)])))
            slots.append(p)
        else:
            slots.append(0)
    put(S + 0x16D4, struct.pack("<16I", *slots))
