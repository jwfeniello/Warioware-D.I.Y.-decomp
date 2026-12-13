from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

SELF = 0x30000000
TEXT = 0x30010000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    run.u.reg_write(UC_ARM_REG_R1, rng.choice([0, 0, 0, 1, 2]))
    put(SELF + 0x1A08, TEXT.to_bytes(4, "little"))


def found(rng):
    if rng.random() < 0.08:
        return 0
    # Pointers into one region, so the body scan sees both orders against its end.
    return 0x10000000 + rng.randrange(0x4000) * 4 + rng.randrange(4)


returns = {
    0x02211FF8: lambda rng: 1 if rng.random() < 0.88 else rng.choice([0, 2]),
    0x020AB7B4: found,
    0x020AB40C: lambda rng: rng.randrange(0x40),
    0x020AB684: lambda rng: 0 if rng.random() < 0.75 else rng.choice([1, -1]),
}
