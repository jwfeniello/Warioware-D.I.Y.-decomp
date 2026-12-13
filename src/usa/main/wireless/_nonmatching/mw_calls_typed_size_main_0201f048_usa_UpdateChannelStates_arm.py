import struct
from unicorn.arm_const import UC_ARM_REG_R0

S = 0x30000000

returns = {0x0201E18C: lambda rng: 0xFF if rng.random() < 0.2 else rng.randrange(16)}


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, S)
    recs = bytearray()
    for i in range(16):
        r = bytearray(0x23)
        r[0] = rng.choice([0, 0, 1])
        r[0x20] = rng.choice([0, 0, 1])
        r[0x21] = rng.choice([0, 0, 1])
        r[0x22] = rng.choice([0, 0, 1])
        recs += r
    put(S + 0x17CA, bytes(recs))
    put(S + 0x1A61, bytes([rng.choice([0, 0, 1])]))
    put(S + 0x23C3, bytes([rng.choice([0, 1, 1])]))
