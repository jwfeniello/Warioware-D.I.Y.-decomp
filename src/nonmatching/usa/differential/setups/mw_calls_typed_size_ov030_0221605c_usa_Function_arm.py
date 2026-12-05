import struct


def setup(run, rng, put):
    conn = 0x30000000
    err = rng.choice([-20, -12, -11, -5, 0, rng.randrange(-0x80000000, 0x80000000)])
    ptr = 0 if rng.random() < 0.05 else conn
    put(0x02252850, struct.pack("<iI", err, ptr))
    data = bytearray(rng.randrange(256) for _ in range(0x20))
    phase = rng.choice([0, 0, 0, 0, 0, 1, 2, 3, 4, 5, 6, rng.randrange(1 << 32)])
    struct.pack_into("<I", data, 0x10, phase)
    struct.pack_into("<H", data, 4, 1 if rng.random() < 0.15 else rng.randrange(65536))
    data[0xC] = 0 if rng.random() < 0.5 else rng.randrange(256)
    put(conn, data)


returns = {
    0x0220C578: lambda rng: rng.choice([5, 0, 3, -1, -10, -11, -30, -0x7FFFFFFF]) & 0xFFFFFFFF,
}
