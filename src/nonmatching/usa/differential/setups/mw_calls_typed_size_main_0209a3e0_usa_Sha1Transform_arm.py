from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2


def setup(run, rng, put):
    ctx, data = 0x30000000, 0x30001000
    run.u.reg_write(UC_ARM_REG_R0, ctx)
    run.u.reg_write(UC_ARM_REG_R1, data)
    run.u.reg_write(UC_ARM_REG_R2, rng.choice([0x40, 0x40, 0x80, 0xc0, 0x41, 0x7f, 0, -5 & 0xffffffff]))
    put(ctx, bytes(rng.randrange(256) for _ in range(20)))
    put(data, bytes(rng.randrange(256) for _ in range(0x100)))
