import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

SELF, OBJ = 0x30000000, 0x30020000
state = {"sel": 0}


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    run.u.reg_write(UC_ARM_REG_R1, OBJ)
    put(SELF + 0x999F, [1 if rng.random() < 0.9 else 0])
    put(SELF + 0x999E, [rng.choice([0, 1, rng.randrange(256)])])
    put(OBJ + 0x21, [rng.randrange(256) | (0x40 if rng.random() < 0.9 else 0)])
    row = rng.randrange(5)
    put(SELF + 0x9998, struct.pack("<i", row))
    cur = rng.choice([row * 0x12, rng.randrange(0x5A)])
    put(OBJ + 0xBC, [cur])
    put(SELF + 0x9990, struct.pack("<i", cur if rng.random() < 0.9 else cur + 1))
    sel = rng.choice([-1, row * 0x12, cur, rng.randrange(0x5A), rng.randrange(0x5A)])
    state["sel"] = sel
    for i in range(0x5B):
        v = rng.randrange(0x5A)
        if v == sel:
            v = (v + 1) % 0x5A
        put(SELF + i * 0x174 + 0x1A4, [v])
    if sel != -1 and rng.random() < 0.85:
        put(SELF + rng.randrange(0x5B) * 0x174 + 0x1A4, [sel])
    put(SELF + 0x99D8, struct.pack("<I", rng.choice([0, 0x02100000 + 4 * rng.randrange(64)])))
    put(SELF + 0x99DC, struct.pack("<i", rng.randrange(-8, 8)))
    put(SELF + 0x58, struct.pack("<I", rng.choice([0, 0x30040000])))


returns = {0x0204037C: lambda rng: state["sel"]}
