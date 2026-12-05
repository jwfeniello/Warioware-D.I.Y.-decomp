import struct
from unicorn.arm_const import UC_ARM_REG_R0

SELF = 0x30000000
VT = 0x30100010
OBJVT = 0x30100100


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, SELF)
    # Primary vtable: word at -0xc is the virtual-base offset.
    put(SELF, struct.pack("<I", VT))
    put(VT - 0x10, struct.pack("<4I", 0, rng.choice([0x40, 0x100, 0x200]), 0, 0))
    # Child object at +0x12564 whose vtable slot 4 is called.
    put(SELF + 0x12564, struct.pack("<I", OBJVT))
    put(OBJVT, struct.pack("<5I", 0, 0, 0, 0, 0x0200A90C))
