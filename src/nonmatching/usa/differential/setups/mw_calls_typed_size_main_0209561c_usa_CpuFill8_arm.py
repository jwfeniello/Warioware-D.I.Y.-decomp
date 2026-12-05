from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2

MODE = "fill8"
ALIGN = 1


def setup(run, rng, put):
    dst = 0x30000000 + rng.randrange(0, 16) // ALIGN * ALIGN
    src = 0x30100000 + rng.randrange(0, 16) // ALIGN * ALIGN
    size = rng.choice([0, 1, 2, 3, 4, 5, 6, 7, 8, rng.randrange(0, 200), rng.randrange(0, 200)])
    if ALIGN > 1:
        size = size // ALIGN * ALIGN if rng.random() < 0.8 else size
    put(dst - 0x20, bytes(rng.randrange(256) for _ in range(0x200)))
    put(src - 0x20, bytes(rng.randrange(256) for _ in range(0x200)))
    if MODE == "fill8":
        run.u.reg_write(UC_ARM_REG_R0, dst)
        run.u.reg_write(UC_ARM_REG_R2, size)
        return
    if MODE == "copy":
        run.u.reg_write(UC_ARM_REG_R0, src)
    run.u.reg_write(UC_ARM_REG_R1, dst)
    run.u.reg_write(UC_ARM_REG_R2, size)
