"""Compare reconstructed scene routines with retail using deterministic helper returns."""

from unicorn import UC_HOOK_CODE
import random
import re
from pathlib import Path
from struct import pack, pack_into, unpack
from tempfile import TemporaryDirectory
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_BLOCK, UC_HOOK_MEM_WRITE
from unicorn.arm_const import (
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R2,
    UC_ARM_REG_R3,
    UC_ARM_REG_SP,
    UC_ARM_REG_LR,
    UC_ARM_REG_PC,
)
from modules import ROOT, modules
from verify import compile_c, address_functions, resolve_at
from runtime_calls import bind_runtime
from src_layout import find, nonmatching
from src_layout import build_stem, link_source

BASE = 0x1FF0000
SCENE = 0x2400000
STACK = 0x3000000
END = STACK + 0x10000
REGS = (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3)


def arities(source):
    result = {}
    for m in re.finditer(r"target_([0-9a-f]{8})\s*\(([^;{}]*?)\)\s*[,;]", source):
        params = m[2]
        if "(" in params and "(*" not in params.replace(" ", ""):
            continue
        if (
            not re.match(
                r"\s*(?:[A-Za-z_]\w*\s*\*|(?:void|int|unsigned|const|short|u8|s32|char)\b)",
                params,
            )
            and params.strip()
        ):
            continue
        n = 0 if params.strip() in ("", "void") else params.count(",") + 1
        result.setdefault(int(m[1], 16), n)
    return result


def execute(
    code,
    address,
    image,
    args,
    calls,
    returns,
    seed,
    visited=None,
    pointer_returns=(),
    math_fixture=False,
):
    u = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    u.mem_map(BASE, len(image))
    u.mem_write(BASE, image)
    u.mem_write(address, code)
    u.mem_map(STACK, 0x11000)
    writes = {}
    trace = []

    def write(cpu, access, ptr, size, value, user):
        if ptr < STACK:
            for i in range(size):
                writes[ptr + i] = (value >> (8 * i)) & 255

    def block(cpu, pc, size, user):
        if math_fixture and 0x020B3C00 <= pc < 0x020B4358:
            return
        if pc in calls:
            n = calls[pc]
            values = [u.reg_read(r) for r in REGS[:n]]
            if n > 4:
                values.extend(
                    unpack(
                        "<" + "I" * (n - 4),
                        u.mem_read(u.reg_read(UC_ARM_REG_SP), 4 * (n - 4)),
                    )
                )
            if any(STACK <= v < END for v in values):
                raise ValueError("stack argument needs a typed fixture")
            if len(trace) >= 500 or len(writes) > 4096:
                raise ValueError("fixture exceeds comparison limits")
            trace.append((pc, values, dict(writes)))
            u.reg_write(
                REGS[0],
                (
                    0
                    if seed == 1
                    else (1 if seed == 2 else (seed + len(trace) * 23) & 255)
                ),
            )
            if pc in pointer_returns:
                u.reg_write(REGS[0], SCENE + 0x40000 + (pc & 0xFFC))
            u.reg_write(UC_ARM_REG_PC, u.reg_read(UC_ARM_REG_LR))
        elif not address <= pc < address + len(code):
            raise ValueError(f"unknown helper {pc:#x}")

    last = [None]

    def step(cpu, pc, size, user):
        if last[0] is not None:
            visited.add((last[0], pc))
        last[0] = pc

    if visited is not None:
        u.hook_add(UC_HOOK_CODE, step)
    u.hook_add(UC_HOOK_BLOCK, block)
    u.hook_add(UC_HOOK_MEM_WRITE, write)
    for reg, value in zip(REGS, args):
        u.reg_write(reg, value)
    if len(args) > 4:
        u.mem_write(END, pack("<" + "I" * len(args[4:]), *args[4:]))
    u.reg_write(UC_ARM_REG_LR, END)
    u.reg_write(UC_ARM_REG_SP, END)
    u.emu_start(address, END, count=12000)
    if u.reg_read(UC_ARM_REG_PC) != END or u.reg_read(UC_ARM_REG_SP) != END:
        raise ValueError("bad return")
    if visited is not None:
        visited.add((last[0], END))
    return trace, writes, u.reg_read(REGS[0]) if returns else None


