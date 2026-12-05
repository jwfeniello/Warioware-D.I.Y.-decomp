import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    obj = run.u.reg_read(UC_ARM_REG_R0)
    if rng.random() < 0.5:
        put(obj + 0xe2a, struct.pack("<h", 0x20))
        put(obj + 0x23e5, bytes([rng.choice([0, 1])]))
        if rng.random() < 0.5:
            v = run.u.reg_read(UC_ARM_REG_R1)
            put(obj + 0x23d0, struct.pack("<I", v))
    else:
        put(obj + 0xe2a, struct.pack("<h", rng.choice([0, 0x1f, 0x1c, 5, -8, rng.randrange(-0x8000, 0x8000)])))
    if rng.random() < 0.2:
        run.u.reg_write(UC_ARM_REG_R1, 0)
        put(obj + 0x23d4, struct.pack("<I", rng.choice([0, 0, rng.getrandbits(32)])))
