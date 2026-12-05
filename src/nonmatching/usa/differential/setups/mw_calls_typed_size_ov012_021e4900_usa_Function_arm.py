def setup(run, rng, put):
    pass


def small(rng):
    return rng.randrange(0, 8)


returns = {
    0x0203135C: lambda rng: rng.randrange(-2, 20),
    0x02031458: lambda rng: 0 if rng.random() < 0.3 else 1,
    0x02031200: small,
    0x02031408: lambda rng: rng.randrange(-1, 4),
}
