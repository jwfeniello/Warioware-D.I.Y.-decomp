from unicorn.arm_const import UC_ARM_REG_R1, UC_ARM_REG_R2


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R1, rng.choice([0, 0, 1, rng.randrange(1 << 32)]))
    run.u.reg_write(UC_ARM_REG_R2, rng.choice([0, 1, rng.randrange(2, 26), rng.randrange(2, 26), rng.randrange(2, 26)]))
