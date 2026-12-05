import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1


def setup(run, rng, put):
    src, dst = 0x30000000, 0x30102000
    run.u.reg_write(UC_ARM_REG_R0, src)
    run.u.reg_write(UC_ARM_REG_R1, dst)
    ext = rng.random() < 0.6
    size = rng.randrange(0, 120)
    typ = (0x11 if ext else 0x10) if rng.random() < 0.9 else rng.randrange(256)
    data = bytearray(struct.pack("<I", (size << 8) | typ))
    for _ in range(40):
        data.append(rng.randrange(256))
        for _ in range(8):
            if ext:
                k = rng.random()
                if k < 0.5:
                    b0 = rng.randrange(0x20, 0x100)
                    data += bytes([b0, rng.randrange(256)])
                elif k < 0.8:
                    data += bytes([rng.randrange(0, 0x10), rng.randrange(256), rng.randrange(256)])
                else:
                    data += bytes([0x10, rng.randrange(0, 2), rng.randrange(256), rng.randrange(256)])
            else:
                data += bytes(rng.randrange(256) for _ in range(2))
    put(src, bytes(data))
    put(dst - 0x1000, bytes(rng.randrange(256) for _ in range(0x1000)))
    put(dst, bytes(0x2000))
