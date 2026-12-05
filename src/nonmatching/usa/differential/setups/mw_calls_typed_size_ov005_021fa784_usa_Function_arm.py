from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    self_ = 0x30000000 + rng.randrange(0x100) * 4
    run.u.reg_write(UC_ARM_REG_R0, self_)
    run.u.reg_write(UC_ARM_REG_R1, rng.randrange(26) if rng.random() < 0.95 else rng.getrandbits(32))
    put(self_ + 0x25AB, [rng.choice([0, 1])])
