import struct


def setup(run, rng, put):
    put(0x021a2c38, struct.pack("<i", rng.choice([2, 2, 2, 2, 3, 6, 7, 8, 11, 0, 1, 4, 5, 9, 10, 12, rng.randrange(-5, 40)])))
    put(0x021a2c78, struct.pack("<i", rng.choice(list(range(0, 23)) + [rng.randrange(-5, 40)])))
