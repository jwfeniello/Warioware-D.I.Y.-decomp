import struct

SAVE = 0x021A2D24
DATA = 0x021A5D24
TABLE = 0x021ED24C


def setup(run, rng, put):
    # Stub buffer fills would make the day range (filled by 021eaaec) huge.
    if rng.random() < 0.85:
        run.fill = 0
    last = rng.randrange(0, 1500)
    put(SAVE + 0x26, struct.pack("<H", last))

    def start():
        return max(0, last - rng.randrange(0, 120)) if rng.random() < 0.9 else rng.randrange(0, 1600)

    put(DATA + 0xAC, struct.pack("<H", start()))
    put(DATA + 0xA5, bytes([0 if rng.random() < 0.8 else 1]))
    put(SAVE + 0x2866, struct.pack("<4H", *(start() for _ in range(4))))
    put(TABLE + 0x24, struct.pack("<2I", rng.choice([0, 1]), rng.choice([0, 1, 2])))
    put(TABLE + 0x44, struct.pack("<2I", rng.randrange(0, 4), rng.randrange(0, 4)))
    put(SAVE + 0x2C54, bytes([0 if rng.random() < 0.8 else 1]))
    put(SAVE + 0x2C4F, bytes(rng.choice([0, 0, 1]) for _ in range(5)))
    put(SAVE + 0x2C48, bytes(rng.choice([0, 1]) for _ in range(7)))
    put(SAVE + 0x2A82, bytes(rng.choice([0, 1]) for _ in range(5)))
    put(0x021ED3BC, struct.pack("<6I", *(rng.randrange(0, 20000) for _ in range(6))))
    put(0x021ED3D4, struct.pack("<7I", *(rng.randrange(0, 1200000) for _ in range(7))))
    put(SAVE + 0x2CAC, struct.pack("<I", rng.randrange(0, 1100000)))


returns = {
    0x0202D3C4: lambda rng: rng.randrange(0, 1700),
    0x02034E88: lambda rng: 1 if rng.random() < 0.9 else 0,
    0x0202BDDC: lambda rng: 1 if rng.random() < 0.7 else 0,
    0x0202878C: lambda rng: 1 if rng.random() < 0.8 else 0,
    0x021F26E0: lambda rng: rng.randrange(0, 3000),
    0x0202A48C: lambda rng: rng.choice([0, 1, 1, 3]),
}
