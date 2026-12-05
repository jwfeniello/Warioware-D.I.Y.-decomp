import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    o = run.u.reg_read(UC_ARM_REG_R0)
    table = struct.unpack("<7i", bytes(run.u.mem_read(0x021ED34C, 28)))
    st = rng.choice([0, 0, 1, 2, 3, 4, 5, 6, rng.randrange(7, 10)])
    put(o + 0x461A0, struct.pack("<I", st))
    if st < 7:
        base = table[st]
        f = rng.choice([base + rng.randrange(-4, 4), base + rng.randrange(-60, 60), rng.randrange(0, 0x50), rng.randrange(0x370, 0x3a0)])
    else:
        f = rng.randrange(-8, 0x400)
    run.u.reg_write(UC_ARM_REG_R1, ((f << 12) | rng.randrange(0x1000)) & 0xFFFFFFFF)
