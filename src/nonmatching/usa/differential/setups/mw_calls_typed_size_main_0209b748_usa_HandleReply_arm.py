import struct
from unicorn.arm_const import UC_ARM_REG_R1, UC_ARM_REG_R2


def setup(run, rng, put):
    cmd = rng.choice([0x60, 0x61, 0x62, 0x63, 0x64, 0x5f, rng.randrange(0x80)])
    data = (rng.randrange(1 << 32) & ~0x7f00) | (cmd << 8)
    run.u.reg_write(UC_ARM_REG_R1, data)
    run.u.reg_write(UC_ARM_REG_R2, 0 if rng.random() < 0.7 else rng.randrange(1, 1 << 32))
    out = 0x30000000 if rng.random() < 0.8 else 0
    put(0x021D66CC + 0x28, struct.pack("<I", out))
    if out:
        put(out, bytes(rng.randrange(256) for _ in range(4)))
