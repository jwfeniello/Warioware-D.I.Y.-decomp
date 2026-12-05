import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    if rng.random() < 0.9:
        run.u.reg_write(UC_ARM_REG_R0, 0x1A)
    ctx, buf, out = 0x30000000, 0x30001000, 0x30002000
    run.u.reg_write(UC_ARM_REG_R1, ctx)
    put(ctx + 0x10, struct.pack("<I", buf))
    put(ctx + 0x20, struct.pack("<I", 0 if rng.random() < 0.05 else out))
    b = [rng.randrange(256) for _ in range(12)]
    b[1] = rng.choice([1, 1, 1, 0xFF, 0xFF, 0xFE, rng.randrange(256)])
    if b[1] == 1:
        b[2] = rng.randrange(25)
        b[3] = 0 if rng.random() < 0.9 else rng.randrange(256)
    else:
        b[2] = 0 if rng.random() < 0.8 else rng.randrange(256)
        b[4] = rng.randrange(7)
    put(buf, b)
