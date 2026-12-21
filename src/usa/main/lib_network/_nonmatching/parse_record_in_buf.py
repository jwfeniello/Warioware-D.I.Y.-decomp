import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    self_, rec = 0x30000000, 0x30010000
    run.u.reg_write(UC_ARM_REG_R0, self_)
    run.u.reg_write(UC_ARM_REG_R1, rec)
    put(0x21cdb84, struct.pack("<I", 0x02001000))
    put(self_, bytes(rng.getrandbits(8) for _ in range(0x900)))
    put(self_ + 0x455, bytes([rng.choice([0, 0, 1, 7, 8, 9, 4])]))
    put(self_ + 0x454, bytes([rng.choice([0, 1])]))
    put(self_ + 0x1d4, struct.pack("<I", rng.choice([0, 0x1234])))
    typ = rng.choice([0x14, 0x15, 0x16, 0x16, 0x16, 0x17, 0x13, 0x18])
    body = bytearray()
    if typ == 0x16:
        for _ in range(rng.randrange(1, 5)):
            t = rng.choice([1, 2, 0xb, 0xd, 0xe, 0x10, 0x14, 0, 3, 0x20])
            n = rng.randrange(0, 12)
            body += bytes([t, 0, 0, n]) + bytes(rng.getrandbits(8) for _ in range(n))
    elif typ == 0x15:
        body += bytes([rng.choice([1, 2]), rng.randrange(256)])
        if rng.random() < 0.5:
            body += bytes(8)
    else:
        body += bytes(rng.getrandbits(8) for _ in range(rng.randrange(1, 16)))
    put(rec, bytes([typ, 3, 1, len(body) >> 8, len(body) & 0xFF]) + bytes(body) + bytes(32))


returns = {
    0x208158c: lambda rng: rng.choice([5, 9, 13, 21, rng.randrange(5, 40)]),
}
