import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3

SELF = 0x30000000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    run.u.reg_write(UC_ARM_REG_R1, rng.randrange(12))
    run.u.reg_write(UC_ARM_REG_R2, rng.randrange(12))
    run.u.reg_write(UC_ARM_REG_R3, rng.choice([0, 1, rng.getrandbits(32)]))
    put(SELF + 0x2B730, struct.pack("<I", rng.randrange(64) if rng.random() < 0.95 else rng.getrandbits(32)))
    put(SELF + 0x2B76C, struct.pack("<I", rng.choice([0, 0, 1, rng.randrange(8)])))
    put(SELF + 0x2B7E8, struct.pack("<I", rng.randrange(6)))
    put(SELF + 0x2B7EC, struct.pack("<I", rng.randrange(6)))
    put(SELF + 0x2B7F3, bytes([rng.choice([0, 0, 1, rng.randrange(256)])]))
    put(0x021A2C24, struct.pack("<I", rng.choice([4, 4, rng.randrange(8)])))


returns = {
    0x0202DDE8: lambda rng: rng.randrange(8),
    0x0202DE40: lambda rng: rng.choice([0, rng.randrange(8)]),
    0x021F3FD4: lambda rng: rng.choice([0, 1, 2, 2, 3, 3]),
    0x021F4ABC: lambda rng: rng.choice([0, 1, 2, 2, 3, 3]),
    0x022063DC: lambda rng: rng.choice([0, 0, 1]),
    0x0200B618: lambda rng: rng.choice([0, 1]),
}
