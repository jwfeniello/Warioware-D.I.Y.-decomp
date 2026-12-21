import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    cfg = 0x30000000
    run.u.reg_write(UC_ARM_REG_R0, cfg)
    words = [0 if rng.random() < 0.4 else rng.getrandbits(32) for _ in range(12)]
    if rng.random() < 0.4:
        words[5] = words[6] = 0
    put(cfg, struct.pack("<12I", *words))
