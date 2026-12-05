import struct


def setup(run, rng, put):
    put(0x021A2C34, struct.pack("<i", rng.choice([0, 1, 2, 3, rng.randrange(1 << 31)])))
    put(0x021CAD24 + 0xB10, struct.pack("<i", rng.choice([0, 1, 2, rng.randrange(1 << 31)])))
