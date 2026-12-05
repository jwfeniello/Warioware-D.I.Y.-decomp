import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2

S, OUT, TAB = 0x30000000, 0x30100000, 0x30200000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, S)
    run.u.reg_write(UC_ARM_REG_R1, OUT)
    run.u.reg_write(UC_ARM_REG_R2, rng.randrange(3))
    put(S + 0x3564, struct.pack("<I", TAB))
    put(S + 0x3511, bytes(rng.randrange(0, 16) for _ in range(16)))
    put(TAB, bytes(rng.randrange(0, 10) if i % 4 == 0 else rng.randrange(256) for i in range(64)))
    put(S + 0x351A, bytes([rng.randrange(256), rng.randrange(256)]))
