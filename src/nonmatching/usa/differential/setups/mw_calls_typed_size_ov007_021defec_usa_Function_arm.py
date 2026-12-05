import random
import struct
import sys
from unicorn.arm_const import UC_ARM_REG_R0

P = 0x30000000        # the scene object
VT = 0x30100000       # vtable area for the stack text objects
STUB = 0x30200000     # virtual method target (answered by the stub hook)
REC = 0x31000000      # record held at +0x11fb0

# The function makes ~720 stub calls in fixed 10 x 18 loops; give it room to finish.
sys.modules["differential"].STEPS = 400000

MODE = [0]


class Answers(random.Random):
    """Same seeded stream, but every word a stub writes into a stack buffer
    looks like 0x3010xxxx, so the stack objects' vtable pointers (filled by
    their constructor stubs) land in a table of real stub addresses."""

    def __init__(self, seed):
        super().__init__(seed)
        self.pos = 0

    def getrandbits(self, k):
        value = super().getrandbits(k)
        if k != 8:
            return value
        lane = self.pos & 3
        self.pos += 1
        if lane == 0:
            return value & 0xFC
        if lane == 2:
            return 0x10
        if lane == 3:
            return 0x30
        return value


def w32(put, address, value):
    put(address, struct.pack("<I", value & 0xFFFFFFFF))


def setup(run, rng, put):
    run.answers = Answers(run.seed ^ 0xC0FFEE)
    put(VT, struct.pack("<16384I", *([STUB] * 16384)))
    MODE[0] = rng.choice([0, 0, 1, 2])
    run.u.reg_write(UC_ARM_REG_R0, P)
    for i in range(10):
        row = P + 0xF360 + i * 12
        w32(put, row, rng.choice([-1, 0, 1, 2]))
        w32(put, row + 4, rng.randrange(8))
        w32(put, row + 8, rng.choice([-1, -1, rng.randrange(10)]))
    w32(put, P + 0x11C40, rng.randrange(4))
    w32(put, P + 0x11FB0, REC)
    put(REC + 0x100, bytes([rng.randrange(256), rng.choice([0xFF, rng.randrange(256)])]))


def _found(rng):
    if MODE[0] == 1:
        return 0
    if MODE[0] == 2:
        return 0 if rng.random() < 0.9 else 1
    return 0 if rng.random() < 0.2 else 1


returns = {0x0202BDDC: _found}
