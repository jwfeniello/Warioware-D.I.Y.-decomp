import struct
from unicorn.arm_const import UC_ARM_REG_R0

O = 0x30000000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, O)
    put(O + 0x1CD94, struct.pack("<i", rng.randrange(-1, 22)))
    put(O + 0x1CDA0, bytes([rng.choice([1, 1, 1, 0]), 0, 0, rng.choice([1, 1, 1, 0])]))
    put(O + 0x1DD5C, struct.pack("<2i", rng.randrange(0, 200), rng.randrange(0, 200)))
    put(O + 0x1DD64, struct.pack("<2i", rng.randrange(0, 256), rng.randrange(0, 192)))
    put(O + 0x1DD84, struct.pack("<i", rng.randrange(1, 4)))
    put(O + 0x1DDDC, struct.pack("<2i", rng.randrange(0, 400), rng.randrange(0, 400)))


returns = {
    0x021F5CD8: lambda rng: rng.randrange(-20, 300),
    0x021F5D20: lambda rng: rng.randrange(-20, 300),
    0x020B3F68: lambda rng: rng.randrange(0, 200),
}
