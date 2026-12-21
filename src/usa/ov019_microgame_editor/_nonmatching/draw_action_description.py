import random

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import (
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R2,
    UC_ARM_REG_R3,
)

GETBITS = 0x0202D690
GETSBITS = 0x0202D6F8
CLAMP = 0x021E389C



class Model:
    """Per-case bitfield model shared by the getbits and clamp stubs."""

    def __init__(self, run, seed):
        self.run = run
        self.rng = random.Random(seed)
        self.fields = {}
        self.last = 0

    def field(self, pos, n, signed):
        key = (pos, n, signed)
        if key not in self.fields:
            r = self.rng
            if signed:
                v = 0xFFFFFE00 if r.random() < 0.3 else r.randrange(0x10000)
            elif pos == 0 and n == 4:
                # Spread the command kinds over the cases, deep kinds first.
                v = [1, 7, 1, 4, 1, 2, 5, 6, 7, 3, 8, 0, 1, 7, 12][self.run.seed % 15]
            elif pos == 0x44:
                v = r.choice([0, 1, 2, 2, 2, 3])
            elif pos == 4 and n == 4:
                v = [0, 2, 0, 2, 1, 3, 4, 5, 6][(self.run.seed // 2) % 9]
            elif pos == 8 and n == 2:
                v = r.choice([0, 1, 1, 2])
            elif pos == 8 and n == 4:
                v = r.choice([0, 0, 1, 2, 4, 15])
            elif n == 3:
                v = r.choice([0, 0, 1, 1, 2, 7])
            elif n <= 2:
                v = r.randrange(1 << n)
            elif n == 8:
                v = r.choice([0, 0, 1, 2, 3, 4, 4, 7, 8, 8, 15])
            else:
                v = 15 if r.random() < 0.25 else r.randrange(3)
            self.fields[key] = v
        return self.fields[key]

    def capture(self, u, address, size, user):
        # Runs before each instruction of the function under test; just before
        # a bl the argument registers hold the callee's inputs.
        self.regs = (u.reg_read(UC_ARM_REG_R0), u.reg_read(UC_ARM_REG_R1),
                     u.reg_read(UC_ARM_REG_R2))


def setup(run, rng, put):
    # draw flag: mostly set so the drawing half runs
    run.u.reg_write(UC_ARM_REG_R1, 0 if rng.random() < 0.1 else 1)
    # alternate mode flag used by command kind 4
    run.u.reg_write(UC_ARM_REG_R3, 0 if rng.random() < 0.5 else 1)
    model = Model(run, rng.randrange(1 << 30))
    model.regs = None
    run.u.hook_add(UC_HOOK_CODE, model.capture, None, run.low, run.high - 1)
    run.force_rng = model


def _getbits(model):
    return model.field(model.regs[1], model.regs[2], False)


def _getsbits(model):
    return model.field(model.regs[1], model.regs[2], True)


def _clamp(model):
    v, lo, hi = model.regs
    v = v - (1 << 32) if v & 0x80000000 else v
    lo = lo - (1 << 32) if lo & 0x80000000 else lo
    hi = hi - (1 << 32) if hi & 0x80000000 else hi
    # occasionally pass through an unclamped value to exercise "== 15" checks
    if v > hi and model.rng.random() < 0.3:
        return v
    return max(lo, min(hi, v))


returns = {
    GETBITS: _getbits,
    GETSBITS: _getsbits,
    CLAMP: _clamp,
}
