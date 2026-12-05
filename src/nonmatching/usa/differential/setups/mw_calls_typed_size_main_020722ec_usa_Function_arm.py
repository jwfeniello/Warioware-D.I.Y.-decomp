import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2


def setup(run, rng, put):
    obj, buf = 0x30000000, 0x30001000
    run.u.reg_write(UC_ARM_REG_R0, obj if rng.random() < 0.9 else 0)
    run.u.reg_write(UC_ARM_REG_R1, buf)

    key = [rng.randrange(256) for _ in range(4)]
    put(obj + 0x84, bytes(key))
    put(obj + 0x110, bytes([rng.choice([0x80, 0x81, 0x00, 0x7F, rng.randrange(256)])]))
    put(obj + 0xb8, struct.pack("<i", rng.choice([-1, 0, 0, 3, rng.randrange(-4, 8)])))
    put(obj + 0xa8, struct.pack("<I", rng.choice([0, 1])))
    put(obj + 0xd4, struct.pack("<I", rng.choice([0, 0x02005950])))
    put(obj + 0x9c, struct.pack("<I", 0x02005950))

    kind = rng.choice([0, 1, 2, 4, 6, 9, 0, 1, 2, 4, 6, 9, 3, 5, 7, 8, rng.randrange(-128, 128)])
    length = rng.choice([rng.randrange(0, 7), rng.randrange(7, 12), rng.randrange(7, 24),
                         rng.randrange(20, 80)])
    b = [rng.randrange(256) for _ in range(max(length, 8) + 8)]
    lead = rng.random()
    if lead < 0.85:
        b[0], b[1] = 0xFE, 0xFD
        if rng.random() < 0.05:
            b[1] = rng.randrange(256)
    elif lead < 0.93:
        b[0] = ord(";")
    else:
        b[0] = rng.randrange(256)
    b[2] = kind & 0xFF
    if rng.random() < 0.8:
        b[3:7] = key
        if rng.random() < 0.2:
            b[3 + rng.randrange(4)] ^= 1 << rng.randrange(8)
    run.u.reg_write(UC_ARM_REG_R2, length)
    put(buf, b)
