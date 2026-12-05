from unicorn.arm_const import UC_ARM_REG_R1


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R1, rng.choice([0, 1, 2, 3, 5, 0x40, (-1) & 0xFFFFFFFF]))
