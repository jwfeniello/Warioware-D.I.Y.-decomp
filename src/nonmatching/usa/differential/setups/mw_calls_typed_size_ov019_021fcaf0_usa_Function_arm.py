import struct
from unicorn.arm_const import UC_ARM_REG_R0


def setup(run, rng, put):
    self_ = 0x30000000
    run.u.reg_write(UC_ARM_REG_R0, self_)
    vt = 0x31000000
    put(self_ + 0x7BC8, struct.pack("<I", vt))
    put(vt + 0x48, struct.pack("<I", 0x0200B9D8))
    put(self_ + 0x2B74C, bytes([rng.randrange(256)]))
    put(0x021CB850, struct.pack("<I", 0x32000000 + rng.randrange(0, 0x1000, 4)))


returns = {
    0x020313B4: lambda rng: rng.choice([0, 1, 3, 8, 15]),
    0x02031618: lambda rng: rng.randrange(15),
    0x02030A34: lambda rng: rng.choice([0, 1]),
}
