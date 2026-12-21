import struct
from unicorn.arm_const import UC_ARM_REG_R1

T = 0x021EF7C0


def setup(run, rng, put):
    obj = 0x30000000
    run.u.reg_write(UC_ARM_REG_R1, obj)
    w = lambda a, v: put(a, struct.pack("<I", v & 0xFFFFFFFF))
    if rng.random() < 0.85:
        w(0x021A2CC4, rng.choice([0, 1, rng.randrange(1 << 32)]))
    else:
        w(0x021A2CC4, 0xFFFFFFFF)
    x = rng.choice([0, rng.randrange(1 << 32)])
    y = rng.randrange(1 << 32)
    w(obj + 0x5C, x)
    w(obj + 0x60, y)
    for o in (0x5A8, 0x270):
        k = rng.randrange(4)
        w(T + o, x if k else rng.randrange(1 << 32))
        w(T + o + 4, (y + 0x70) if k == 1 else rng.randrange(1 << 32))
