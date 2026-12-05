import struct

_mode = {"zero": False}


def _dffc8(rng):
    # Mostly zero in "zero" cases so the trailing guarded block runs.
    if _mode["zero"]:
        return 0 if rng.random() < 0.998 else rng.randrange(1, 1 << 32)
    return rng.choice([0, 0, 1, rng.randrange(1 << 32)])


def setup(run, rng, put):
    _mode["zero"] = rng.random() < 0.6
    put(0x021A4D24 + 0xC31, bytes([rng.choice([0, 1, 2, 3, 4, 5, 6, rng.randrange(256)])]))
    put(0x021A4D24 + 0xB2C, struct.pack("<I", rng.choice([0, 0x800, rng.randrange(1 << 32)])))


returns = {
    0x021DFFC8: _dffc8,
    0x021DFFE4: lambda rng: rng.choice([0, 1, rng.randrange(1 << 32)]),
    0x021E0018: lambda rng: rng.choice([0, 1]),
}
