import struct
from unicorn.arm_const import UC_ARM_REG_R0

SELF, ITEMS, VT = 0x30000000, 0x30010000, 0x30020000
ACTIVE = 0x02000100

returns = {ACTIVE: lambda rng: 1 if rng.random() < 0.8 else 0}


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    put(VT, struct.pack("<5I", 0, 0, 0, 0, ACTIVE))
    put(SELF + 0x1516, bytes([rng.choice([0, 1, 1])]))
    ptrs = []
    for i in range(16):
        if rng.random() < 0.6:
            p = ITEMS + i * 0x100
            ptrs.append(p)
            x1c = rng.randrange(1, 5)
            x14 = rng.randrange(0, x1c) if rng.random() < 0.85 else x1c
            vals = [0] * 15
            vals[0] = VT
            vals[1] = rng.choice([1, 2, 2, 2, 3])
            vals[5] = x14
            vals[7] = x1c
            vals[9] = rng.randrange(4)
            vals[10] = rng.choice([0xd, 0xe, 0xd, 0xe, 1, 2, 3])
            vals[11] = rng.randrange(3)
            vals[12] = rng.randrange(20)
            vals[13] = rng.randrange(4)
            vals[14] = rng.randrange(20)
            put(p, struct.pack("<15I", *vals))
        else:
            ptrs.append(0)
    put(SELF + 0x15e0, struct.pack("<16I", *ptrs))
