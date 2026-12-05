import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_SP

STATE = 0x30000000
RATE = 0x30000100
LEFT = 0x30001000
RIGHT = 0x30002000


def setup(run, rng, put):
    u = run.u
    half = rng.choice([rng.randrange(0, 0x100), rng.randrange(0x80, 0x200)])
    u.reg_write(UC_ARM_REG_R0, LEFT)
    u.reg_write(UC_ARM_REG_R1, RIGHT)
    u.reg_write(UC_ARM_REG_R2, half * 2 + rng.randrange(2))
    u.reg_write(UC_ARM_REG_R3, 0 if rng.random() < 0.9 else 1)
    sp = u.reg_read(UC_ARM_REG_SP)
    u.mem_write(sp, struct.pack("<I", STATE if rng.random() < 0.95 else 0))
    rate = rng.choice([0, rng.randrange(1, 2000)])
    put(RATE, struct.pack("<I", rate))
    has_rate = rng.random() < 0.7
    put(STATE + 0xC, struct.pack("<I", RATE if has_rate else 0))
    # the divide stub result decides the period; pick positions near the edges
    period = 15
    pos = rng.choice([period - 2, 2 * period - 2, rng.randrange(0, 40), rng.randrange(1 << 32)])
    put(STATE, struct.pack("<I", pos & 0xFFFFFFFF))
    put(STATE + 4, bytes([rng.randrange(256)]))
    put(LEFT, bytes(rng.getrandbits(8) for _ in range(0x400)))
    put(RIGHT, bytes(rng.getrandbits(8) for _ in range(0x400)))


returns = {
    0x020B4174: lambda rng: rng.choice([14, rng.randrange(0, 40)]),
}
