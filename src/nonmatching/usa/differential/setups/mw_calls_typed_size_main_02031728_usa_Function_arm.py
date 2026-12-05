from unicorn.arm_const import UC_ARM_REG_R0

SELF = 0x30000000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    data = bytearray(rng.randrange(256) for _ in range(15 * 0x88 + 0x20))
    for i in range(15):
        data[i * 0x88] = rng.randrange(4)  # block size code at +0xb104
        for j in range(4):
            data[i * 0x88 + j * 0x1C + 0x16] = rng.choice((0, 0, 1, 2, 3))  # count at +0xb11a
    put(SELF + 0xB104, bytes(data))
