"""Compare dropping a music arrangement pattern with retail across blocked, moved and returned drops."""

from struct import pack, unpack
import random
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_PC, UC_ARM_REG_LR, UC_ARM_REG_SP
from modules import modules
from check_microgame_actions import compile_routine, regs

ADDRESS = 0x21F1278
SYMBOL = "ov018_021f1278_usa_DropArrangementPattern"
SCENE = 0x3000000
WIDGET = 0x3100000
SETTINGS = 0x3110000
SP = 0x380F000
CASES = 3000

# Callees, with how each stub answers. None means the call returns nothing.
CALLEES = {
    0x2039864: None,
    0x2005BB0: None,
    0x2005BA4: None,
    0x21F66A4: None,
    0x21F6DF4: None,
    0x200F084: None,
    0x21F7A8C: "allow",
    0x21F7928: "busy",
    0x21F44B0: "short",
    0x200EED4: "short",
    0x200EEEC: "short",
}

# Retail branch points that the cases must reach.
OUTCOMES = {
    0x21F13F8: "blocked",
    0x21F1444: "forward",
    0x21F14F4: "backward",
    0x21F1614: "returned",
}


def machine(rebuilt, mods):
    u = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    for a, n in [
        (0x2000000, 0x400000),
        (SCENE, 0x20000),
        (WIDGET, 0x10000),
        (SETTINGS, 0x1000),
        (SP - 0xF000, 0x10000),
    ]:
        u.mem_map(a, n)
    for mod in mods:
        u.mem_write(mod.base, mod.data)
    if rebuilt:
        u.mem_write(ADDRESS, compile_routine(SYMBOL, ADDRESS, "nonmatching"))
    state = {"trace": [], "answers": None, "seen": set()}

    def callee(cpu, pc, size, user):
        args = [cpu.reg_read(r) for r in regs]
        stack = unpack("<I", cpu.mem_read(cpu.reg_read(UC_ARM_REG_SP), 4))[0]
        kind = CALLEES[pc]
        result = None
        if kind is not None:
            result = state["answers"](kind)
            cpu.reg_write(regs[0], result & 0xFFFFFFFF)
        state["trace"].append((pc, args, stack if pc == 0x200F084 else None, result))
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

    for a in CALLEES:
        u.hook_add(UC_HOOK_CODE, callee, begin=a, end=a)
    if not rebuilt:
        for a in OUTCOMES:
            u.hook_add(
                UC_HOOK_CODE,
                lambda cpu, pc, size, user: state["seen"].add(pc),
                begin=a,
                end=a,
            )
        # Both outcomes of the retail branch at 0x21F140C.
        u.hook_add(
            UC_HOOK_CODE,
            lambda cpu, pc, size, user: state["seen"].add(
                "busy" if cpu.reg_read(regs[0]) else "ready"
            ),
            begin=0x21F140C,
            end=0x21F140C,
        )
    return u, state


def answers(seed):
    rng = random.Random(seed)

    def answer(kind):
        if kind == "allow":
            return int(rng.random() < 0.85)
        if kind == "busy":
            return rng.choice((0, 0, 0, 1, 7))
        return rng.randint(-0x8000, 0x7FFF)

    return answer


def main():
    mods = [m for m in modules("usa") if m.name in ("main", "ov018")]
    machines = [machine(rebuilt, mods) for rebuilt in (False, True)]
    seen = {}
    for case in range(CASES):
        rng = random.Random(case)
        scene = bytearray(rng.randbytes(0x20000))
        source = rng.randrange(24)
        destination = rng.choice(
            (-1, source, source + 1, rng.randrange(25), rng.randrange(25))
        )
        scene[0x1C608:0x1C610] = pack("<ii", source, destination)
        widget = rng.randbytes(0x100)
        settings = bytearray(rng.randbytes(0x10))
        settings[6] = rng.randrange(25)
        locked = rng.choice((0, 0, 0, 1, 2))
        results = []
        for u, state in machines:
            state["trace"] = []
            state["answers"] = answers(case)
            u.mem_write(SCENE, bytes(scene))
            u.mem_write(WIDGET, widget)
            u.mem_write(SETTINGS, bytes(settings))
            u.mem_write(0x21A2C1C, pack("<I", SETTINGS))
            u.mem_write(0x21A2C24, pack("<i", locked))
            u.reg_write(regs[0], SCENE)
            u.reg_write(regs[1], WIDGET)
            u.reg_write(UC_ARM_REG_SP, SP)
            u.reg_write(UC_ARM_REG_LR, SP)
            u.emu_start(ADDRESS, SP, count=200000)
            if (u.reg_read(UC_ARM_REG_PC), u.reg_read(UC_ARM_REG_SP)) != (SP, SP):
                raise ValueError(f"case {case}: bad return")
            results.append(
                (
                    bytes(u.mem_read(SCENE, len(scene))),
                    bytes(u.mem_read(WIDGET, len(widget))),
                    state["trace"],
                )
            )
        if results[0] != results[1]:
            raise ValueError(f"case {case}: rebuilt drop differs from retail")
        for item in machines[0][1]["seen"]:
            name = OUTCOMES.get(item, item)
            seen[name] = seen.get(name, 0) + 1
        machines[0][1]["seen"].clear()
    names = ["blocked", "busy", "ready", "forward", "backward", "returned"]
    missing = [name for name in names if not seen.get(name)]
    if missing:
        raise ValueError(f"retail outcomes never reached: {missing}")
    print(
        CASES,
        "arrangement drop comparisons passed:",
        ", ".join(f"{name} {seen[name]}" for name in names),
    )


if __name__ == "__main__":
    main()
