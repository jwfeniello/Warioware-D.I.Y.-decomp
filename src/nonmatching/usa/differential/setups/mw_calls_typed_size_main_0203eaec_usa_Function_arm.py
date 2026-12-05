import struct
from unicorn.arm_const import UC_ARM_REG_R0

SELF, VT = 0x30000000, 0x30030000
OFFS = [0x93C4, 0x9254, 0x89B4, 0x8B24, 0x8C94, 0x8E04, 0x8F74]
FUNCS = [0x02100000 + 0x10 * i for i in range(len(OFFS))]


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    put(SELF + 0x21, [rng.randrange(256)])
    put(0x020C975C + 0x78, [rng.choice([0, 1, 1, 1])])
    put(0x020C975C + 8, struct.pack("<I", rng.choice([0, 0x1, 0x10, 0x20, 0x800, 0x821, rng.getrandbits(32)])))
    put(SELF + 0x99AC, struct.pack("<i", rng.choice([0, 0x1D, 0x1D, 0x1D, 0x1D, 5, -1])))
    for i, off in enumerate(OFFS):
        vt = VT + i * 0x40
        put(SELF + off, struct.pack("<I", vt))
        put(vt + 0x2C, struct.pack("<I", FUNCS[i]))


returns = {f: (lambda rng: rng.choice([0, 0, 0, 0, 1, 5])) for f in FUNCS}
