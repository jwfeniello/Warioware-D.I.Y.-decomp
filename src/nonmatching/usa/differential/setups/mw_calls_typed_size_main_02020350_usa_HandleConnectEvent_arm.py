import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

S, E = 0x30000000, 0x30010000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, S)
    run.u.reg_write(UC_ARM_REG_R1, E)
    status = rng.choice([0, 0, 0, 0, 1, 0xB, 0xC, 0xC, 2])
    kind = rng.choice([5, 6, 7, 8, 9, 0xA, 0x1A, 0x19])
    put(E + 2, struct.pack("<H", status))
    put(E + 8, struct.pack("<HH", kind, rng.randrange(0x10000)))
    put(S + 0x1C92, bytes([rng.randrange(8)]))
