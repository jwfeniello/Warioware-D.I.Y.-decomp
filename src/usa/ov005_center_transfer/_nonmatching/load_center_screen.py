import struct
from unicorn.arm_const import UC_ARM_REG_R0

# Objects whose virtual slot 0x38 is called, as (offset, count); stride 0x170.
VIRTUAL = [
    (0x45B4, 3), (0x4ADC, 0x17), (0x6E74, 0x1A), (0x94AC, 4), (0x9B44, 5),
    (0xE3FC, 10), (0xF25C, 10), (0x10194, 2), (0x1054C, 3), (0x11BCC, 0x18),
    (0x14694, 8), (0x187E4, 3),
]
# Vtable words read for slot 4 calls near the end.
SLOT4 = [0x28BC4, 0x28C14, 0x28C64, 0x28CB4]


def setup(run, rng, put):
    self_ = 0x30000000 + rng.randrange(0x400) * 4
    run.u.reg_write(UC_ARM_REG_R0, self_)
    vtable = 0x0E000000 + rng.randrange(0x100) * 0x40
    # Point the slots at known functions so their arguments get compared:
    # slot 0x38 at a three-argument callee, slot 4 at a two-argument one.
    put(vtable, struct.pack("<II", 0, 0x0200EA20))
    put(vtable + 0x38, struct.pack("<I", 0x02042B6C))
    for offset, count in VIRTUAL:
        for i in range(count):
            put(self_ + offset + i * 0x170, struct.pack("<I", vtable))
    for offset in SLOT4:
        put(self_ + offset, struct.pack("<I", vtable))