def check_paths(code, address, visited, jump_tables=None):
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM

    decoder = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    successors = {}
    for pc, destination in visited:
        if address <= pc < address + len(code):
            successors.setdefault(pc, set()).add(destination)
    for pc, destinations in successors.items():
        off = pc - address
        ins = next(decoder.disasm(code[off : off + 4], pc))
        if ins.mnemonic in {
            "b" + cond
            for cond in (
                "eq",
                "ne",
                "hs",
                "lo",
                "mi",
                "pl",
                "vs",
                "vc",
                "hi",
                "ls",
                "ge",
                "lt",
                "gt",
                "le",
            )
        }:
            target = int(ins.op_str.removeprefix("#"), 0)
            if {target, pc + 4} != destinations:
                raise ValueError(f"unexercised branch at {pc:#x}")
        if (
            ins.mnemonic.startswith(("bx", "pop"))
            and ins.mnemonic not in ("bx", "pop")
            and ("pc" in ins.op_str or "lr" in ins.op_str)
            and len(destinations) < 2
        ):
            raise ValueError(f"unexercised conditional return at {pc:#x}")
        if "pc" in ins.op_str.split(",")[0] and ins.mnemonic.startswith(
            ("add", "ldr", "mov")
        ):
            if jump_tables and pc in jump_tables and destinations == jump_tables[pc]:
                continue
            raise ValueError("indirect branch requires a dedicated fixture")


