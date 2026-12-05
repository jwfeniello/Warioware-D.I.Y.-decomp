from unicorn.arm_const import UC_ARM_REG_R1


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R1, 0 if rng.random() < 0.15 else rng.randrange(1, 1 << 32))


returns = {
    0x0202D690: lambda rng: rng.choice([0, 1, 2, 3, 3, 3, 3, 0xF, 0xF, 5, 14, 0xFFFFFFFF, 20]),
    0x0200C3CC: lambda rng: 0 if rng.random() < 0.1 else rng.randrange(1, 1 << 32),
}
