import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

OBJ = 0x30000000
EV = 0x30100000
PAD = 0x020c975c


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, OBJ)
    run.u.reg_write(UC_ARM_REG_R1, EV)
    put(OBJ + 0x2b854, bytes([0 if rng.random() < 0.9 else 1]))
    put(OBJ + 0x58, bytes([rng.randrange(256) & (0x7F if rng.random() < 0.9 else 0xFF)]))
    e20 = rng.randrange(256)
    if rng.random() < 0.9:
        e20 = (e20 & 0x7F) | 0x08
    e21 = rng.randrange(256)
    if rng.random() < 0.9:
        e21 &= ~0x40
    put(EV + 0x20, bytes([e20, e21]))
    put(OBJ + 0x2b828, struct.pack("<i", rng.choice([-1, 0, 0x77, 0x78, 0x79, 0x1df, 0x1e0, rng.randrange(-2, 0x200)])))
    put(OBJ + 0x2b82c, bytes([rng.choice([0, 1, 1])]))
    put(OBJ + 0x2b83e, bytes([rng.choice([0, 1])]))
    put(OBJ + 0x2b82e, struct.pack("<4h", *(rng.choice([rng.randrange(-0x210, 0x210), rng.randrange(-0x8000, 0x8000)]) for _ in range(4))))
    put(OBJ + 0x2b730, struct.pack("<I", rng.choice([9, 0x2d, 0x33, 0x16, rng.randrange(0x40)])))
    put(OBJ + 0x2b768, struct.pack("<I", rng.randrange(0, 4)))
    put(OBJ + 0x29e4, bytes([rng.choice([0, 1])]))
    put(OBJ + 0xcb0, bytes([rng.randrange(256)]))
    on = rng.random() < 0.8
    held = rng.choice([0, 0, 0x100, 0x200, rng.getrandbits(12), rng.getrandbits(32)])
    trig = rng.getrandbits(12)
    put(PAD, struct.pack("<I", held))
    put(PAD + 8, struct.pack("<I", trig))
    put(PAD + 0x78, bytes([1 if on else 0]))
