import struct
from unicorn.arm_const import UC_ARM_REG_R0

T, SCRIPT = 0x30000000, 0x30010000


def sample(rng):
    return struct.pack("<4H", 100 + rng.randrange(3), 80 + rng.randrange(3),
                       rng.choice([0, 1, 1]), rng.choice([0, 0, 0, 1]))


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, T)
    cur = rng.choice([-1, rng.randrange(256), rng.randrange(-5, 0)])
    put(T, struct.pack("<ii", cur, rng.randrange(10)))
    put(T + 8, b"".join(sample(rng) for _ in range(256)))
    put(T + 0x808, sample(rng))
    put(T + 0x810, bytes([rng.randrange(2), rng.randrange(2), rng.choice([0, 0, 0, 0, 1]), 0]))
    step = rng.randrange(1, 4)
    put(T + 0x814, struct.pack("<iiIiii", rng.choice([0, 0, 1, 1, 2]), rng.randrange(100),
                               rng.choice([0, SCRIPT, SCRIPT]), rng.randrange(8),
                               rng.randrange(20), step))
    put(SCRIPT, b"".join(sample(rng) for _ in range(32)))
    put(0x021A2B3C + 4, bytes([rng.choice([0, 1]), rng.randrange(4)]))


returns = {
    0x209AD28: lambda r: r.randrange(256),
    0x2005000: lambda r: r.randrange(256),
    0x2005950: lambda r: T + 8 + 8 * r.randrange(256),
    0x20A7C48: lambda r: r.randrange(4),
}
