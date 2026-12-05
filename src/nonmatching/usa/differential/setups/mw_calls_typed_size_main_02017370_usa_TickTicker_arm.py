import struct
from unicorn.arm_const import UC_ARM_REG_R0

SELF = 0x02300000
TEXT = 0x02301000

# 0x020011ec returns the byte length of the next character; keep it inside the
# 32-byte character buffer.
returns = {0x020011EC: lambda rng: rng.choice([1, 1, 2, 3])}


def setup(run, rng, put):
    data = bytearray(rng.getrandbits(8) for _ in range(0x60))
    struct.pack_into("<I", data, 0x40, rng.choice([TEXT, TEXT, TEXT, 0]))
    struct.pack_into("<i", data, 0x48, rng.choice([-1, -3, 0, 2, 5, 5, 5]))
    struct.pack_into("<i", data, 0x34, rng.randrange(0x1c0, 0x220))
    put(SELF, data)
    text = bytearray(rng.choice([0x41, 0x1a, 0x1a, 0x42, 0]) for _ in range(0x20))
    put(TEXT, text)
    run.u.reg_write(UC_ARM_REG_R0, SELF)
