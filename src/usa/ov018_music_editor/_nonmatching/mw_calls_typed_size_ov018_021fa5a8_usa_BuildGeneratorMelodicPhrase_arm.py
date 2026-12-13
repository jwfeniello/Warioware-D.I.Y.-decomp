import struct
from unicorn.arm_const import (
    UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_SP,
)

GEN = 0x30000000
ROOTS = 0x30010000
FRAGS = 0x30020000


def _small(rng):
    return rng.randrange(-6, 30) & 0xFFFFFFFF


returns = {
    0x21fab04: lambda rng: rng.randrange(0, 17),
    0x21fad88: _small,
    0x21faf94: _small,
    0x21fadf0: lambda rng: rng.randrange(-3, 30) & 0xFFFFFFFF,
    0x21fac44: lambda rng: rng.randrange(-12, 13) & 0xFFFFFFFF,
    0x21facec: lambda rng: 0xFFFFFFFF if rng.random() < 0.5 else rng.randrange(-4, 5) & 0xFFFFFFFF,
}


def setup(run, rng, put):
    u = run.u
    gen = bytearray(rng.randrange(256) for _ in range(0x3590))
    gen[0x350e] = rng.choice([0, 1, 2, 3, 4, 5, rng.randrange(7)])
    gen[0x351a] = rng.randrange(0, 30)
    gen[0x351b] = rng.randrange(-5, 25) & 0xFF
    gen[0x3554] = rng.randrange(0, 3)
    struct.pack_into("<I", gen, 0x3560, ROOTS)
    struct.pack_into("<I", gen, 0x3580, FRAGS)
    put(GEN, gen)
    put(ROOTS, bytes(rng.randrange(256) for _ in range(16)))
    frags = bytearray()
    for _ in range(64):
        count = rng.randrange(0, 6)
        kind = 0x20 if rng.random() < 0.3 else rng.randrange(256)
        frags += bytes([count, kind, rng.randrange(256)])
        frags += bytes(rng.randrange(-8, 15) & 0xFF for _ in range(4))
    put(FRAGS, frags)
    # fragment indices filled into the candidate buffer by the stub must stay in range,
    # but the stub fills random bytes; map a wide area instead.
    u.reg_write(UC_ARM_REG_R0, GEN)
    chord = bytes([rng.randrange(256), rng.randrange(256)] + [rng.randrange(0, 25) for _ in range(5)]) + b"\0"
    u.reg_write(UC_ARM_REG_R1, struct.unpack_from("<I", chord, 0)[0])
    u.reg_write(UC_ARM_REG_R2, struct.unpack_from("<I", chord, 4)[0])
    u.reg_write(UC_ARM_REG_R3, rng.randrange(0, 9))
    sp = u.reg_read(UC_ARM_REG_SP)
    previous = 0xFFFFFFFF if rng.random() < 0.3 else rng.randrange(0, 25)
    position = 4 if rng.random() < 0.5 else rng.randrange(0, 8)
    u.mem_write(sp, struct.pack("<II", previous, position))
