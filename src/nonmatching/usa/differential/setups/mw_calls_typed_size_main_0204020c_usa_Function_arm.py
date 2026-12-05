import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    obj = 0x30000000
    run.u.reg_write(UC_ARM_REG_R0, obj)
    lo, hi = struct.unpack("<II", bytes(run.u.mem_read(0x20C1C1C, 8)))
    c = rng.random()
    if c < 0.4:
        v = (lo, hi)
    elif c < 0.6:
        v = (lo, rng.randrange(1 << 32))
    elif c < 0.7:
        v = (0, rng.randrange(1 << 32))
    else:
        v = (rng.randrange(1 << 32), rng.randrange(1 << 32))
    put(obj + 0x8938, struct.pack("<II", *v))
