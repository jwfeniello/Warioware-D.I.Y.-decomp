import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    param = 0x30000000
    run.u.reg_write(UC_ARM_REG_R0, param)
    data = bytearray(rng.randrange(256) for _ in range(0x80))
    count = rng.choice([0, 1, 2, 3, 4, 6])
    struct.pack_into("<H", data, 0xE, count)
    for i in range(count):
        bss = 0x30010000 + i * 0x100
        struct.pack_into("<I", data, 0x10 + i * 4, bss)
        b = bytearray(rng.randrange(256) for _ in range(0x40))
        if rng.random() < 0.15:
            b[0xC] = 0
        struct.pack_into("<H", b, 0x3C, 0 if rng.random() < 0.85 else rng.randrange(1, 65536))
        put(bss, b)
    put(param, data)


returns = {
    0x020A8D1C: lambda rng: 0 if rng.random() < 0.08 else rng.randrange(1, 256),
}
