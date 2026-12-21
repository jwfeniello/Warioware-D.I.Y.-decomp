import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def w32(put, a, v):
    put(a, struct.pack("<I", v & 0xFFFFFFFF))


def setup(run, rng, put):
    self_ = 0x30000000 + rng.randrange(0x100) * 4
    run.u.reg_write(UC_ARM_REG_R0, self_)
    run.u.reg_write(UC_ARM_REG_R1, 0 if rng.random() < 0.8 else rng.randrange(1, 4))
    g = 0x32000000 + rng.randrange(0x100) * 4
    w32(put, 0x021A2B90, g)
    s = g + 0xF64
    put(s + 0xE2C, [rng.choice([0, 1, 1, 1]), rng.choice([0, 1]),
                    0 if rng.random() < 0.7 else 1, 0 if rng.random() < 0.6 else 1])
    put(self_ + 0x2551, [1 if rng.random() < 0.9 else 0])
    mode = rng.choice([0, 1, 2, 2, 3])
    idx = rng.randrange(3)
    w32(put, s + 0xE30, mode)
    w32(put, s + 0xE34, idx)
    w32(put, s + 0xE3C, rng.choice([0, 0, 2, 4, rng.randrange(8)]))
    w32(put, s + 0xE40, rng.choice([-1, 0, 0, 5]))
    counts = {}
    for off in (0x15C8, 0x1680, 0x1A58 + idx * 4):
        counts[off] = rng.randrange(7)
        w32(put, g + off, counts[off])
    a = {0: counts[0x15C8] * 0x118, 1: counts[0x1680] * 0x39B,
         2: counts[0x1A58 + idx * 4] * 0x105}
    for m, off in ((0, s + 0x718), (1, s + 0x7D0), (2, s + 0xBAC + idx * 0xB0)):
        w32(put, off, a[m] if rng.random() < 0.5 else rng.randrange(0x10000))
    r7 = a.get(mode, 0)
    w32(put, self_ + 0x4B1B8, r7 if rng.random() < 0.5 else rng.randrange(0x10000))
    # Second half: request a new load.
    w32(put, s, rng.choice([0, 1, 2, 3]))
    k = rng.randrange(3)
    w32(put, s + 0x30, k)
    put(s + 0x668, [0 if rng.random() < 0.8 else 1])
    put(s + 0x720, [0 if rng.random() < 0.8 else 1])
    put(s + 0xAFC + k, [0 if rng.random() < 0.8 else 1])
    w32(put, s + 0x664, 0 if rng.random() < 0.2 else 1)
    w32(put, s + 0x71C, 0 if rng.random() < 0.2 else 1)
    w32(put, s + 0xAF4 + k * 4, 0 if rng.random() < 0.2 else 1)


def _zero(p):
    return lambda rng: 0 if rng.random() < p else rng.randrange(1, 8)


returns = {
    0x02026704: _zero(0.9),
    0x02203400: _zero(0.9),
    0x020266F4: _zero(0.5),
    0x02202B90: _zero(0.2),
    0x020266E4: _zero(0.2),
    0x02026714: _zero(0.8),
}
