import struct
from unicorn.arm_const import UC_ARM_REG_R0

S, TAB = 0x30000000, 0x30400000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, S)
    put(S + 0x1C5F0, struct.pack("<i", rng.randrange(-40, 200)))
    put(S + 0x209F0, struct.pack("<i", rng.choice([0, 1, 2, 0, 1, 2, 3])))
    put(S + 0x209EC, struct.pack("<i", rng.choice([0, 1, 2, 3, 4, 4])))
    put(S + 0x1C5CC, struct.pack("<i", rng.choice([0, 1, 1, 5])))
    put(S + 0x1C5D2, bytes([rng.choice([0, 1])]))
    put(S + 0x22459, bytes([rng.choice([0, 1])]))
    put(S + 0x1BC54, struct.pack("<h", rng.randrange(0x60, 0x6B)))
    put(0x021A2C1C, struct.pack("<I", TAB))
    put(TAB + 6, bytes([rng.randrange(0, 8)]))
    put(TAB + 0x100, bytes(rng.choice([0, rng.randrange(0, 12)]) for _ in range(0x114 * 8)))
