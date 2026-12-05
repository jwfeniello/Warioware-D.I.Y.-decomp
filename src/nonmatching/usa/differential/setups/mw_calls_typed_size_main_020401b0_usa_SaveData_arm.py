import struct
from unicorn.arm_const import UC_ARM_REG_R0

SELF, BUF, SAVE = 0x30000000, 0x30040000, 0x021A2D24


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    put(SELF + 0x99E0, struct.pack("<I", BUF))
    data = bytearray(rng.getrandbits(8) for _ in range(0x3000))
    put(SAVE, data)
    put(0x021CAD24 + 0xB08, [0])
    if rng.random() < 0.5:
        data[rng.randrange(0x3000)] ^= 1 << rng.randrange(8)
    put(BUF, data)
