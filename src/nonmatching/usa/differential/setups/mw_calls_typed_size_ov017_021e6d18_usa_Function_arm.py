import struct
from unicorn.arm_const import UC_ARM_REG_R0

O = 0x30000000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, O)
    put(O + 0x2C62, struct.pack("<h", rng.choice(list(range(-1, 11)))))
    put(O + 0x3BD2, struct.pack("<h", rng.randrange(-1, 9)))
    put(O + 0x49CE, struct.pack("<h", rng.randrange(0, 5)))
    put(O + 0x5DF6, struct.pack("<h", rng.choice([4, 4, 3, rng.randrange(-5, 10)])))
    put(O + 0x1CD9C, bytes([rng.choice([0, 0, 1])]))
    put(O + 0x1CDC4, bytes([rng.choice([0, 1])]))
    put(O + 0x1CD94, struct.pack("<i", rng.choice([5, 5, 4, rng.randrange(-100, 100)])))
    a = rng.randrange(4)
    put(O + 0x1DE0C, struct.pack("<2i", a, a if rng.random() < 0.5 else a + 1))
    b = rng.randrange(4)
    put(O + 0x1DE24, struct.pack("<2i", b, b if rng.random() < 0.5 else b + 1))
    put(0x021A2C94, struct.pack("<i", rng.choice([2, 5, 0, 1, 3])))
