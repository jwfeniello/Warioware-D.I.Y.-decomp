import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    o = run.u.reg_read(UC_ARM_REG_R0)
    state = rng.choice([0, 0, 1, 1, 2, 2, rng.randrange(3, 6)])
    if state == 0:
        f = rng.randrange(0, 0x90)
    elif state == 1:
        f = rng.choice([rng.randrange(0x60, 0x190), rng.randrange(0x150, 0x180)])
    else:
        f = rng.choice([rng.randrange(0x150, 0x16a), rng.randrange(0x166, 0x1d0)])
    put(o + 0x461AC, struct.pack("<I", state))
    run.u.reg_write(UC_ARM_REG_R1, ((f << 12) | rng.randrange(0x1000)) & 0xFFFFFFFF)