def check(source, mods):
    symbol = build_stem(source).removeprefix("mw_calls_typed_size_").removesuffix("_arm")
    overlay, addr, *_ = symbol.split("_")
    address = int(addr, 16)
    mod = mods[overlay]
    text = link_source(source)
    signature = re.search(
        r'extern "C"\s+([\w *]+?)\s*\b' + symbol + r"\s*\(([^)]*)\)", text
    )
    returns = signature[1].strip() != "void"
    declarations = text[: signature.start()]
    varied = source.parent.name == "varied"
    math_fixture = varied or source.parent.name == "records"
    structured = source.parent.name in ("structured", "records", "varied")
    pointer_returns = set()
    if structured:
        for include in re.findall(r'^#include "([^"]+)"', declarations, re.M):
            declarations += "\n" + (ROOT / include).read_text()
        pointer_returns = {
            int(a, 16)
            for a in re.findall(r"\*\s*target_([0-9a-f]{8})\s*\(", declarations)
        }
    calls = arities(declarations)
    if varied:
        # Some older drafts use variadic declarations. Compare the arguments actually supplied.
        for match in re.finditer(
            r"target_([0-9a-f]{8})\s*\(\s*\.\.\.\s*\)", declarations
        ):
            target = int(match[1], 16)
            counts = set()
            for call in re.finditer(
                r"target_" + match[1] + r"\s*\(", text[signature.end() :]
            ):
                tail = text[signature.end() + call.end() :]
                depth = 0
                n = int(not tail.lstrip().startswith(")"))
                for ch in tail:
                    if ch == ")" and not depth:
                        break
                    if ch == "," and not depth:
                        n += 1
                    depth += int(ch == "(") - int(ch == ")")
                counts.add(n)
            if len(counts) == 1:
                calls[target] = counts.pop()
    size = next(n for _, _, n, a in mod.symbols if a == address)
    retail = mod.data[address - mod.base : address - mod.base + size]
    with TemporaryDirectory() as d:
        obj = compile_c(source, "arm", Path(d) / "scene.o", True)
        rebuilt = resolve_at(
            bind_runtime(symbol, address_functions(obj)[symbol]), address
        )
    if bytes(retail) == bytes(rebuilt):
        print("BYTE-IDENTICAL", symbol)
    visited = set()
    menu = symbol == "ov004_021dff88_usa_LoadMenuBackgroundAssets"
    backgrounds = symbol == "ov002_021e69a8_usa_LoadMenuScreenBackgrounds"
    actors = symbol == "ov023_021e9844_usa_InitializeStageActorWidgets"
    for seed in range(
        72 if backgrounds else 88 if menu else 32 if varied else 16 if structured else 8
    ):
        image = (
            bytearray(0x480000)
            if structured
            else bytearray(random.Random(seed).randbytes(0x480000))
        )
        if seed in (1, 2):
            image[:] = bytes([seed - 1]) * len(image)
        if seed == 0:
            for region in (mods["main"], mod):
                off = region.base - BASE
                image[off : off + len(region.data)] = region.data
        if structured:
            # Small integer fields exercise state selectors, counters and flags.
            word = seed % 8
            image[:] = pack("<I", word) * (len(image) // 4)
            for a in re.findall(
                r"extern\s+[^;{}()]*?\*\s*target_([0-9a-f]{8})\s*;", declarations
            ):
                ptr = int(a, 16)
                pack_into("<I", image, ptr - BASE, SCENE + 0x20000 + (ptr & 0xFFC))
            if symbol.endswith("QueueTransferChannelRequest"):
                pack_into("<I", image, SCENE - BASE + 0x28E7C, SCENE + 0x40000)
        if math_fixture:
            # Vary adjacent selector and flag fields independently.
            words = [(seed + j) % 5 for j in range(17)]
            pattern = pack("<17I", *words)
            image[SCENE - BASE :] = (
                pattern * ((len(image) - (SCENE - BASE)) // len(pattern) + 1)
            )[: len(image) - (SCENE - BASE)]
            for delta in re.findall(
                r"\*\s*\(\s*(?:u8|void|char)\s*\*\s*\*\s*\)\s*\(\s*(?:s|scene)\s*\+\s*(0x[0-9a-fA-F]+|[0-9]+)\s*\)",
                text,
            ):
                off = int(delta, 0)
                if off < 0x50000:
                    pack_into(
                        "<I", image, SCENE - BASE + off, SCENE + 0x50000 + (off & 0xFFC)
                    )
            main = mods["main"]
            start, stop = 0x020B3C00, 0x020B4358
            image[start - BASE : stop - BASE] = main.data[
                start - main.base : stop - main.base
            ]
        if varied:
            # Preserve overlay lookup tables and vary runtime fields separately.
            start = mod.base - BASE
            image[start : start + len(mod.data)] = mod.data
            values = (0, 1, 2, 3, 4, 5, 7, 8, 9, 15, 16, 24, 31, 32, 64, 128)
            rng = random.Random(seed)
            fields = set(
                int(x, 0)
                for x in re.findall(
                    r"(?:s|scene|arg0)\s*\+\s*(0[xX][a-fA-F0-9]+|[0-9]+)", text
                )
            )
            for off in sorted(fields):
                if 0 <= off < 0x60000 and off % 4 == 0:
                    pack_into(
                        "<I",
                        image,
                        SCENE - BASE + off,
                        rng.choice(values) if seed >= 4 else seed,
                    )
            pack_into("<I", image, SCENE - BASE, SCENE + 0x50010)
            pack_into("<I", image, SCENE - BASE + 0x50004, 0)
        image = bytes(image)
        args = [
            SCENE + i * 0x10000 if "*" in p else seed
            for i, p in enumerate(signature[2].split(","))
        ]
        if menu:
            mode, variation = divmod(seed, 8)
            args = [SCENE, mode]
            image = bytearray(image)
            image[0x021A2D24 - BASE + 0x2B23] = variation % 2
            image[0x021A2B71 - BASE] = variation % 4
            pack_into("<H", image, 0x021A2B76 - BASE, variation % 4)
            image[SCENE - BASE + 0x2B38 : SCENE - BASE + 0x2B3B] = bytes(
                (
                    9 if variation >= 4 else 0,
                    9 if (variation & 4 or variation == 2) else 0,
                    9 if variation & 4 else 0,
                )
            )
            image = bytes(image)
        if backgrounds:
            page, variant = divmod(seed, 8)
            args = [SCENE, page, variant & 1, (variant >> 1) & 1]
            image = bytearray(image)
            image[SCENE - BASE + 0x2DC53] = 8 if variant & 4 else 0
            pack_into("<I", image, 0x021A2BDC - BASE, variant % 3)
            image = bytes(image)
        if actors:
            image = bytearray(image)
            for index in range(256):
                pack_into(
                    "<I",
                    image,
                    0x021A0A6C - BASE + 12 * index + 4,
                    SCENE + 0x51000 + index * 4,
                )
            image = bytes(image)
        obs = execute(
            retail,
            address,
            image,
            args,
            calls,
            returns,
            seed,
            visited,
            pointer_returns,
            math_fixture,
        )
        if (
            source.parent.name not in ("branches", "structured", "records", "varied")
            and not obs[0]
            and not obs[1]
            and not returns
        ):
            raise ValueError("empty fixture")
        if obs != execute(
            rebuilt,
            address,
            image,
            args,
            calls,
            returns,
            seed,
            pointer_returns=pointer_returns,
            math_fixture=math_fixture,
        ):
            raise ValueError(f"difference seed {seed}")
    if source.parent.name in ("branches", "structured", "records", "varied"):
        check_paths(retail, address, visited)
    if menu:
        check_paths(
            retail,
            address,
            visited,
            {0x021DFFD0: set(range(0x021DFFD4, 0x021E0000, 4))},
        )
    if backgrounds:
        check_paths(
            retail,
            address,
            visited,
            {pc: set(range(pc + 4, pc + 40, 4)) for pc in (0x21E69DC, 0x21E6C34)},
        )
    if actors:
        check_paths(retail, address, visited)
    return size


SCENE_DRAFTS = (
    "mw_calls_typed_size_itcm_01ff90e4_usa_ResetMicrogameObjectState_arm.cpp",
    "mw_calls_typed_size_main_02011a18_usa_AdvanceWidgetMotion_arm.cpp",
    "mw_calls_typed_size_main_02015bb4_usa_InitCanvasDisplacementField_arm.cpp",
    "mw_calls_typed_size_main_0201a870_usa_AllocateAlignedBuffers_arm.cpp",
    "mw_calls_typed_size_main_02028050_usa_InitializeSceneRuntime_arm.cpp",
    "mw_calls_typed_size_main_020388fc_usa_SizePromptToText_arm.cpp",
    "mw_calls_typed_size_main_0203ac8c_usa_InitializeNameKeyboardLayout_arm.cpp",
    "mw_calls_typed_size_main_02045a08_usa_UploadSpriteFrame_arm.cpp",
    "mw_calls_typed_size_ov002_021e26b0_usa_UnlockFinalMenuEntries_arm.cpp",
    "mw_calls_typed_size_ov002_021e5b10_usa_InitializeMenuSlotDisplay_arm.cpp",
    "mw_calls_typed_size_ov005_021e6edc_usa_StartTransferSlotRead_arm.cpp",
    "mw_calls_typed_size_ov005_021f8634_usa_IncrementTransferCounter_arm.cpp",
    "mw_calls_typed_size_ov005_021fed60_usa_DisplayTransferEntryNumber_arm.cpp",
    "mw_calls_typed_size_ov005_02202d18_usa_OpenTransferredItemScene_arm.cpp",
    "mw_calls_typed_size_ov009_021e01c4_usa_PositionMenuScrollBar_arm.cpp",
    "mw_calls_typed_size_ov012_021e5d78_usa_AnimateEntryCapacityRefund_arm.cpp",
    "mw_calls_typed_size_ov016_021e2ffc_usa_OpenRecordSelectionScreen_arm.cpp",
    "mw_calls_typed_size_ov016_021e3470_usa_OpenScenePaletteScreen_arm.cpp",
    "mw_calls_typed_size_ov017_021de4e0_usa_ConstructSceneWidgetArrays_arm.cpp",
    "mw_calls_typed_size_ov017_021edb4c_usa_AnimateGraphicsFrameCreation_arm.cpp",
    "mw_calls_typed_size_ov017_021fb2b0_usa_SelectAnimationCopyDestination_arm.cpp",
    "mw_calls_typed_size_ov021_021ebbb4_usa_InitializeAffineSceneIntro_arm.cpp",
    "mw_calls_typed_size_ov021_021ece94_usa_ConfigureSceneBackgroundBanks_arm.cpp",
    "mw_calls_typed_size_ov023_021e9844_usa_InitializeStageActorWidgets_arm.cpp",
    "mw_calls_typed_size_ov023_021ea3b4_usa_InitializeEndingSpriteMotion_arm.cpp",
    "mw_calls_typed_size_ov025_021ec908_usa_StartSceneSpriteTracks_arm.cpp",
    "mw_calls_typed_size_ov025_021eeacc_usa_StartScoreDisplayTracks_arm.cpp",
)


if __name__ == "__main__":
    mods = {m.name: m for m in modules("usa")}
    # The drafts that used to sit in src/nonmatching/usa/scene.
    for p in [find(name) for name in SCENE_DRAFTS]:
        print(p.name, check(p, mods), flush=True)
