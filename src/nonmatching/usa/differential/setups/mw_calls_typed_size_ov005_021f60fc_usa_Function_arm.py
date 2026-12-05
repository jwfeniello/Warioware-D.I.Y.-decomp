import struct


def setup(run, rng, put):
    g = 0x30000000
    put(0x021A2B90, struct.pack("<I", g))
    put(g + 0xF88, struct.pack("<i", rng.choice([-1, 0, 1, 2, 5, rng.randrange(-0x8000, 0x8000)])))
    put(g + 0xF64, struct.pack("<I", rng.choice([0, 1, 2, 0, 1, 2, 3, rng.randrange(1 << 32)])))
    put(g + 0xF94, struct.pack("<I", rng.randrange(8)))


returns = {
    0x021DE788: lambda rng: rng.choice([-1, 0, 1, rng.randrange(1 << 32)]),
    0x021F0D7C: lambda rng: rng.choice([0, 5, 999, 1000, rng.randrange(1 << 32)]),
}
