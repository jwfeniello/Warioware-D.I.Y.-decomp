import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2

OBJ = 0x30000000
CHILD = 0x30001000
SLOT = 0x30002000
VTABLE = 0x30003000
CHECK = 0x0200E2B8
UPDATE = 0x0200E300


def w32(put, a, v):
    put(a, struct.pack("<I", v & 0xFFFFFFFF))


def setup(run, rng, put):
    u = run.u
    put(OBJ, bytes(rng.getrandbits(8) for _ in range(0xE0)))
    put(CHILD, bytes(rng.getrandbits(8) for _ in range(0x80)))
    w32(put, OBJ, VTABLE)
    w32(put, CHILD, VTABLE)
    w32(put, VTABLE + 0x2C, CHECK)
    w32(put, VTABLE + 0x14, UPDATE)
    w32(put, SLOT, CHILD)
    b20 = rng.getrandbits(8)
    if rng.random() < 0.85:
        b20 |= 0x20
    if rng.random() < 0.7:
        b20 |= 0x08
    if rng.random() < 0.6:
        b20 &= ~0x80
    put(OBJ + 0x20, bytes([b20]))
    b40 = rng.getrandbits(8)
    if rng.random() < 0.7:
        b40 |= 1
    if rng.random() < 0.6:
        b40 &= ~2
    put(OBJ + 0x40, bytes([b40]))
    put(OBJ + 0xD4, bytes([rng.choice([0, 1])]))
    w32(put, OBJ + 0x6C, rng.choice([0, 0x02000100]))
    c20 = rng.getrandbits(8)
    if rng.random() < 0.7:
        c20 |= 0x08
    put(CHILD + 0x20, bytes([c20]))
    c40 = rng.getrandbits(8)
    if rng.random() < 0.7:
        c40 |= 1
    put(CHILD + 0x40, bytes([c40]))
    w32(put, CHILD + 0x6C, rng.choice([0, 0x02000100]))
    u.reg_write(UC_ARM_REG_R0, OBJ)
    u.reg_write(UC_ARM_REG_R1, rng.choice([0, 1, rng.randrange(1 << 32)]))
    u.reg_write(UC_ARM_REG_R2, rng.choice([0, 1, rng.randrange(1 << 32)]))


returns = {
    0x0200FFA0: lambda rng: 0 if rng.random() < 0.35 else 1,
    0x0200FFF4: lambda rng: SLOT,
    CHECK: lambda rng: rng.choice([0, 1]),
    UPDATE: lambda rng: rng.choice([0, 0, 1]),
    0x0200DF5C: lambda rng: rng.choice([0, 0, 1]),
}
