import struct
from unicorn import UC_HOOK_BLOCK, UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2

ARRAY = 0x30000000
COMP_REF = 0x30010000  # Compare & : holds the comparator function pointer
CALLBACK = 0x02095540  # a real function reading r0/r1, used as comparator target
PREV = 0x02010CA0  # iterator minus: *out = *it - n (called as (&piv, &last, 1))


def elements(rng, n):
    kind = rng.randrange(5)
    if kind == 0:
        return [rng.randrange(1 << 32) for _ in range(n)]
    if kind == 1:
        return [rng.randrange(4) for _ in range(n)]  # many duplicates
    if kind == 2:
        return sorted(rng.randrange(100) for _ in range(n))
    if kind == 3:
        return sorted((rng.randrange(100) for _ in range(n)), reverse=True)
    out = [rng.randrange(50) for _ in range(n)]
    if n > 4:  # a sorted run inside random data
        a = rng.randrange(n - 3)
        out[a : a + 4] = sorted(out[a : a + 4])
    return out


def setup(run, rng, put):
    n = rng.choice([0, 1, 2, 3, rng.randrange(0, 25), rng.randrange(18, 25), rng.randrange(21, 25)])
    data = elements(rng, n) + [rng.randrange(1 << 32) for _ in range(8)]
    put(ARRAY - 0x20, bytes(rng.randrange(256) for _ in range(0x20)))
    put(ARRAY, struct.pack(f"<{len(data)}I", *data))
    put(COMP_REF, struct.pack("<I", CALLBACK))
    run.u.reg_write(UC_ARM_REG_R0, ARRAY)
    run.u.reg_write(UC_ARM_REG_R1, ARRAY + 4 * n)
    run.u.reg_write(UC_ARM_REG_R2, COMP_REF)

    # The stub for PREV fills the pivot iterator with random bytes, which sends
    # the partition loops across the whole address space. Give it the real
    # result instead: the pivot is the last element, last - 1.
    seen = {}

    def code(u, address, size, user):
        seen["r0"] = u.reg_read(UC_ARM_REG_R0)
        seen["r1"] = u.reg_read(UC_ARM_REG_R1)

    # Comparator: seeded random answers, a real signed less-than on the two
    # elements, or always false (all elements equal).
    mode = rng.choice(["random", "less", "less", "never"])

    def compare(u, address, size, user):
        if mode == "never":
            u.reg_write(UC_ARM_REG_R0, 0)
        elif mode == "less" and "r0" in seen:
            a, b = (seen[k] - (1 << 32) if seen[k] >> 31 else seen[k] for k in ("r0", "r1"))
            u.reg_write(UC_ARM_REG_R0, int(a < b))

    def block(u, address, size, user):
        if address == PREV and "r0" in seen:
            last = struct.unpack("<I", bytes(u.mem_read(seen["r1"], 4)))[0]
            u.mem_write(seen["r0"], struct.pack("<I", (last - 4) & 0xFFFFFFFF))

    run.u.hook_add(UC_HOOK_CODE, code, begin=run.low, end=run.high - 1)
    run.u.hook_add(UC_HOOK_BLOCK, block, begin=PREV, end=PREV)
    run.u.hook_add(UC_HOOK_BLOCK, compare, begin=CALLBACK, end=CALLBACK)


# The comparator answers true or false, so the scanning loops end.
returns = {CALLBACK: lambda rng: rng.randrange(2)}
steps = 200000
