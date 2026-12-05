import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_SP

S = 0x30000000

returns = {0x020261AC: lambda rng: 0 if rng.random() < 0.2 else S + 0x1000 + rng.randrange(0x100) * 4}


def setup(run, rng, put):
    u = run.u
    u.reg_write(UC_ARM_REG_R0, S)
    put(S, bytes([0 if rng.random() < 0.8 else 1]))
    u.reg_write(UC_ARM_REG_R2, rng.randrange(7))
    u.reg_write(UC_ARM_REG_R3, rng.randrange(4))
    sp = u.reg_read(UC_ARM_REG_SP)
    u.mem_write(sp, struct.pack("<I", rng.randrange(2)))
