import struct
from unicorn.arm_const import UC_ARM_REG_R0

# Embedded objects whose virtual methods the function calls.
OBJECTS = (0x0, 0x2704, 0x6684, 0x6BAC, 0x6C84, 0x2C2C, 0x262C)


def setup(run, rng, put):
    # The scene object spans ~0x41300 bytes; a random pointer near the top of
    # the address space or over a loaded image makes retail fault on mapping.
    self = 0x08000000 + rng.randrange(0x4000) * 4
    run.u.reg_write(UC_ARM_REG_R0, self)
    # Give each embedded object a vtable whose slots point at distinct
    # harmless addresses (stubbed as callees), so random slot values near
    # 0xffffffff do not make the indirect calls fault.
    vtable = 0x09000000 + rng.randrange(0x100) * 0x100
    put(vtable, struct.pack("<64I", *(0x09800000 + 0x40 * i + rng.randrange(8) * 4 for i in range(64))))
    for off in OBJECTS:
        put(self + off, struct.pack("<I", vtable))
