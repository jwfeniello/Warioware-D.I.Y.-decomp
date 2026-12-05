import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

S, TOUCH = 0x30000000, 0x30100000


def setup(run, rng, put):
    i = rng.randrange(4)
    run.u.reg_write(UC_ARM_REG_R0, S)
    run.u.reg_write(UC_ARM_REG_R1, i)
    e = [rng.randrange(-50, 200) for _ in range(21)]
    e[0] = rng.choice([0, 1, 2, 2, 2, 3, rng.randrange(8)])
    e[1] = rng.randrange(0, 120)
    e[4] = rng.randrange(0, 400)
    e[5] = rng.choice([rng.randrange(0x10000), 0xfc00 + rng.randrange(0x400)])
    e[6] = rng.randrange(0, 40)
    e[13] = rng.randrange(0, 60)
    e[14] = rng.randrange(0, 60)
    e[15] = rng.randrange(0, 160)
    e[16] = rng.randrange(0, 60)
    e[17] = rng.choice([0, 1, 2, 3, 4, 5, 6, 6, 6, 5, rng.randrange(10)])
    e[20] = rng.choice([0, 0, 1, 1, 2, 3])
    put(S + 0x1496C + i * 0x54, struct.pack("<21i", *e))
    put(S + 0x14B64, struct.pack("<i", rng.choice([0, 1, 1])))
    put(S + 0x14958, struct.pack("<i", rng.choice([0, 0x1000, 0xd2000, 0xd2001])))
    put(S + 0x14B84, struct.pack("<ii", rng.randrange(1000), rng.randrange(1000)))
    put(S + 0x15090, struct.pack("<5i", *[rng.randrange(16) for _ in range(5)]))
    px, py = rng.randrange(-100, 100), rng.randrange(-100, 100)
    ox, oy = rng.randrange(-20, 20), rng.randrange(-20, 20)
    put(S + 0x2890 + i * 0x170, struct.pack("<hh", px, py))
    put(S + 0x287C + i * 0x170 + 0x38, struct.pack("<hh", ox, oy))
    span = rng.choice([8, 16, 30, 60])
    tx = (px + ox + rng.randrange(-span, span + 1)) & 0xFFFF
    ty = (py + oy + rng.randrange(-span, span + 1)) & 0xFFFF
    put(TOUCH, struct.pack("<HH", tx, ty))


returns = {
    0x20059D8: lambda r: 0 if r.random() < 0.15 else 1,
    0x20059B4: lambda r: TOUCH,
}
