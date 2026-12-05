import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3

BASE = 0x30000000
NODE = 0x30080000
NODES = 0x30090000


def setup(run, rng, put):
    idx = rng.randrange(3)
    run.u.reg_write(UC_ARM_REG_R0, idx)
    run.u.reg_write(UC_ARM_REG_R1, rng.choice([1, 4, 7, 16, 40, 100, rng.randrange(0x400)]))
    run.u.reg_write(UC_ARM_REG_R2, rng.choice([0, 0, 1, rng.randrange(1 << 32)]))
    run.u.reg_write(UC_ARM_REG_R3, 0x300A0000)
    put(0x02255810, struct.pack("<I", BASE))
    mgr = BASE + idx * 0x1A0
    head, tail = mgr + 0x180, mgr + 0x18C
    n = rng.randrange(5)
    chain = [head] + [NODES + 0x10 * i for i in range(n)] + [tail]
    pos = 0
    offs = []
    for i in range(len(chain)):
        if i == len(chain) - 1:
            off, size = rng.choice([pos + rng.randrange(40), 0x100]), 0
        elif i == 0:
            off, size = 0, rng.randrange(8)
        else:
            off, size = pos + rng.randrange(12), rng.randrange(1, 20)
        offs.append((off, size))
        pos = off + size
    for i, addr in enumerate(chain):
        prev = chain[i - 1] if i > 0 else rng.randrange(1 << 32)
        nxt = chain[i + 1] if i + 1 < len(chain) else rng.randrange(1 << 32)
        put(addr, struct.pack("<IIHH", prev, nxt, offs[i][0] & 0xFFFF, offs[i][1] & 0xFFFF))
    put(NODE, bytes(rng.randrange(256) for _ in range(12)))


returns = {0x02242908: lambda rng: NODE}
