import struct
from unicorn.arm_const import UC_ARM_REG_R0

SELF = 0x02300000
ITEMS = 0x02310000
OBJS = 0x02311000
VTABLE = 0x02312000
MSG = 0x02312100
HOLDER = 0x02312200

returns = {
    0x020188DC: lambda rng: rng.choice([0, 1, 1]),
    0x0201B4FC: lambda rng: HOLDER,
    0x0201C684: lambda rng: rng.choice([0, 1]),
}


def setup(run, rng, put):
    data = bytearray(rng.getrandbits(8) for _ in range(0x1700))
    for i in range(10):
        e = 0x1634 + i * 16
        struct.pack_into("<I", data, e, rng.choice([ITEMS + 0x40 * i] * 4 + [0]))
        data[e + 0xc] = rng.choice([0, 1, 1])
    for j in range(16):
        struct.pack_into("<I", data, 0x15e0 + 4 * j, rng.choice([OBJS + 0x40 * j, 0]))
    put(SELF, data)
    items = bytearray(rng.getrandbits(8) for _ in range(0x280))
    for i in range(10):
        struct.pack_into("<I", items, 0x40 * i + 0x28, rng.choice([0xd, 0xe, 3]))
    put(ITEMS, items)
    objs = bytearray(rng.getrandbits(8) for _ in range(0x400))
    for j in range(16):
        struct.pack_into("<I", objs, 0x40 * j, VTABLE)
        objs[0x40 * j + 0x20] = rng.choice([0, 1])
    put(OBJS, objs)
    put(VTABLE, struct.pack("<4I", 0, 0, 0, 0x0201856C))
    put(HOLDER, bytes(0x48) + struct.pack("<I", rng.choice([0, MSG, MSG])))
    put(MSG, bytes([rng.choice([8, 9, 10, 2])]))
    run.u.reg_write(UC_ARM_REG_R0, SELF)
