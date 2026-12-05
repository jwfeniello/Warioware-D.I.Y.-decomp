FLAGS = 0x021A2D24 + 0x2BB1


def setup(run, rng, put):
    # Number of nonzero flags picks the branch: 0, 1..7, or more.
    r = rng.random()
    if r < 0.3:
        k = 0
    elif r < 0.75:
        k = rng.randrange(1, 9)
    else:
        k = rng.randrange(9, 129)
    on = set(rng.sample(range(128), k))
    put(FLAGS, bytes(rng.randrange(1, 256) if i in on else 0 for i in range(128)))
