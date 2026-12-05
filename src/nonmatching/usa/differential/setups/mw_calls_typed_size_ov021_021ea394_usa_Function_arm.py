from unicorn.arm_const import UC_ARM_REG_R1


def setup(run, rng, put):
    f = rng.choice([rng.randrange(0, 0x70), rng.randrange(0x2c, 0x38), rng.randrange(0x58, 0x70), rng.randrange(-4, 8)])
    run.u.reg_write(UC_ARM_REG_R1, ((f << 12) | rng.randrange(0x1000)) & 0xFFFFFFFF)
