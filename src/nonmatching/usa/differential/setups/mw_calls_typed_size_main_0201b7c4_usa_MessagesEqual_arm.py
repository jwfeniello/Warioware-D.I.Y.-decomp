from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

A = 0x02300000
B = 0x02300100


def setup(run, rng, put):
    a = bytearray(rng.choice([0, 1, 2]) for _ in range(0x14))
    a[0] = rng.randrange(0, 12)
    b = bytearray(a)
    for _ in range(rng.choice([0, 0, 1, 1, 2])):
        i = rng.choice([0, 4, 5, 6, 7, 8, 9, 0xc, 0xd, 0x10])
        b[i] ^= 1
    put(A, a)
    put(B, b)
    run.u.reg_write(UC_ARM_REG_R0, A)
    run.u.reg_write(UC_ARM_REG_R1, B)
