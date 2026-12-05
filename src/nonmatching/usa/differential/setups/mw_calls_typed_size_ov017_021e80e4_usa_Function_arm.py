import struct
from unicorn.arm_const import UC_ARM_REG_R0

O = 0x30000000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, O if rng.random() < 0.95 else 0)
    put(O + 0x1CD9D, bytes([rng.choice([0, 0, 1])]))
    put(O + 0x1CDC4, bytes([rng.choice([0, 1])]))
    put(O + 0x2C62, struct.pack("<h", rng.choice([5, 5, 4, 6])))
    put(O + 0x1DD40, struct.pack("<i", rng.randrange(4)))
    a = rng.randrange(4)
    put(O + 0x1DE0C, struct.pack("<i", a))
    put(O + 0x1DE14, struct.pack("<i", a if rng.random() < 0.5 else a + 1))
    put(0x021A2C94, struct.pack("<i", rng.choice([2, 5, 0, 1, 3])))
    put(0x021A2C88, struct.pack("<i", rng.randrange(4)))


returns = {0x02039DBC: lambda rng: rng.choice([0, 1, 1])}
