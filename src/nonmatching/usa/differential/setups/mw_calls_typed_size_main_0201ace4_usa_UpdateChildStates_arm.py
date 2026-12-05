from unicorn.arm_const import UC_ARM_REG_R0

SELF = 0x02300000


def setup(run, rng, put):
    data = bytearray(rng.getrandbits(8) for _ in range(0x1600))
    data[4] = rng.choice([0, 0, 0, 1])
    for i in range(16):
        e = i * 12
        data[e + 0x1520] = rng.choice([0, 0, 1, 2])
        data[e + 0x1522] = rng.choice([0, 0, 3])
        data[e + 0x1523] = 0
        data[e + 0x1528] = rng.choice([0, 1, 1])
        data[e + 0x1529] = rng.choice([0, 1, 1])
    put(SELF, data)
    run.u.reg_write(UC_ARM_REG_R0, SELF)
