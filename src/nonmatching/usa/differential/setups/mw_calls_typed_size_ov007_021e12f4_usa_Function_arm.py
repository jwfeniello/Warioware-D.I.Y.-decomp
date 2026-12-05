import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

S, W, P = 0x30000000, 0x30100000, 0x30200000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, S)
    run.u.reg_write(UC_ARM_REG_R1, W)
    src = rng.randrange(0, 16)
    cur = rng.choice([-1, src, src + 1, rng.randrange(0, 18), rng.randrange(0, 18), rng.randrange(0, 18)])
    top = rng.randrange(0, 16)
    put(S + 0x11940, struct.pack("<7i", top, *[rng.randrange(0, 22) for _ in range(6)]))
    put(S + 0x1195C, struct.pack("<ii", src, cur))
    put(S + 0x11C40, struct.pack("<i", rng.randrange(0, 18)))
    put(S + 0x11FB0, struct.pack("<I", P))


returns = {0x021E2BE8: lambda rng: rng.choice([0, 1, rng.randrange(1 << 32)])}
