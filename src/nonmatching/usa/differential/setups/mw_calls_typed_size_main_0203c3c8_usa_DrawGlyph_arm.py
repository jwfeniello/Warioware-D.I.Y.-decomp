import struct
from unicorn.arm_const import UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_SP

DEC = 0x31000000
TABLE = 0x31001000
NEXT = 0x31002000
INFO = 0x31003000
TEXTVAR = 0x31004000
TEXT = 0x31005000
CHAR = 0x31006000


def setup(run, rng, put):
    u = run.u
    u.reg_write(UC_ARM_REG_R2, rng.choice([0, 0, 1, rng.getrandbits(32)]))
    u.reg_write(UC_ARM_REG_R3, rng.choice([0, 1, rng.getrandbits(32)]))
    sp = u.reg_read(UC_ARM_REG_SP)
    u.mem_write(sp + 4, struct.pack("<II", DEC, TEXTVAR))
    u.mem_write(sp + 12, struct.pack("<I", rng.choice([0, 1, 0x100, rng.getrandbits(32)])))
    put(DEC, struct.pack("<II", TABLE, NEXT))
    put(NEXT, b"\x1e\xff\x2f\xe1")
    put(TABLE + 8, struct.pack("<I", INFO))
    w, h = rng.randrange(0, 10), rng.randrange(0, 12)
    put(INFO, struct.pack("<BBH", w, h, rng.randrange(1, 6)))
    put(INFO + 8, bytes(rng.getrandbits(8) for _ in range(64)))
    prefix = bytes(rng.choice([0x0D, 0x0A]) for _ in range(rng.randrange(4)))
    put(TEXT, prefix + bytes([rng.randrange(0x20, 0x80)]) + b"\0")
    put(TEXTVAR, struct.pack("<I", TEXT))
    put(CHAR, bytes(rng.getrandbits(8) for _ in range(8)))


returns = {
    0x0208A018: lambda rng: 0xFFFF if rng.random() < 0.15 else rng.randrange(4),
    0x0208A060: lambda rng: CHAR,
}
