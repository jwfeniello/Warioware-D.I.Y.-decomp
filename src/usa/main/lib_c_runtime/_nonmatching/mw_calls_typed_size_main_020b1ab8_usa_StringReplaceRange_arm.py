import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_SP


def setup(run, rng, put):
    s, data, src = 0x30000000, 0x30001000, 0x30002000
    run.u.reg_write(UC_ARM_REG_R0, s)
    if rng.random() < 0.5:
        size = rng.randrange(0, 11)
        put(s, bytes([size << 1]) + bytes(rng.randrange(256) for _ in range(11)))
        base = s + 1
    else:
        size = rng.randrange(0, 60)
        cap = rng.choice([16, 32, 48, 64, 80])
        put(s, struct.pack("<III", (cap << 1) | 1, size, data))
        base = data
    put(data, bytes(rng.randrange(256) for _ in range(256)))
    put(src, bytes(rng.randrange(256) for _ in range(256)))
    pos = rng.randrange(0, size + 1) if rng.random() < 0.9 else rng.randrange(0, size + 5)
    n1 = rng.choice([0, 1, 3, rng.randrange(0, 20), 0xFFFFFFFF])
    if rng.random() < 0.3:
        first = base + rng.randrange(0, size + 1)
    else:
        first = src + rng.randrange(0, 32)
    ln = rng.choice([0, 1, 2, rng.randrange(0, 40)])
    last = first + ln
    if rng.random() < 0.05:
        last = (first + 0x80000000) & 0xFFFFFFFF
    run.u.reg_write(UC_ARM_REG_R1, pos)
    run.u.reg_write(UC_ARM_REG_R2, n1)
    run.u.reg_write(UC_ARM_REG_R3, first)
    sp = run.u.reg_read(UC_ARM_REG_SP)
    run.u.mem_write(sp, struct.pack("<I", last))
