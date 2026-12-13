import struct
from unicorn.arm_const import UC_ARM_REG_R0

P = 0x30000000        # the scene object
VT = 0x30100000       # vtable of the scene object ([-3] = virtual base offset)
VT2 = 0x30110000      # vtable of the embedded object at +0x38
STUB = 0x30200000     # virtual method target (answered by the stub hook)
SLOTS = 0x30300000    # table addressed by 021a2c50
COUNTER = 0x30400000  # record held in 021a2c4c


def w32(put, address, value):
    put(address, struct.pack("<I", value & 0xFFFFFFFF))


def w16(put, address, value):
    put(address, struct.pack("<H", value & 0xFFFF))


def flag(rng, mask, p=0.25):
    return mask if rng.random() < p else 0


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, P)
    put(VT - 0x10, struct.pack("<4I", 0, 0x200, 0, 0))
    w32(put, P, VT)
    w32(put, P + 0x38, VT2)
    put(VT2, struct.pack("<4I", STUB, STUB, STUB, STUB))
    w32(put, P + 0x200 + 0x18, rng.getrandbits(32))
    w32(put, P + 0x200 + 0x1C, rng.randrange(0x8000))

    mode = rng.choice([0, 1, 2, 3, 3, 3])
    w16(put, P + 0x26C2, mode)
    put(0x021A2B3C + 5, [rng.choice([0, 2, 2, 0xFF])])
    w32(put, 0x021A2C24, rng.choice([0, 1, 3]))
    w32(put, 0x021A2C48, rng.choice([0, 1, 2, 3, 4, 4]))
    w32(put, 0x021A2C40, rng.choice([0, 1, 2]))
    put(P + 0x58, [flag(rng, 0x80, 0.15)])
    put(P + 0x3094, [flag(rng, 0x80, 0.15)])
    put(P + 0x4B8D, [flag(rng, 0x40, 0.15)])
    put(P + 0x21CF4, [flag(rng, 0x80, 0.1)])
    put(P + 0x21CF5, [flag(rng, 0x40, 0.1)])
    put(P + 0x21C2D, [flag(rng, 0x40, 0.1)])
    put(P + 0x21DBC, [flag(rng, 8, 0.1)])

    # buttons
    put(0x020C975C + 0x78, [rng.choice([0, 1, 1, 1])])
    w32(put, 0x020C975C, rng.choice([0, 0x4C2, 2, 0x40, rng.getrandbits(12)]))
    w32(put, 0x020C975C + 8, rng.choice([0, 1, 0x10, 0x20, 0x800, 0x40, 0x400, 0x80, 2,
                                         rng.getrandbits(12)]))
    put(P + 0x2B768, [rng.randrange(-2, 15) & 0xFF, rng.choice([0, 0, 1, 0xFF, 3, 0xFD])])
    w32(put, P + 0x2B74C, rng.randrange(-1, 18))
    w32(put, P + 0x2B764, rng.choice([0, 0x9000, 0xA000, 0x1D000, 0x1E000, rng.randrange(0x20000)]))
    w32(put, P + 0x2B758, rng.choice([0, 0x30500000]))
    w32(put, P + 0x2B744, rng.randrange(5))
    w32(put, P + 0x2B754, rng.choice([-1, -1, -1, 0]))
    w32(put, P + 0x2B774, rng.choice([0, 0, 1, 2]))
    w32(put, P + 0x2B740, rng.choice([1, 1, 1, 0]))
    put(P + 0x2BE64, [rng.choice([1, 1, 1, 0])])
    w32(put, P + 0x2BE58, rng.choice([0x20, 0, 0, -4, -8, -12, -16, -20, -3,
                                      rng.randrange(-20, 32), rng.randrange(0, 32)]))
    put(P + 0x2BE68, [rng.choice([0, 1])])
    put(0x020C0B57, [rng.choice([0, 1])])
    w32(put, P + 0x22C00, rng.choice([0, 0, 1]))
    put(0x0219F010 + 0xD0, [rng.choice([0, 1, 1])])
    put(P + 0x2CFB0, [rng.randrange(-1, 4) & 0xFF])
    put(P + 0x2CF54, [flag(rng, 4, 0.5)])
    put(P + 0x2CF4C, [rng.choice([0, 1])])
    w32(put, 0x021A2C50, SLOTS)
    w32(put, 0x021A2BAC, rng.randrange(2))
    put(SLOTS, bytes(rng.choice([0xFF, 0xFF, 0, 1, 2, 3]) for _ in range(0x400)))
    w32(put, 0x021A2C4C, rng.choice([0, COUNTER]))
    w32(put, COUNTER + 4, rng.choice([0, 0x34BBF, 0x34BC0, rng.getrandbits(32)]))
    w32(put, 0x020C0B60, rng.choice([-1, 0, 1]))
    a, b = rng.randrange(4), rng.randrange(4)
    put(0x30600000, struct.pack('<4H', a, b, rng.choice([a, a, a ^ 1]), rng.choice([b, b, b ^ 1])))


returns = {
    0x02018490: lambda rng: 0 if rng.random() < 0.3 else rng.randrange(0x2B, 0x2F),
    0x02005950: lambda rng: 0x30600000 + rng.randrange(2) * 4,
}
