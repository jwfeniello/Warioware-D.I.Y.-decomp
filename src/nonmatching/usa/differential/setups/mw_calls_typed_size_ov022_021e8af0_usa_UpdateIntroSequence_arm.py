import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

BASE = 0x30000000

RANGES = {
    0: (0x30, 0x90),
    1: (0xa8, 0xff),
    2: (0x120, 0x170),
    3: (0x150, 0x1b0),
    4: (0x1e0, 0x2a0),
    5: (0x280, 0x3a0),
}


def setup(run, rng, put):
    state = rng.randrange(6) if rng.random() < 0.95 else rng.randrange(6, 10)
    lo, hi = RANGES.get(state, (0, 0x400))
    t = rng.randrange(lo, hi)
    run.u.reg_write(UC_ARM_REG_R0, BASE)
    run.u.reg_write(UC_ARM_REG_R1, (t << 12) | rng.randrange(0x1000))
    put(BASE + 0x442d0, struct.pack("<II", state, rng.getrandbits(32)))
