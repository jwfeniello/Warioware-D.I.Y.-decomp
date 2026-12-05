import struct
from unicorn.arm_const import UC_ARM_REG_R1


def setup(run, rng, put):
    put(0x021A2C24, struct.pack("<I", 0 if rng.random() < 0.8 else rng.getrandbits(32)))
    put(0x020C97D8 + 0x818, struct.pack("<I", rng.choice([0, 0x2A2F, 0x2A30, rng.randrange(0x2A30), rng.getrandbits(32)])))
    idx = rng.randrange(8)
    run.u.reg_write(UC_ARM_REG_R1, idx)
    put(0x021A59D4 + 4 * idx, struct.pack("<I", rng.choice([0xFFFFFFFF, 0xFFFFFFFE, rng.getrandbits(32), 0])))
