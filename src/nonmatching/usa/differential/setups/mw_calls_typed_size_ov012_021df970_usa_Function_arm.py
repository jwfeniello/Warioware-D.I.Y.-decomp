import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    self, g = 0x30000000, 0x34000000
    run.u.reg_write(UC_ARM_REG_R0, self)
    put(0x021CB850, struct.pack("<I", g))
    put(g + 0xE605, bytes([rng.choice([0, 1, 1, rng.randrange(256)])]))
    tbl = g + 0xB961
    for i in range(4):
        put(tbl + i * 32, bytes(rng.choice([0xFF, 0xFF, rng.randrange(16)]) for _ in range(0x22)))
        put(tbl + 0x80 + i * 32, bytes(rng.choice([0xFF, 0xFF, 0xFF, rng.randrange(16)]) for _ in range(0x22)))
    put(self + 0x296A, struct.pack("<h", 1 if rng.random() < 0.85 else rng.randrange(-3, 4)))
    put(self + 0x1E81C, struct.pack("<i", 1 if rng.random() < 0.85 else rng.randrange(-3, 4)))
    put(self + 0x1E850, bytes([0 if rng.random() < 0.15 else rng.randrange(1, 256)]))
    put(self + 0x1E844, struct.pack("<i", rng.choice([0x20, 0x20, rng.randrange(-4, 0x21), rng.randrange(0, 0x21), rng.randrange(0, 8) * 4])))
    put(self + 0x1E820, struct.pack("<i", rng.randrange(-1, 3)))
    put(self + 0x1DE94, struct.pack("<i", rng.choice([0, 0, rng.randrange(1, 5)])))
    vt = 0x34100000
    put(self, struct.pack("<I", vt + 0x10))
    put(vt + 4, struct.pack("<i", rng.randrange(0, 0x100) * 4))
    put(self + 0x38, struct.pack("<I", vt + 0x40))
    put(vt + 0x40, struct.pack("<4I", 0x02038D04, 0x02038D04, 0x02038D04, rng.choice([0x0200D814, 0x02038D8C])))
