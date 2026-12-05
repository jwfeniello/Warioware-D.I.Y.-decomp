from unicorn.arm_const import UC_ARM_REG_R0



def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, 0x30000000)


returns = {
    0x0201E430: lambda rng: rng.choice([3, 3, 0xA, 0xA, 0xA, 1]),
    0x0201E46C: lambda rng: 0 if rng.random() < 0.8 else 1,
}
