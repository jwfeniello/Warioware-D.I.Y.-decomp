from unicorn.arm_const import UC_ARM_REG_R1


def setup(run, rng, put):
    frame = rng.randrange(-5, 180)
    run.u.reg_write(UC_ARM_REG_R1, ((frame << 12) | rng.randrange(4096)) & 0xFFFFFFFF)
