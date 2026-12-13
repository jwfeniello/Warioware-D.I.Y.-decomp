import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2

CTX, ST, P, Q, BASE = 0x30000000, 0x30001000, 0x30002000, 0x30003000, 0x30004000


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, CTX)
    run.u.reg_write(UC_ARM_REG_R1, ST)
    stop = rng.choice([Q + 4, Q + 4, Q + 4, P])
    run.u.reg_write(UC_ARM_REG_R2, stop)
    put(CTX + 4, struct.pack("<I", rng.choice([0x02400000, rng.getrandbits(32)])))
    put(CTX + 0x18, struct.pack("<I", BASE))
    put(CTX + 0x1C, struct.pack("<32I", *[rng.choice([0, 1, rng.getrandbits(32)]) for _ in range(32)]))
    put(ST + 4, struct.pack("<II", rng.choice([0, 1]), rng.choice([P, P, P, P, 0])))
    op = rng.randrange(0x14) | rng.choice([0, 0x20, 0x40, 0x60])
    if rng.random() < 0.1:
        op |= 0x80
    put(P, bytes([op]) + bytes(rng.randrange(256) for _ in range(15)))
    put(Q, struct.pack("<I", 0x02400000 + 4 * rng.randrange(0x100)) + bytes([rng.choice([0x0C, 0x0F, 0x2F])]))
    put(BASE, bytes(rng.choice([0, 0, 1, rng.randrange(256)]) for _ in range(256)))


returns = {
    0x20B497C: lambda r: Q,
    0x20B4A08: lambda r: Q,
}
