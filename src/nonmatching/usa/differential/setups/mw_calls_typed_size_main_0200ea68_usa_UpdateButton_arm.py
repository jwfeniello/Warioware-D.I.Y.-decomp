import struct
from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
                               UC_ARM_REG_R3, UC_ARM_REG_SP)

OBJ = 0x30000000
OWNER = 0x30001000
VTABLE = 0x30002000
FUNCS = [0x0200E2B8, 0x0200E300, 0x0200E340, 0x0200E380]


def w32(put, a, v):
    put(a, struct.pack("<I", v & 0xFFFFFFFF))


def setup(run, rng, put):
    u = run.u
    put(OBJ, bytes(rng.getrandbits(8) for _ in range(0xA8)))
    w32(put, OBJ + 0x58, OWNER)
    for off in (0x64, 0x6C, 0x74, 0x7C, 0x84, 0x8C, 0x94, 0x9C):
        if rng.random() < 0.2:
            w32(put, OBJ + off, 0)
            continue
        if rng.random() < 0.3:
            slot = rng.randrange(4) * 4
            w32(put, OBJ + off, slot)
            w32(put, OBJ + off + 4, (rng.randrange(4) * 4 << 1) | 1)
        else:
            w32(put, OBJ + off, rng.choice(FUNCS))
            w32(put, OBJ + off + 4, rng.randrange(4) * 4 << 1)
    for k in range(4):
        w32(put, OWNER + k * 4, VTABLE)
    for k, f in enumerate(FUNCS):
        w32(put, VTABLE + k * 4, f)
    u.reg_write(UC_ARM_REG_R0, OBJ)
    u.reg_write(UC_ARM_REG_R1, rng.choice([0, 1, 1, 1]))
    u.reg_write(UC_ARM_REG_R2, rng.choice([0, 1, rng.randrange(1 << 32)]))
    u.reg_write(UC_ARM_REG_R3, rng.choice([0, 1]))
    sp = u.reg_read(UC_ARM_REG_SP)
    u.mem_write(sp, struct.pack("<III", rng.choice([0, 1]), rng.choice([0, 1]),
                                rng.choice([0, 0, 1])))
    count = rng.choice([0, 1, 2, rng.randrange(64)])
    put(OBJ + 0x1F, bytes([(rng.getrandbits(2) << 6) | count]))
