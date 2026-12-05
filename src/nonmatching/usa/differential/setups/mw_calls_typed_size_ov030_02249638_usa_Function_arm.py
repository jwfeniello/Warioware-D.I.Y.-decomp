import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2

CONN = 0x30000000
REQ = 0x30001000
CALLBACK = 0x30005000
FREE = 0x30006000


def setup(run, rng, put):
    u = run.u
    u.reg_write(UC_ARM_REG_R0, rng.choice([0, 0, 0, 0, 6, 8, rng.randrange(10)]))
    u.reg_write(UC_ARM_REG_R1, CONN)
    u.reg_write(UC_ARM_REG_R2, REQ)
    req = bytearray(rng.randrange(256) for _ in range(0x40))
    struct.pack_into("<I", req, 4, rng.choice([1, 2, 3, 1, 2, 3, 0, rng.randrange(8)]))
    struct.pack_into("<I", req, 8, rng.choice([0, CALLBACK, CALLBACK]))
    struct.pack_into("<I", req, 0xC, rng.choice([0, 1]))
    for off in (0x10, 0x18, 0x1C, 0x20):
        struct.pack_into("<I", req, off, rng.choice([0, 0x30002000 + off]))
    put(REQ, req)
    put(CALLBACK, bytes(16))
    put(FREE, bytes(16))
    put(0x022566B4, struct.pack("<I", FREE))


returns = {
    0x02246EBC: lambda rng: 3 if rng.random() < 0.85 else rng.choice([0, 1]),
    0x0224A74C: lambda rng: rng.choice([0x12E, 0x12E, 200, 200, 0, -1, 404, rng.randrange(8)]),
    0x02246FC0: lambda rng: rng.choice([-1, 0, 4, 8, 8, 8, 13, rng.randrange(32)]),
    0x0224A714: lambda rng: rng.choice([0, 0, 1]),
    0x022490C4: lambda rng: rng.randrange(4),
    0x0224A2AC: lambda rng: rng.choice([0, 1]),
    0x0224A32C: lambda rng: rng.choice([0, 1]),
    0x0224A300: lambda rng: rng.choice([0, 1]),
}
