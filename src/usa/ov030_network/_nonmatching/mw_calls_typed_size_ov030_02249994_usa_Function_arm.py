import struct
from unicorn.arm_const import UC_ARM_REG_SP


def nz(rng, p):
    return 0 if rng.random() < p else rng.randrange(1, 1 << 32)


def setup(run, rng, put):
    sp = run.u.reg_read(UC_ARM_REG_SP)
    run.u.mem_write(sp + 4, struct.pack("<I", 0 if rng.random() < 0.3 else 0x30000000 + rng.randrange(0x1000)))
    put(0x022566BC, struct.pack("<III", nz(rng, 0.4), nz(rng, 0.4), nz(rng, 0.4)))
    put(0x02256698, struct.pack("<I", nz(rng, 0.4)))


returns = {
    0x02249588: lambda rng: 0 if rng.random() < 0.05 else 1,
    0x0224A620: lambda rng: 0 if rng.random() < 0.05 else 1,
    0x022464EC: lambda rng: 0 if rng.random() < 0.05 else 0x30100000,
    0x02245D44: lambda rng: 0 if rng.random() < 0.03 else 1,
    0x02245CAC: lambda rng: 0 if rng.random() < 0.03 else 1,
    0x02245CD0: lambda rng: 0 if rng.random() < 0.03 else 1,
    0x0224A708: lambda rng: rng.choice([0, 1, 20, 0x40, 0x41, 0x100, 0x80000000]),
}
