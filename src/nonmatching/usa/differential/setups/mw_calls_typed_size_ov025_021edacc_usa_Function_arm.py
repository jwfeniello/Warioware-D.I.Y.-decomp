import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

P = 0x30000000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, P)
    state = rng.choice([0, 0, 1, 1, 1, 2, rng.randrange(-2, 6)])
    put(P + 0x44fe8, struct.pack("<i", state))
    put(P + 0x44fec, bytes([rng.choice([0, 0, 0, 1, rng.randrange(256)]), rng.randrange(256)]))
    put(P + 0x411f4, struct.pack("<i", rng.randrange(-0x100, 0x100)))
    if state == 0:
        sec = rng.choice([rng.randrange(0x60, 0x80), rng.randrange(0x6c, 0x72)])
    elif state == 1:
        sec = rng.choice([rng.randrange(0x150, 0x175), rng.randrange(0x15a, 0x160),
                          rng.randrange(0x60, 0x150)])
    else:
        sec = rng.randrange(0, 0x200)
    run.u.reg_write(UC_ARM_REG_R1, ((sec << 12) | rng.randrange(0x1000)) & 0xFFFFFFFF)


returns = {
    0x020059D8: lambda rng: rng.choice([0, 1, 1]),
    0x01FF80B4: lambda rng: rng.randrange(4),
    0x02007EB0: lambda rng: rng.randrange(16),
}
