import struct
from unicorn import UC_HOOK_BLOCK, UC_HOOK_MEM_READ
from unicorn.arm_const import UC_ARM_REG_R2, UC_ARM_REG_R3

SP0 = 0x0F800000 - 0x400


def setup(run, rng, put):
    buff = 0x30001000
    put(buff - 0x400, bytes(0x400))
    run.u.reg_write(UC_ARM_REG_R2, buff)
    sign = rng.choice([0, 1, 2, 3])
    alt = rng.choice([0, 0, 1])
    run.u.reg_write(UC_ARM_REG_R3, (sign << 8) | (alt << 24) | rng.randrange(256))
    conv = rng.choice([ord("a"), ord("A"), rng.randrange(256)])
    prec = rng.choice([0, 1, rng.randrange(20), rng.randrange(20), 13, 509, 510, rng.randrange(1, 600)])
    run.u.mem_write(SP0, struct.pack("<BBBBii", 0, conv, 0, 0, 0, prec))

    # __num2dec fills a decimal record; make its first digit 'I' (infinity)
    # or 'N' (NaN) in some cases. The record's address is the call's r3, and
    # the byte is set when the caller first reads it, after the stub's fill.
    lead = rng.choice([None, None, ord("I"), ord("N")])
    if lead is None:
        return
    state = {}

    def on_call(u, address, size, user):
        state["text"] = u.reg_read(UC_ARM_REG_R3) + 5

    def on_read(u, access, address, size, value, user):
        if address == state.get("text") and not state.get("done"):
            state["done"] = True
            u.mem_write(address, bytes([lead]))

    run.u.hook_add(UC_HOOK_BLOCK, on_call, begin=0x20B0ED0, end=0x20B0ED0)
    run.u.hook_add(UC_HOOK_MEM_READ, on_read, begin=0x0F7F0000, end=SP0)


# long2str returns a pointer into the same buffer, below its end.
returns = {
    0x20A939C: lambda r: 0x30001000 - r.randrange(2, 12),
}
