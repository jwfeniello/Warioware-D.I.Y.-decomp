import struct
from unicorn.arm_const import UC_ARM_REG_R0

TEXT = 0x30020000
FONTOBJ = 0x30021000
INFO = 0x30021100
DECODER = 0x30030000


def setup(run, rng, put):
    self = run.u.reg_read(UC_ARM_REG_R0)
    put(self + 0x1DE28, struct.pack("<i", rng.choice([0, 1, 2, 3])))
    put(self + 0x250C, struct.pack("<II", FONTOBJ, DECODER | rng.choice([0, 0, 1])))
    put(FONTOBJ + 8, struct.pack("<I", INFO))
    put(INFO, bytes([rng.randrange(1, 17), rng.randrange(1, 17)]))
    text = []
    for _ in range(256):
        c = rng.random()
        if c < 0.15:
            text.append(0x0A)
        elif c < 0.3:
            text.append(0x20)
        elif c < 0.45:
            text += [0xE3, 0x80, rng.choice([0x80, 0x81])]
        else:
            text.append(rng.randrange(256))
    put(TEXT, bytes(text))


returns = {
    0x0200C3CC: lambda rng: TEXT + rng.randrange(8),
    0x0208A018: lambda rng: rng.choice([0xFFFF, 5, 6, rng.randrange(0x10000)]),
    0x021F1290: lambda rng: rng.choice([0, 0x30022000 + rng.randrange(64)]),
}
