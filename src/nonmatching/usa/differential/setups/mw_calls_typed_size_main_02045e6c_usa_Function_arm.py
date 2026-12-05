import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    obj, tbl, this = 0x30000000, 0x30004000, 0x30005000
    run.u.reg_write(UC_ARM_REG_R0, obj)
    put(obj + 0x20, bytes([rng.randrange(256) | (8 if rng.random() < 0.9 else 0)]))
    put(obj + 0x40, bytes([rng.randrange(256) | (1 if rng.random() < 0.9 else 0)]))
    put(obj + 0xc8, bytes([rng.randrange(256), rng.choice([0, 1, 2, 3]), rng.randrange(5), rng.randrange(256)]))
    put(obj + 0xc, struct.pack("<i", rng.randrange(-0x10000, 0x40000)))
    put(obj + 0xce, struct.pack("<hh", rng.randrange(-4, 40), rng.randrange(-4, 4)))
    put(obj + 0x24, struct.pack("<i", rng.choice([0, -1, rng.randrange(0x40000)])))
    put(obj + 0x44, struct.pack("<Ii", tbl, rng.randrange(1, 8)))
    put(tbl, bytes(rng.randrange(64) for _ in range(0x60)))
    put(obj + 0x58, struct.pack("<I", 0 if rng.random() < 0.2 else this))
    put(obj + 0xb4, struct.pack("<Ii", rng.choice([0, 0x02001000, 8]), rng.choice([0, 1, 4, 5])))
    put(this, struct.pack("<I", this + 0x100))
    put(this + 2, struct.pack("<I", this + 0x100))
    put(this + 0x108, struct.pack("<I", 0x02002000))
    put(obj + 0xd4, struct.pack("<I", rng.choice([0, 1])))
