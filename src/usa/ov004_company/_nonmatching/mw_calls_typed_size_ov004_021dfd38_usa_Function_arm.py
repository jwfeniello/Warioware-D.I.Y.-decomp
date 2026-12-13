def setup(run, rng, put):
    put(0x021a2b72, bytes([rng.choice([0, 0, 1, 2, 3, rng.randrange(256)])]))
