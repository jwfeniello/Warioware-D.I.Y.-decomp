import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

SELF, OBJ = 0x30000000, 0x30020000
state = {"old": 0}


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    run.u.reg_write(UC_ARM_REG_R1, OBJ)
    old = rng.randrange(-1, 100)
    state["old"] = old if rng.random() < 0.5 else old + 1
    put(SELF + 0x9994, struct.pack("<i", old))
    put(OBJ + 8, struct.pack("<I", rng.choice([0, 0x30040000])))


returns = {0x0204037C: lambda rng: state["old"]}
