import struct
from unicorn.arm_const import UC_ARM_REG_R0

runs = {}


def setup(run, rng, put):
    conn, self_ = 0x30000000, 0x30010000
    run.u.reg_write(UC_ARM_REG_R0, conn)
    put(conn, bytes(0x10))
    put(conn + 0xc, struct.pack("<I", self_))
    put(self_ + 0x5ac, bytes([rng.choice([0, 1])]))
    put(self_ + 0x594, struct.pack("<i", rng.choice([64, 128, 0x41, 0x81, rng.randrange(0x34, 0x100)])))
    put(0x21cdb58, struct.pack("<I", 0x02001000))
    put(0x21cdb84, struct.pack("<I", 0x02001040))
    bufs = [0 if rng.random() < 0.08 else 0x30100000 + i * 0x10000 for i in range(3)]
    for b in bufs:
        if b:
            put(b, bytes(rng.getrandbits(8) for _ in range(0x800)))
    while len(runs) > 4:
        del runs[next(iter(runs))]
    runs[id(run.force_rng)] = bufs


def alloc(rng):
    bufs = runs[id(rng)]
    return bufs.pop(0) if bufs else 0


returns = {0x2001000: alloc}
