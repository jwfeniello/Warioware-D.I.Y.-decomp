import random
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2


class WordFill(random.Random):
    """Stub buffer fills come out as whole little-endian words drawn from small
    values, so record fields such as a type of 4 occur often."""

    def __init__(self, seed):
        super().__init__(seed)
        self.pending = []

    def getrandbits(self, k):
        if k != 8:
            return super().getrandbits(k)
        if not self.pending:
            w = self.choice([4, 4, 3, 0, 1, 2, super().getrandbits(32)])
            self.pending = [(w >> s) & 0xFF for s in (0, 8, 16, 24)]
        return self.pending.pop(0)


def setup(run, rng, put):
    u = run.u
    run.answers = WordFill(rng.getrandbits(32))
    u.reg_write(UC_ARM_REG_R0, rng.choice([0, 1, rng.randrange(8)]))
    u.reg_write(UC_ARM_REG_R1, rng.choice([0, 1]))
    handle = rng.choice([0x10000040, 0x10000080])
    u.reg_write(UC_ARM_REG_R2, rng.choice([handle, 0x10000040, 0]))


returns = {
    0x02245634: lambda rng: rng.choice([0, -1, 0x10000040, 0x10000080, 0x10000040]),
    0x0224544C: lambda rng: rng.choice([0, 1, 1, 1]),
    0x0205DCB0: lambda rng: rng.choice([0, 0, 0, 1]),
    0x0205DB20: lambda rng: rng.choice([0, 0, 0, 1]),
    0x02216D20: lambda rng: rng.choice([0, 1, 1, 1, 1, -1, 2]),
    0x020ACF44: lambda rng: rng.choice([3, 3, 0, 1, 2, rng.randrange(256)]),
}
