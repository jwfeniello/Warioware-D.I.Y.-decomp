import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

BASE = 0x30000000
DIVMOD = 0x020B3F68

RANGES = {
    0: (0x40, 0x90),
    1: (0x100, 0x1a0),
    2: (0x150, 0x300),
}


def setup(run, rng, put):
    # States above 2 leave the callee arguments uninitialised in retail.
    state = rng.randrange(3)
    lo, hi = RANGES[state]
    t = rng.randrange(lo, hi)
    run.u.reg_write(UC_ARM_REG_R0, BASE)
    run.u.reg_write(UC_ARM_REG_R1, (t << 12) | rng.randrange(0x1000))
    put(BASE + 0x44448, struct.pack("<II", state, rng.choice([0, 1, 1, 2, 2])))
    put(BASE + 0x411f4, struct.pack("<i", rng.randrange(-1, 6)))

    # The division helper returns the remainder in r1; keep it in 0..29 like
    # a real "% 30" so the table scan always finds its row.
    def divmod_result(frng):
        run.u.reg_write(UC_ARM_REG_R1, frng.randrange(30))
        return frng.getrandbits(16)

    run.forced = dict(run.forced)
    run.forced[DIVMOD] = divmod_result


returns = {
    0x020059D8: lambda rng: 0 if rng.random() < 0.5 else 1,
}
