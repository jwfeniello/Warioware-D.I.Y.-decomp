import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    if rng.random() < 0.1:
        return
    base = 0x30000000 + rng.randrange(0, 0x4000) * 4
    run.u.reg_write(UC_ARM_REG_R0, base)
    data = bytearray(rng.randrange(256) for _ in range(0x3200))
    # flag bytes: mostly 0/1 so both sides of each check run
    for off in (0x31a9, 0x3113, 0x3114, 0x3116, 0x3117, 0x312d, 0x3140, 0x3148,
                0x3149, 0x314b, 0xfc3, 0x314c, 0x314d, 0x315c, 0x315d, 0x316c,
                0x317c, 0x317e, 0xfec, 0xf8e, 0xfc5, 0xfc1, 0xfdd, 0xfc6,
                0xfee, 0xfea, 3):
        data[off] = rng.choice((0, 0, 1, rng.randrange(256)))
    data[0x3180:0x3184] = struct.pack("<I", rng.randrange(15))
    for off in (0xf84, 0x78, 0x31c0, 0xff0):
        if rng.random() < 0.4:
            data[off:off + 4] = b"\0\0\0\0"
    put(base, bytes(data))
