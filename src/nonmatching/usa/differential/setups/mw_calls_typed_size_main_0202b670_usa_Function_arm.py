import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3

SP0 = 0x0F800000 - 0x400
SELF = 0x30000000
BUF = 0x32000000
DATA = 0x33000000


def setup(run, rng, put):
    if rng.random() < 0.05:
        return
    a = rng.choice((0, 0, 1, 2, 3))
    b = rng.randrange(16)
    kind = rng.randrange(12)
    hi = rng.choice((0xB000, 0xC000, 0xE000, 0x0000, 0x1000, rng.randrange(16) << 12))
    lo = rng.choice((0, rng.randrange(1, 256)))
    flags = hi | lo
    small = rng.choice((0, rng.randrange(1, 1 << 32)))
    size = rng.randrange(0x100, 0x1000)
    direct = rng.choice((0, 1))
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    run.u.reg_write(UC_ARM_REG_R1, BUF)
    run.u.reg_write(UC_ARM_REG_R2, a)
    run.u.reg_write(UC_ARM_REG_R3, kind)
    run.u.mem_write(SP0, struct.pack("<IIIIII", b, flags, small, size, direct, DATA))
    # record table and the busy word at +0x28b18
    put(SELF + 0x23000, bytes(rng.randrange(256) for _ in range(0x1100)))
    busy = 0 if rng.random() < 0.85 else rng.randrange(1, 4)
    put(SELF + 0x28b00, struct.pack("<8I", *[rng.randrange(1 << 32) for _ in range(6)], busy, 0))
    put(BUF, bytes(rng.randrange(256) for _ in range(0x200)))
    put(DATA, bytes(rng.choice((0, rng.randrange(256))) for _ in range(0x1000)))
