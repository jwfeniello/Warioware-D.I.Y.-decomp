import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2


def setup(run, rng, put):
    cv, buf = 0x30000000, 0x31000000
    if rng.random() < 0.05:
        run.u.reg_write(UC_ARM_REG_R0, 0)
        return
    run.u.reg_write(UC_ARM_REG_R0, cv)
    put(cv, struct.pack("<I", buf) + bytes(8) + bytes([rng.choice([4, 4, 4, 2, 8])]))
    put(buf, bytes(rng.randrange(256) for _ in range(0x6000)))
    x = rng.randrange(0, 240)
    run.u.reg_write(UC_ARM_REG_R1, x)
    run.u.reg_write(UC_ARM_REG_R2, rng.choice([rng.randrange(0, 20), rng.randrange(0, 256 - x)]))
