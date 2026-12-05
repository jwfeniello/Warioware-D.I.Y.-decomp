import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

G, BUF = 0x021CD208, 0x021CD254


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, 0xFFFFFFFF if rng.random() < 0.05 else rng.randrange(1, 64))
    run.u.reg_write(UC_ARM_REG_R1, 0x30000000)
    flags = [0 if rng.random() < 0.3 else rng.randrange(1, 3) for _ in range(7)]
    if rng.random() < 0.1:
        flags = [1] * 7
    put(G, struct.pack("<7I", *flags))
    b = [rng.randrange(256) for _ in range(32)]
    b[7] = rng.choice([2, 2, 0xB, 0xB, 0xB, rng.randrange(256)])
    b[12] = rng.randrange(5)
    idx = rng.randrange(5) if rng.random() < 0.9 else rng.getrandbits(32) & 0xF
    b[8:12] = list(struct.pack(">I", idx))
    put(BUF, b)


returns = {
    0x2050380: lambda r: 0 if r.random() < 0.25 else 1,
    0x20500FC: lambda r: r.choice([-1, r.randrange(0x15), *[r.randrange(0x15, 0x200)] * 6]),
    0x20A8D1C: lambda r: 0 if r.random() < 0.9 else 1,
}
