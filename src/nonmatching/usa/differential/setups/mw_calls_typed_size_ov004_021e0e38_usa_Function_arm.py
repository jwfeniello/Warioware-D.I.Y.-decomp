import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

SELF = 0x30000000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    run.u.reg_write(UC_ARM_REG_R1, rng.randrange(10) if rng.random() < 0.95 else rng.getrandbits(32))
    put(SELF, struct.pack("<I", 0x30100010))
    put(0x30100004, struct.pack("<I", rng.randrange(0x100) * 4))
    put(SELF + 0x2B50, struct.pack("<I", rng.randrange(13)))
    put(SELF + 0x2B48, bytes([rng.choice([0, 1])]))
    put(SELF + 0x2B4A, bytes([rng.choice([0, 1])]))
    put(SELF + 0x2B71, bytes([rng.randrange(4)]))
    put(0x021A2B5C, bytes([rng.randrange(4)]))
    put(0x021A2B71, bytes([rng.randrange(3)]))
    put(0x021A2B72, bytes([rng.randrange(3)]))
    put(0x021A2B76, struct.pack("<h", rng.randrange(6)))
    put(0x021A5847, bytes([rng.choice([0, 1])]))


returns = {
    0x021EA560: lambda rng: rng.randrange(8),
    0x021EA4B8: lambda rng: rng.randrange(8),
}
