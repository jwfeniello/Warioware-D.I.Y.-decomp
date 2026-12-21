from unicorn.arm_const import UC_ARM_REG_R1


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R1, 0 if rng.random() < 0.1 else 1)


returns = {
    0x21E389C: lambda rng: rng.choice([0, 0, 1, 1, 2, 3, 4, 5, 6, 7, 0xF, 8, -1]),
    0x202D6F8: lambda rng: rng.choice([0x41, 0x41, rng.randrange(-5, 40)]),
    0x2206258: lambda rng: rng.randrange(0, 40),
    0x21F3AE0: lambda rng: 0 if rng.random() < 0.1 else 0x02100000 + rng.randrange(0x1000),
}
