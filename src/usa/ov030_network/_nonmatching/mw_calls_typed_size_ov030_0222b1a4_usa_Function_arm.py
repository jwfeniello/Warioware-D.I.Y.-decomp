import struct


def setup(run, rng, put):
    obj = 0x30000000
    put(0x022556BC, struct.pack("<I", obj))
    data = bytearray(rng.randrange(256) for _ in range(0x130))
    # Index of the 02243d7c call that reports a hit (0 = initial check fails).
    k = rng.choice([0] + list(range(1, 52)) + [48, 49, 49, 49, 50, 51, 99])
    if k == 0:
        expect = rng.randrange(256)
    elif k <= 47:
        expect = k - 1
    else:
        expect = k - 48 + 0x31
    if rng.random() < 0.8:
        data[0x11E] = expect & 0xFF
    data[0x122] = rng.choice([0x27, 0x27, 0x28, 0x30, rng.randrange(256)])
    data[0x123] = 0 if rng.random() < 0.5 else rng.randrange(256)
    put(obj, data)
    run.force_rng.k = k
    run.force_rng.n = 0


def hit(rng):
    n = rng.n
    rng.n = n + 1
    if n == 0:
        return 0 if rng.k == 0 else 1 + rng.randrange(0xFF)
    return 1 + rng.randrange(0xFF) if n == rng.k else 0


returns = {0x02243D7C: hit}
