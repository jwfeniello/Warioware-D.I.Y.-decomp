import struct
from unicorn.arm_const import UC_ARM_REG_R2


def setup(run, rng, put):
    buf = 0x30000000
    run.u.reg_write(UC_ARM_REG_R2, buf)
    ln = rng.randrange(0x400)
    put(buf, struct.pack("<III", 0x30010000, ln + rng.choice([0, 0x100, 0x900, 0x2000]), ln))


returns = {
    0x20500e8: lambda rng: rng.choice([-1, 0, rng.randrange(1, 0x200), rng.randrange(1, 0x200), rng.randrange(1, 0x200), 0x18000]),
    0x20501f4: lambda rng: rng.choice([-6, -26, -76, rng.randrange(-100, 100)]),
    0x2051214: lambda rng: 0 if rng.random() < 0.1 else 0x30010000,
}
