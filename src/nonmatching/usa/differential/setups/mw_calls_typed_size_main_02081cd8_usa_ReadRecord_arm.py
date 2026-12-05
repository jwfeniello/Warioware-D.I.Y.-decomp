import struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_SP

# The header reader writes the available byte count through its first
# argument, the caller's [sp] in both builds; the stub fills it here.
runs = {}


def setup(run, rng, put):
    conn, self_, hdr = 0x30000000, 0x30010000, 0x30020000
    run.u.reg_write(UC_ARM_REG_R0, conn)
    put(conn, bytes(0x10))
    put(conn + 0xc, struct.pack("<I", self_))
    put(self_ + 0x454, bytes([rng.choice([0, 1, 1]), rng.choice([0, 0, 3])]))
    put(0x21cdb58, struct.pack("<I", 0x02001000))
    put(0x21cdb84, struct.pack("<I", 0x02001040))
    first = rng.choice([0x80, 0x80, 0x16, 0x17, 0x15])
    put(hdr, bytes([first, rng.randrange(256), 3, rng.choice([0, 0x10, 0x48, 0x60]), rng.randrange(256)]))
    put(0x30030000, bytes([rng.choice([1, 1, 2])]) + bytes(0x40))
    counts = [rng.choice([1, 3]) for _ in range(rng.randrange(0, 3))]
    counts.append(0 if rng.random() < 0.1 else rng.choice([5, 8, 100]))
    while len(runs) > 4:
        del runs[next(iter(runs))]
    runs[id(run.force_rng)] = (run, counts)


def header(rng):
    run, counts = runs[id(rng)]
    n = counts.pop(0) if counts else 5
    run.u.mem_write(run.u.reg_read(UC_ARM_REG_SP), struct.pack("<I", n))
    return 0x30020000


returns = {
    0x207e2d4: header,
    0x2001000: lambda rng: 0 if rng.random() < 0.1 else 0x30030000,
    0x20819c0: lambda rng: rng.choice([0, 0, 1]),
}
