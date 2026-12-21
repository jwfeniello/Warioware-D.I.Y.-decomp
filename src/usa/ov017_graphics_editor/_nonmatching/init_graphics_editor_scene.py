import struct
from unicorn.arm_const import UC_ARM_REG_R0

# The two widget loops (14 objects at +0x6634, 11 at +0x7ce4, stride 0x174)
# and the object at +0x1bf04 call vtable slot 0x38 of each object. Random memory sends that call to
# unmapped addresses, so give every object a fake vtable whose slot points at
# a real ROM function (stubbed by the harness like any other callee).
VTABLE = 0x31000000
SLOT_TARGET = 0x020118BC


def setup(run, rng, put):
    # Scene mode (0..5 handled by several switches, 6+ is the default path)
    # and the flag compared with 3 before the per-mode message calls.
    if rng.random() < 0.85:
        put(0x021A2C94, struct.pack("<I", rng.randrange(8)))
    if rng.random() < 0.3:
        put(0x021A2C24, struct.pack("<I", 3))
    roll = rng.random()
    if roll < 0.9:
        base = 0x30000000 + rng.randrange(0, 0x4000) * 4
    else:
        return  # fully random object pointer
    run.u.reg_write(UC_ARM_REG_R0, base)
    if rng.random() < 0.8:
        # halfword selecting the table stored at +0x1de48
        put(base + 0x2C62, struct.pack("<h", rng.randrange(8)))
    table = bytearray(rng.randrange(256) for _ in range(0x40))
    table[0x38:0x3C] = struct.pack("<I", SLOT_TARGET)
    put(VTABLE, table)
    for first, count in ((0x6634, 14), (0x7CE4, 11), (0x1BF04, 1)):
        for i in range(count):
            put(base + first + i * 0x174, struct.pack("<I", VTABLE))
