import struct


def setup(run, rng, put):
    put(0x021A2B66, bytes([0 if rng.random() < 0.15 else rng.randrange(1, 256)]))
    put(0x021A2CB0, struct.pack("<i", rng.choice([0, 0, 1, 1, 1, rng.randrange(-2, 5)])))
    put(0x021A2CA8, struct.pack("<i", rng.choice([0, 0, rng.randrange(1, 6)])))
    put(0x021A2C9C, struct.pack("<i", rng.randrange(0, 6)))
    put(0x021CAD24 + 0xB0C, struct.pack("<i", rng.choice([0, 0, rng.randrange(1, 4)])))


returns = {0x0202DA58: lambda rng: 0 if rng.random() < 0.2 else rng.randrange(1, 4)}
