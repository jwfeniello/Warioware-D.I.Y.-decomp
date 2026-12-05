import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    self_, p = 0x30000000, 0x31000000
    run.u.reg_write(UC_ARM_REG_R0, self_)
    run.u.reg_write(UC_ARM_REG_R1, p)
    cur = rng.randrange(15)
    put(self_ + 0x2B768, struct.pack("<i", cur))
    order = list(range(15))
    rng.shuffle(order)
    put(self_ + 0x2B74D, bytes(order))
    flags = rng.randrange(256)
    if rng.random() < 0.85:
        flags |= 0x40
    else:
        flags &= ~0x40
    put(p + 0x21, bytes([flags]))
    put(p + 0xBC, bytes([cur if rng.random() < 0.85 else rng.randrange(256)]))
    put(0x32000000, struct.pack("<HH", rng.randrange(0, 256), rng.randrange(0, 192)))
    # Entry positions: small values so the sort sees varied orderings.
    for i in range(15):
        e = self_ + 0x21828 + i * 0x170
        put(e + 0x14, struct.pack("<h", rng.randrange(-40, 200)))
        put(e + 0x38, struct.pack("<h", rng.randrange(-20, 20)))


returns = {
    0x02005950: lambda rng: 0x32000000,
    0x022063DC: lambda rng: 0 if rng.random() < 0.85 else 1,
    0x020313B4: lambda rng: rng.choice([1, 2, 3, 4, 5, 8, 12, 15, rng.randrange(16)]),
}
