import struct
from unicorn.arm_const import UC_ARM_REG_SP

# The loop ends only when the queue hands back a null message. The receive
# call's output slot is the caller's [sp] in both builds; fill it here.
# Each run has its own force_rng, which maps back to that run.
runs = {}


def setup(run, rng, put):
    msgs = []
    for i in range(rng.randrange(0, 4)):
        m = 0x30000000 + i * 0x100
        owner = 0 if rng.random() < 0.3 else 0x30010000 + i * 0x100
        thread = 0 if rng.random() < 0.3 else 0x30020000 + i * 0x100
        put(m, struct.pack("<III", 0x02001000 + i * 0x40, owner, thread))
        if owner:
            put(owner, bytes(0x80))
        msgs.append(m)
    while len(runs) > 4:
        del runs[next(iter(runs))]
    runs[id(run.force_rng)] = (run, msgs)


def receive(rng):
    run, msgs = runs[id(rng)]
    m = msgs.pop(0) if msgs else 0
    sp = run.u.reg_read(UC_ARM_REG_SP)
    run.u.mem_write(sp, struct.pack("<I", m))
    return rng.getrandbits(32)


returns = {0x2093b50: receive}
