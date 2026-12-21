import struct
from unicorn.arm_const import UC_ARM_REG_R0


def b01(p=0.5):
    return lambda rng: 1 if rng.random() < p else 0


def setup(run, rng, put):
    d = 0x30000000
    self = 0x30100000
    run.u.reg_write(UC_ARM_REG_R0, self)
    put(0x021a2b90, struct.pack("<I", d))
    put(d, bytes([rng.choice([0, 0, 1])]))
    put(d + 4, struct.pack("<I", rng.choice([0, 1, 2, 3, 3, 3, 3, 3, 3, 4])))
    vt = 0x30002000
    put(vt, struct.pack("<4I", 0x022003F0, 0x021FC1D8, 0x022003F0, 0x021FC1D8))
    for off in (0xC, 0x14):
        fn = rng.choice([0, 0x021FC1D8, 0x022003F0, 4, 8])
        if fn in (4, 8):
            adj = rng.choice([0, 8]) | 1
            put(self + (adj >> 1), struct.pack("<I", vt))
        else:
            adj = rng.choice([0, 0, 2, 8])
        put(d + off, struct.pack("<II", fn, adj))


returns = {
    0x021FC1D8: b01(0.95),
    0x02202B90: b01(0.85),
    0x02202B54: b01(0.7),
    0x02026544: b01(0.5),
    0x022004AC: b01(0.7),
    0x020264D8: b01(0.3),
    0x0202655C: lambda rng: rng.choice([1, 1, 2, 2, 3, 0]),
    0x02026574: lambda rng: rng.choice([0, 1, 2, 2, 3]),
    0x021EA9F4: b01(0.5),
    0x021FC5F8: lambda rng: rng.choice([0, 1, 2, 2, 3]),
    0x02200328: b01(0.2),
    0x0202649C: b01(0.6),
    0x0202644C: b01(0.3),
    0x0202648C: b01(0.5),
}
