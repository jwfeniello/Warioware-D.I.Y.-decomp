import struct
from unicorn.arm_const import UC_ARM_REG_R0

O = 0x30000000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, O)
    put(O + 0x1CD94, struct.pack("<i", rng.randrange(-1, 21)))
    put(O + 0x1CDA1, bytes([rng.choice([0, 0, 1, rng.randrange(256)])]))
    put(O + 0x1DD40, struct.pack("<i", rng.randrange(4)))
    put(O + 0x1DDA0, struct.pack("<4i", *(rng.randrange(-50, 300) for _ in range(4))))
    put(O + 0x2648, struct.pack("<I", rng.choice([0, 2, 3, 5, rng.getrandbits(32)])))
    put(O + 0x5A26, struct.pack("<h", rng.choice([1, 1, 0, rng.randrange(-5, 5)])))


returns = {0x021F5F7C: lambda rng: 0 if rng.random() < 0.9 else rng.randrange(1, 5)}
