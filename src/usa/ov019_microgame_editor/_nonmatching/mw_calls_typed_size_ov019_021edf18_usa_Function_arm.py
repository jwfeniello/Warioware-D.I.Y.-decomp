import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    base, obj = 0x30000000, 0x30100000
    run.u.reg_write(UC_ARM_REG_R0, base)
    run.u.reg_write(UC_ARM_REG_R1, obj)
    put(obj, bytes(rng.randrange(256) for _ in range(0xc0)))
    hot = [1, 3, 5, 12, 14, 21, 22, 28, 30, 37, 40, 59, 63, 64, 66]
    # Sweep every state once by case seed, then spend the rest on branchy ones.
    if 1 <= run.seed <= 0x46 and rng.random() < 0.85:
        state = run.seed - 1
    elif rng.random() < 0.9:
        state = rng.choice(hot)
    else:
        state = rng.randrange(0x47)
    put(base + 0x2b730, struct.pack("<I", state))
    put(base + 0x2b768, struct.pack("<ii", rng.randrange(-2, 4), rng.randrange(-2, 4)))
    put(base + 0x2b7e8, struct.pack("<ii", rng.randrange(-4, 8), rng.randrange(-4, 8)))
    put(base + 0x2b7f0, bytes([rng.choice([0, 0, 1, 0xff]), rng.choice([0, 0, 1]),
                               rng.randrange(256), rng.randrange(256)]))
    put(base + 0x2b7f4, struct.pack("<I", rng.randrange(1 << 32)))


returns = {
    0x021E389C: lambda rng: rng.randrange(8),
    0x02031458: lambda rng: rng.choice([0, 1, 1, 2]),
    0x02039DBC: lambda rng: rng.choice([0, 1]),
    0x0202DDE8: lambda rng: rng.randrange(-2, 6),
    0x0202DE40: lambda rng: rng.randrange(-2, 6),
    0x0202DE9C: lambda rng: rng.randrange(-2, 6),
}
