import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    self = 0x30000000
    run.u.reg_write(UC_ARM_REG_R0, self)
    put(0x020C975C + 0x78, [rng.choice([0, 1, 1, 1, rng.randrange(256)])])
    put(0x020C975C, struct.pack("<I", rng.choice([0x100, 0x200, 0x300, 0, rng.getrandbits(32)])))
    put(self + 0x1CD94, struct.pack("<I", rng.randrange(19) if rng.random() < 0.95 else rng.getrandbits(32)))
    vals = [rng.randrange(-40, 300) for _ in range(4)]
    if rng.random() < 0.2:
        vals[2] = vals[0]
    if rng.random() < 0.2:
        vals[3] = vals[1]
    put(self + 0x1DDA0, struct.pack("<4i", *vals))
