from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3


def setup(run, rng, put):
    base = 0x30000000
    n = rng.choice([0, 1, 2, 3, 5, 8, rng.randrange(2, 20)])
    size = rng.choice([1, 2, 4, 8, rng.randrange(0, 12)])
    run.u.reg_write(UC_ARM_REG_R0, base)
    run.u.reg_write(UC_ARM_REG_R1, n)
    run.u.reg_write(UC_ARM_REG_R2, size)
    run.u.reg_write(UC_ARM_REG_R3, 0x020A0000)
    put(base, bytes(rng.randrange(256) for _ in range(max(n * size, 1) + 16)))
