from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    shift = rng.randrange(33)
    run.u.reg_write(UC_ARM_REG_R0, rng.getrandbits(32) >> shift if shift < 32 else 0)
