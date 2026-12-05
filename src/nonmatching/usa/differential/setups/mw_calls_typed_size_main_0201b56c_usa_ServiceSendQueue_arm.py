import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

SELF = 0x02300000
QUEUE = 0x02310000
MSG = 0x02311000
ENTRIES = 0x02312000

returns = {0x02019C30: lambda rng: rng.choice([0, 0, 0, 1])}


def setup(run, rng, put):
    data = bytearray(rng.getrandbits(8) for _ in range(0x1600))
    data[4] = rng.choice([1, 2])
    n = rng.randrange(0, 5)
    struct.pack_into("<I", data, 0x1a8, n)
    for i in range(n):
        struct.pack_into("<I", data, 0x28 + i * 12, rng.choice([0x55, 0x66]))
        data[0x28 + i * 12 + 4] = rng.choice([1, 2])
    count = rng.choice([0, 1, 2, 3, 4])
    struct.pack_into("<I", data, 0x8ac, count)
    for i in range(count):
        struct.pack_into("<I", data, 0x7ac + 4 * i, rng.choice([ENTRIES + 0x40 * i] * 5 + [0]))
    for a in range(16):
        data[a * 12 + 0x1520] = rng.choice([0, 1, 1])
    put(SELF, data)
    entries = bytearray(rng.getrandbits(8) for _ in range(0x100))
    for i in range(4):
        e = 0x40 * i
        entries[e] = rng.choice([1, 8, 9, 10, 3])
        struct.pack_into("<H", entries, e + 0x12, rng.choice([0, 0, 5]))
        entries[e + 0x10] = rng.choice([1, 2, 5, 20])
    put(ENTRIES, entries)
    q = bytearray(rng.getrandbits(8) for _ in range(0x60))
    struct.pack_into("<I", q, 0x48, rng.choice([0, MSG, MSG]))
    struct.pack_into("<I", q, 0x28, rng.choice([0xe, 1]))
    put(QUEUE, q)
    msg = bytearray(rng.getrandbits(8) for _ in range(0x20))
    msg[0] = rng.choice([3, 6, 1])
    msg[4] = rng.choice([1, 2])
    struct.pack_into("<I", msg, 4, rng.choice([0x55, 0x66, 0x101]))
    msg[0x10] = rng.choice([1, 2])
    put(MSG, msg)
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    run.u.reg_write(UC_ARM_REG_R1, QUEUE)
