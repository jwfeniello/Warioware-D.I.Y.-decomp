"""Compare rebuilt USA overlay callback tables with retail and seeded input records."""

import random
from tempfile import TemporaryDirectory
from pathlib import Path
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_MEM_WRITE, UC_HOOK_BLOCK
from unicorn.arm_const import UC_ARM_REG_SP, UC_ARM_REG_LR, UC_ARM_REG_PC
from modules import ROOT, modules
from verify import compile_c, address_functions, resolve_at
from runtime_calls import bind_runtime
from src_layout import find, nonmatching
from src_layout import build_stem, link_source

BASE = 0x02000000
STACK = 0x03000000
RETURN = STACK + 0x10000


def run(code, address, image):
    cpu = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    cpu.mem_map(BASE, len(image))
    cpu.mem_write(BASE, image)
    cpu.mem_write(address, code)
    cpu.mem_map(STACK, 0x11000)
    cpu.reg_write(UC_ARM_REG_SP, RETURN)
    cpu.reg_write(UC_ARM_REG_LR, RETURN)
    changed = set()

    def write(cpu, access, ptr, size, value, user):
        if BASE <= ptr < BASE + len(image):
            if ptr < address + len(code) and address < ptr + size:
                raise ValueError("write overlaps tested code")
            changed.update(range(ptr, ptr + size))

    def block(cpu, ptr, size, user):
        if not address <= ptr < address + len(code):
            raise ValueError(f"unexpected branch to {ptr:#x}")

    cpu.hook_add(UC_HOOK_MEM_WRITE, write)
    cpu.hook_add(UC_HOOK_BLOCK, block)
    cpu.emu_start(address, RETURN, count=10000)
    if (
        cpu.reg_read(UC_ARM_REG_PC) != RETURN
        or cpu.reg_read(UC_ARM_REG_SP) != RETURN
        or not changed
    ):
        raise ValueError("initializer did not finish with table writes")
    memory = cpu.mem_read(BASE, len(image))
    return {ptr: memory[ptr - BASE] for ptr in changed}


def main():
    mods = {m.name: m for m in modules("usa")}
    sources = nonmatching("usa", "mw_calls_typed_size_ov*_usa_*_arm.cpp")
    for source in sources:
        symbol = build_stem(source).removeprefix("mw_calls_typed_size_").removesuffix("_arm")
        if not symbol.endswith(
            (
                "InitializeEventTables",
                "InitEventCallbacks",
                "InitializeTransferWidgetCallbacks",
                "InitializeProfileEventCallbacks",
                "InitializeSceneEventTables",
                "InitializeSceneWidgetCallbacks",
            )
        ):
            continue
        overlay, addr, *_ = symbol.split("_")
        address = int(addr, 16)
        mod = mods[overlay]
        size = next(n for _, _, n, a in mod.symbols if a == address)
        retail = mod.data[address - mod.base : address - mod.base + size]
        with TemporaryDirectory() as tmp:
            obj = compile_c(source, "arm", Path(tmp) / "table.o", True)
            rebuilt = resolve_at(
                bind_runtime(symbol, address_functions(obj)[symbol]), address
            )
        if bytes(rebuilt) == bytes(retail):
            print("EXACT", symbol)
        for seed in range(5):
            image = bytearray(0x400000)
            if seed:
                image[:] = random.Random(seed).randbytes(len(image))
            else:
                for region in (mods["main"], mod):
                    start = region.base - BASE
                    image[start : start + len(region.data)] = region.data
            if run(retail, address, bytes(image)) != run(
                rebuilt, address, bytes(image)
            ):
                raise ValueError(f"{symbol} differing table writes on seed {seed}")
        print(symbol, size, flush=True)


if __name__ == "__main__":
    main()
