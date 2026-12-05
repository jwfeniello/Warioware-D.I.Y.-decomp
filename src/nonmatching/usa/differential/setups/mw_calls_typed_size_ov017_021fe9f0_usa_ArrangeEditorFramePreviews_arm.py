import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, rng.choice([0, 0x30000000, 0x30000000]))
    put(0x021A2BA4, struct.pack("<i", -1 if rng.random() < 0.1 else rng.randrange(8)))


returns = {
    0x02031458: lambda rng: rng.choice([0, 1, 2, 3, 4, 5]),
    0x02031408: lambda rng: rng.randrange(0, 5),
    0x020310A4: lambda rng: rng.randrange(0, 8),
}
