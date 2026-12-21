import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2

ARR = 0x30000000
COMP = 0x30001000
LESS = 0x0200E2B8


def setup(run, rng, put):
    u = run.u
    n = rng.choice([0, 1, 2, 3, rng.randrange(4, 9)])
    put(ARR, bytes(rng.getrandbits(8) for _ in range(0x40)))
    put(COMP, struct.pack("<I", LESS))
    u.reg_write(UC_ARM_REG_R0, ARR)
    u.reg_write(UC_ARM_REG_R1, ARR + 4 * n)
    u.reg_write(UC_ARM_REG_R2, COMP)


returns = {
    LESS: lambda rng: 0 if rng.random() < 0.5 else 1,
}
