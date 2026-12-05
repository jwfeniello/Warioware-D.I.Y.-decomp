import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    # Valid vtables: virtual-base offset at vtable[-3] and the slot-3 method
    # of the subobject at +0x38, so random states reach the tail.
    self = run.u.reg_read(UC_ARM_REG_R0)
    vt, vt2 = 0x31000100, 0x31000200
    put(vt - 0xC, struct.pack("<i", rng.randrange(0, 0x40) * 4))
    put(self, struct.pack("<I", vt))
    put(self + 0x38, struct.pack("<I", vt2))
    put(vt2 + 0xC, struct.pack("<I", 0x02000000 + rng.randrange(0x100) * 4))
