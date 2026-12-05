import struct
from unicorn.arm_const import UC_ARM_REG_R0

ENTRY = 0x30100000

def setup(run, rng, put):
    self = 0x30000000
    run.u.reg_write(UC_ARM_REG_R0, self)
    # Five entries returned by 021eb42c and five stored ones, sharing small keys.
    for k in range(5):
        put(ENTRY + k * 0x10, bytes([rng.randrange(2), rng.randrange(2)]) + struct.pack("<H", rng.randrange(3)))
        put(self + 0x2DC84 + k * 0x30, bytes([rng.randrange(2), rng.randrange(2)]) + struct.pack("<H", rng.randrange(3)))

_n = [0]
def _entry(rng):
    return ENTRY + rng.randrange(5) * 0x10

returns = {
    0x021EB42C: _entry,
    0x021EB548: lambda rng: rng.choice([0, 1, 1, 1]),
    0x021EB9D4: lambda rng: rng.choice([0, 0, 1]),
}
