import struct
from unicorn.arm_const import UC_ARM_REG_R0

SELF = 0x30000000
VT = 0x30100000
OBJVT = 0x30100100


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    put(SELF, struct.pack("<I", VT + 0x10))
    put(VT, struct.pack("<I", rng.choice([0x40, 0x100, 0x200])))
    put(SELF + 0x38, struct.pack("<I", OBJVT))
    put(OBJVT, struct.pack("<4I", 0, 0, 0, 0x0200A90C))
    weighted = [0, 1, 1, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 8, 8, 9, 9, 9, 10, 10, 10,
                11, 11, 11, 12, 12, 12, 12, 13, 14, 14, 14, 15, 15, 15, 15]
    state = rng.choice(weighted) if rng.random() < 0.98 else 20
    put(SELF + 0x97FC, struct.pack("<I", state))
    lim = 0x200
    if state < 16:
        lim = struct.unpack("<i", bytes(run.u.mem_read(0x021E1E68 + 4 * state, 4)))[0]
    r = rng.random()
    if r < 0.25:
        t = lim + rng.randrange(-45, 6)
    elif state == 15 and r < 0.7:
        t = rng.randrange(0xB30, 0xB70)
    else:
        t = rng.randrange(0, max(lim + 10, 0x30))
    put(SELF + 0x9808, struct.pack("<i", (t << 12) | rng.randrange(0x1000)))
    # Star counters: some at zero so the movement branch runs.
    for i in range(32):
        if rng.random() < 0.5:
            put(SELF + 0x9358 + i * 0x18, struct.pack("<I", 0))
    # Once-only flags.
    for off in (0x982C, 0x982D, 0x9834, 0x9835, 0x9836, 0x9837, 0x9838, 0x9839, 0x983A, 0x983B):
        put(SELF + off, bytes([rng.choice([0, 0, 1])]))
    put(SELF + 0x9830, struct.pack("<i", rng.randrange(0, 0x90)))
    put(SELF + 0x9820, struct.pack("<i", rng.randrange(0xA0000, 0xD0000)))
    put(SELF + 0x9824, struct.pack("<i", rng.randrange(-0x20000, 0x20000)))
    put(SELF + 0x981C, struct.pack("<i", rng.randrange(-0x48000, 0x100000)))
