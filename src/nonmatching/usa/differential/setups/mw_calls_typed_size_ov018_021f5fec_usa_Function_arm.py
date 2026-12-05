import struct
from unicorn.arm_const import UC_ARM_REG_R0

S = 0x30000000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, S)
    put(0x021A2B75, bytes([rng.choice([0, 0, 1])]))
    put(S + 0x1C5D0, bytes([rng.choice([0, 1, 1])]))
    put(S + 0x1C5D2, bytes([rng.choice([0, 1, 1])]))
    for i in range(5):
        put(S + 0x1C620 + i * 0xC0, bytes(rng.choice([0, 0, rng.randrange(1, 40)]) for _ in range(0xB)))


returns = {
    0x21F78A0: lambda r: r.choice([-1, r.randrange(0, 10), r.randrange(0x100000000)]),
}
