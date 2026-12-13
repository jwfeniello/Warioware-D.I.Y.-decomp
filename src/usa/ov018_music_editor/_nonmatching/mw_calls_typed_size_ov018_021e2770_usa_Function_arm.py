import struct
from unicorn.arm_const import UC_ARM_REG_R0

P = 0x30000000        # the scene object
VT = 0x30100000       # shared vtable for all embedded objects
STUB = 0x30200000     # virtual method target (answered by the stub hook)
ROWS = 0x30300000     # table addressed by 021a2c50
OTHER = 0x30400000    # object held in 021a2be8

# (base, stride, count) of every object whose vtable slot 0x38 is called
OBJECTS = [
    (0x26D4, 0x174, 4), (0x2D8C, 0x174, 2), (0x314C, 0x170, 13),
    (0x44D4, 0x170, 4), (0x4B6C, 0x170, 5), (0xB08C, 0x170, 0x80),
    (0x16964, 0x170, 8), (0x1A494, 0x170, 2), (0x1A84C, 0x170, 2),
    (0x1AC04, 0x170, 10), (0x20434, 0x170, 8), (0x2108C, 0x170, 8),
    (0x23000, 0, 1),
]


def w32(put, address, value):
    put(address, struct.pack("<I", value & 0xFFFFFFFF))


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, P)
    w32(put, VT + 0x38, STUB + 0x40 * rng.randrange(4))
    for base, stride, count in OBJECTS:
        for i in range(count):
            w32(put, P + base + i * stride, VT)
    w32(put, 0x021CAD24 + 0xB2C, OTHER + rng.randrange(0, 0x100, 4))
    w32(put, 0x021A2C50, rng.choice([0, ROWS, ROWS + 0x40]))
    w32(put, 0x021A2BE8, OTHER + 0x800)
    w32(put, 0x021A2BE4, rng.choice([-1, 0, 1, 2, 3]))
    w32(put, 0x021A2BAC, rng.choice([-1, 0, 1, 2, 3]))
    w32(put, 0x021A2C48, rng.choice([0, 1, 2, 3, 4, 4]))
    w32(put, 0x021A2C40, rng.choice([-1, 0, 1, 1, 2]))
    w32(put, 0x021A2C24, rng.choice([3, 3, 0, 1, 2]))
    w32(put, 0x020C0B60, rng.choice([-1, -1, 0, 1, 5, rng.getrandbits(32)]))
    put(0x020C0B57, bytes([rng.choice([0, 0, 1, rng.randrange(256)])]))
    put(P + 0x2B774, struct.pack("<i", rng.randrange(-4, 8)))
    put(P + 0x2B74C, struct.pack("<i", rng.randrange(-4, 8)))
