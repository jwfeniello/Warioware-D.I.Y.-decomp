import struct
from unicorn.arm_const import UC_ARM_REG_R2, UC_ARM_REG_SP

G = 0x022568B0  # state block; the second table at 0x022568c0 is G + 0x10
CALLBACK = 0x02095540  # a real function reading r0-r2, used as callback target
BUF = 0x30000000


def setup(run, rng, put):
    state = 2 if rng.random() < 0.9 else rng.choice([0, 1, 3, rng.randrange(1 << 32)])
    op = rng.choice(list(range(16)) + [2, 3, 4, 7, 8, 9, 10, 11, 12, 12, 13] + [rng.randrange(1 << 32)])
    words = [rng.randrange(1 << 32) for _ in range(0x14)]
    words[1] = state
    words[2] = op
    # Fields of the second table (G + 0x10): +4, +8, +0xc pointers, +0x10 callback.
    words[4 + 1] = BUF + 0x100
    words[4 + 2] = BUF + 0x200
    # G + 0x1c is shared with table field +0xc: a pointer for ops 2/4/13, a callback for op 7.
    words[7] = BUF + 0x300 if op in (2, 4, 13) or rng.random() < 0.3 else CALLBACK
    words[8] = CALLBACK  # table +0x10
    words[9] = CALLBACK  # G + 0x24
    words[0x10] = CALLBACK  # G + 0x40
    put(G, struct.pack("<20I", *words))
    data = [rng.randrange(1 << 32) for _ in range(0x100)]
    k = rng.randrange(0, 4)
    if rng.random() < 0.4:
        data[k] = 0
    put(BUF, struct.pack("<256I", *data))
    run.u.reg_write(UC_ARM_REG_R2, 0 if rng.random() < 0.8 else rng.randrange(1, 1 << 32))
    sp = run.u.reg_read(UC_ARM_REG_SP)
    run.u.mem_write(sp, struct.pack("<I", BUF + 4 * k))  # 5th argument: data pointer
