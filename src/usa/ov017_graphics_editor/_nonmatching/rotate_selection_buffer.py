import struct
from unicorn.arm_const import UC_ARM_REG_R0

# The selection's width and height at +0x1de50. They are at most the canvas
# (192 x 128); random halfwords would make the copy loop run for billions of
# steps, so use small selections and an object whose pixels are mapped.


def setup(run, rng, put):
    base = 0x30000000 + rng.randrange(0, 0x4000) * 4
    run.u.reg_write(UC_ARM_REG_R0, base)
    put(base + 0x1DE50, struct.pack("<HH", rng.randrange(0, 33), rng.randrange(0, 33)))
