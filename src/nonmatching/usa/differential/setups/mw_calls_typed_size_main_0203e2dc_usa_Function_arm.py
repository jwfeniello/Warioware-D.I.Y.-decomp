import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

SELF, OBJ, VT = 0x30000000, 0x30020000, 0x30030000
OFFS = [0x93C4, 0x9254, 0x89B4, 0x8B24, 0x8C94, 0x8E04, 0x8F74]
FUNCS = [0x02100000 + 0x10 * i for i in range(len(OFFS))]


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    run.u.reg_write(UC_ARM_REG_R1, OBJ)
    put(SELF + 0x999F, [1 if rng.random() < 0.9 else 0])
    put(OBJ + 0x21, [rng.randrange(256) | (0x40 if rng.random() < 0.9 else 0)])
    cur = rng.randrange(256)
    put(OBJ + 0xBC, [cur])
    put(SELF + 0x9990, struct.pack("<i", cur if rng.random() < 0.9 else cur + 1))
    put(SELF + 0x99A8, struct.pack("<i", rng.choice([3, 3, 3, 7, 2, 0, -5])))
    active = rng.randrange(len(OFFS) + 1)
    for i, off in enumerate(OFFS):
        vt = VT + i * 0x40
        put(SELF + off, struct.pack("<I", vt))
        put(vt + 0x2C, struct.pack("<I", FUNCS[i]))
        result = 1 if i == active else 0
        put(VT + 0x1000 + i * 4, struct.pack("<I", result))
    prev = rng.choice([0, SELF + OFFS[min(active, 6)], rng.getrandbits(32)])
    put(SELF + 0x99B0, struct.pack("<I", prev))


def make(i):
    def f(rng):
        return rng.choice([0, 0, 0, 0, 1, 5])
    return f


returns = {f: make(i) for i, f in enumerate(FUNCS)}
