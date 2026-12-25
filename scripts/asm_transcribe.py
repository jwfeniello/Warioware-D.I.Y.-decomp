"""Write CodeWarrior asm sources for hand-written USA assembly routines.

Only routines whose retail code uses instructions a C compiler cannot emit
(status-register access, coprocessor control, software interrupts) or that
belong to the CodeWarrior floating-point runtime are eligible. A transcription
is kept only when it compiles back to the exact retail bytes, so these count
as byte matches, not fuzzy ones.

usage: python scripts/asm_transcribe.py <module> <address> [<out directory>]
"""

import re
import sys
from pathlib import Path
import capstone
from modules import ROOT
import differential

ASM_ONLY = ("msr", "mrs", "mcr", "mrc", "swi", "svc", "swp", "swpb")
# CodeWarrior floating-point and integer runtime, written in assembly.
RUNTIME = range(0x020B1FD4, 0x020B4900)
REGS = {"sb": "r9", "sl": "r10", "fp": "r11", "ip": "r12"}
SHIFTS = ("lsl", "lsr", "asr", "ror")


CONDS = "eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le|al"


def pre_ual(m, ops, thumb):
    """Capstone prints unified syntax. CodeWarrior expects the condition before size and S suffixes."""
    if thumb:
        # Thumb-1 data instructions always set flags; CodeWarrior omits the S.
        match = re.fullmatch(r"(add|sub|mov|lsl|lsr|asr|ror|and|orr|eor|bic|mvn|adc|sbc|mul)s", m)
        if match:
            return match[1], ops
        if m == "rsbs" and ops.endswith(", #0"):
            return "neg", ops[: -len(", #0")]
        return m, ops
    for base, sizes in (("ldm", "ia|ib|da|db|fd|fa|ed|ea"), ("stm", "ia|ib|da|db|fd|fa|ed|ea"),
                        ("ldr", "sb|sh|b|h|d|t|bt"), ("str", "b|h|d|t|bt")):
        match = re.fullmatch(f"{base}({sizes})?({CONDS})?", m)
        if match:
            size = match[1] or ("ia" if base in ("ldm", "stm") else "")
            return base + (match[2] or "") + size, ops
    match = re.fullmatch(r"([a-z]{3})s(" + CONDS + ")", m)
    if match and match[1] not in ("cmp", "cmn", "tst", "teq", "mrs", "msr", "bls", "bcs"):
        return match[1] + match[2] + "s", ops
    match = re.fullmatch(r"(mul|mla|umull|umlal|smull|smlal)s(" + CONDS + ")?", m)
    if match:
        return match[1] + (match[2] or "") + "s", ops
    return m, ops


def reg_names(text):
    return re.sub(r"\b(sb|sl|fp|ip)\b", lambda m: REGS[m[1]], text)


# Routines the NitroSDK sources in tools/NitroSDK define as asm functions.
# Not functions: compiler-emitted code that the symbol list splits off as its
# own entry (an epilogue tail or an exception landing pad). There is no C form.
SPLIT_FRAGMENTS = {
    ("main", 0x02078778): "epilogue tail split from the preceding function",
    ("main", 0x020AB20C): "epilogue tail split from the preceding function",
    ("main", 0x020B186C): "epilogue tail split from the preceding function",
    ("main", 0x020B584C): "epilogue tail split from the preceding function",
    ("main", 0x020B1860): "C++ exception landing pad split from the preceding function",
}

SDK_ASM = {
    ("main", 0x02094BDC): "OS_SpinWait (libraries/os/src/os_system.c)",
    ("itcm", 0x01FFDEDC): "OS_IrqHandler (libraries/os/src/os_irqHandler.c)",
    # Placed between the other MIi_Cpu* routines in mi_memory.c source order.
    ("main", 0x020954F0): "MIi_CpuCopy16 (libraries/mi/src/mi_memory.c)",
    ("main", 0x020955C4): "MIi_CpuCopyFast (libraries/mi/src/mi_memory.c)",
    ("main", 0x0209561C): "MI_CpuFill8 (libraries/mi/src/mi_memory.c)",
    ("main", 0x020956D8): "MI_CpuCopy8 (libraries/mi/src/mi_memory.c)",
    ("main", 0x02092C0C): "OS_GetLockID (libraries/os/src/os_spinLock.c)",
    ("main", 0x02094A10): "OSi_AlarmHandler (libraries/os/src/os_alarm.c)",
    ("main", 0x02094428): "OSi_GetAndDisplayContext (libraries/os/src/os_exception.c)",
    # Prebuilt SDK assembly object, declared in libraries/dgt/include/sha1_asm.h.
    ("main", 0x0209A3E0): "DGTi_hash2_arm4_small (libraries/dgt, sha1_asm.h)",
    # NitroSDK's rc4.c has the ARM9 loop as an `asm` function; no C form in any
    # compiler release gives its register use.
    ("main", 0x02078160): "CRYPTO_RC4Encrypt (libraries/crypto/src/rc4.c)",
    # NitroWiFi's digit readers: assembly in the original library according to
    # pokebw2's biginteger.c. About 100 C forms, each in 10 compiler releases
    # and 6 optimization levels, never gave these registers.
    ("main", 0x0208422C): "get48bits_3 (NitroWiFi big numbers)",
    ("main", 0x02084240): "get64bits (NitroWiFi big numbers)",
    # `asm` functions without an assembly-only instruction, found by name.
    ("main", 0x02000954): "INITi_CpuClear32 (libraries/init/src/crt0.c)",
    ("main", 0x02085CB8): "WcmCountBits (NitroWiFi libraries/wcm/src/system.c)",
    ("main", 0x02085CE4): "WcmCountLeadingZero (NitroWiFi libraries/wcm/src/system.c)",
    ("main", 0x02091798): "GXi_NopClearFifo128_ (libraries/gx/src/g3x.c)",
    ("main", 0x02092C74): "OS_ReleaseLockID (libraries/os/src/os_spinLock.c)",
    ("main", 0x02093820): "OS_InitContext (libraries/os/src/os_context.c)",
    ("main", 0x02093E80): "OSi_WaitVCount0 (libraries/os/src/os_init.c)",
    ("main", 0x02094D2C): "OsCountZeroBits (libraries/os/src/os_vramExclusive.c)",
    ("main", 0x020954C8): "MIi_CpuClear16 (libraries/mi/src/mi_memory.c)",
    ("main", 0x02095524): "MIi_CpuClear32 (libraries/mi/src/mi_memory.c)",
    ("main", 0x02095540): "MIi_CpuCopy32 (libraries/mi/src/mi_memory.c)",
    ("main", 0x02095568): "MIi_CpuClearFast (libraries/mi/src/mi_memory.c)",
    ("main", 0x0209A660): "CP_SaveContext (libraries/cp/src/cp_context.c)",
    ("main", 0x0209A6A0): "CPi_RestoreContext (libraries/cp/src/cp_context.c)",
    ("main", 0x0209B550): "MicWaitBusy (libraries/spi/src/mic.c)",
    ("main", 0x0209CCF0): "RtcWaitBusy (libraries/rtc/src/external.c)",
    # CodeWarrior C++ exception runtime: save or restore raw registers and sp.
    ("main", 0x020B67B8): "CodeWarrior exception runtime register restore",
    ("main", 0x020B67E8): "CodeWarrior exception runtime register save",
    ("main", 0x020B6830): "CodeWarrior exception runtime register save",
}


_SDK_FOUND = None


def sdk_asm_candidates():
    """Matches found by scripts/find_sdk_asm.py: retail code whose instruction
    sequence matches an `asm` function in the SDK sources."""
    global _SDK_FOUND
    if _SDK_FOUND is None:
        _SDK_FOUND = {}
        path = ROOT / "build/sdk_asm_candidates_usa.tsv"
        if path.exists():
            import csv
            for row in csv.DictReader(path.open(encoding="utf-8"), delimiter="\t"):
                _SDK_FOUND[(row["module"], int(row["address"], 16))] = f"{row['sdk_function']} ({row['source']})"
    return _SDK_FOUND


def eligible(module, address, size, thumb):
    if module == "main" and address in RUNTIME:
        return "runtime"
    if (module, address) in SPLIT_FRAGMENTS:
        return "fragment " + SPLIT_FRAGMENTS[(module, address)]
    if (module, address) in SDK_ASM:
        return "sdk asm " + SDK_ASM[(module, address)]
    found = sdk_asm_candidates().get((module, address))
    if found:
        return "sdk asm " + found
    code = differential.image_bytes(module, address, size)
    # Linker veneer: load a far target from the next word and branch to it.
    if not thumb and size == 12 and code[3] == 0xE5 and code[7] == 0xE1 and code[4:6] in (b"\x11\xff", b"\x1c\xff"):
        return "linker veneer"
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if thumb else capstone.CS_MODE_ARM)
    decoded = list(md.disasm(code, address))
    # Constants in the literal pool can look like any instruction (a double's
    # high word as MRC, text as SWI): they do not make a routine assembly.
    constants = set()
    for insn in decoded:
        match = re.fullmatch(r"\w+, \[pc(?:, #(-?0x[0-9a-f]+|-?\d+))?\]", insn.op_str)
        if insn.mnemonic.startswith("ldr") and match:
            constants.add(((insn.address + (4 if thumb else 8)) & ~3) + int(match[1] or "0", 0))
    for insn in decoded:
        if insn.mnemonic.startswith(ASM_ONLY) and insn.address & ~3 not in constants:
            return insn.mnemonic
    return None


def literal_name(value, table):
    if (value & ~1) in table or 0x01FF8000 <= value < 0x02400000 or 0x027E0000 <= value < 0x02800000:
        return f"target_{value:08x}"
    return None


def transcribe(module, address, literal=False):
    """Symbolic mode writes `ldr rX, =value` and lets the compiler place the pool,
    which only reproduces routines whose pool sits at the end. Literal mode keeps
    every pc-relative load and writes the pool words in place with dcd."""
    table = differential.function_table(module)
    end, thumb = table[address]
    size = end - address
    code = differential.image_bytes(module, address, size)
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if thumb else capstone.CS_MODE_ARM)
    decoded = {i.address: i for i in md.disasm(code, address)}
    pools = {}
    for insn in decoded.values():
        match = re.fullmatch(r"(\w+), \[pc(?:, #(-?0x[0-9a-f]+|-?\d+))?\]", insn.op_str)
        if insn.mnemonic == "ldr" and match:
            at = ((insn.address + (4 if thumb else 8)) & ~3) + (int(match[2], 0) if match[2] else 0)
            if address <= at <= end - 4:
                pools[at] = int.from_bytes(code[at - address : at - address + 4], "little")
            elif not literal:
                # A literal outside the routine cannot be written as `ldr rX, =value`.
                return None
    labels = set()
    for insn in decoded.values():
        if insn.mnemonic.startswith("b") and insn.op_str.startswith("#"):
            target = int(insn.op_str[1:], 0)
            if address <= target < end:
                labels.add(target)
    lines, externs, calls = [], set(), set()
    first_pool = min(pools) if pools else end
    pc = address
    step = 2 if thumb else 4
    while pc < end:
        if pc in labels:
            lines.append(f"@{pc:08x}:")
        if pc in pools or (not literal and pc >= first_pool):
            if not literal:
                break
            value = pools.get(pc, int.from_bytes(code[pc - address : pc - address + 4], "little"))
            name = literal_name(value, table)
            if name:
                externs.add(name)
            lines.append(f"    dcd {name or hex(value)}")
            pc += 4
            continue
        insn = decoded.get(pc)
        if insn is not None and literal and insn.mnemonic.startswith(("ldc", "stc", "cdp", "mcrr", "mrrc")):
            # Data inside the routine that happens to decode as a coprocessor access.
            insn = None
        if insn is None:
            if literal and pc + 4 <= end and pc % 4 == 0:
                lines.append(f"    dcd {int.from_bytes(code[pc - address : pc - address + 4], 'little'):#x}")
                pc += 4
                continue
            return None
        lines.append(instruction(insn, address, end, table, thumb, literal, pools, externs, calls))
        pc += insn.size
    if not literal and any(a >= first_pool for a in labels):
        return None
    mode = "thumb" if thumb else "arm"
    name = f"{module}_{address:08x}_usa_RoutineAsm"
    body = "\n".join(lines)
    decls = "".join(f"extern unsigned char {e}[];\n" for e in sorted(externs - calls))
    decls += "".join(f"void {c}(void);\n" for c in sorted(calls))
    source = (
        "// Hand-written assembly routine, transcribed from the retail code.\n"
        f'extern "C" {{\n{decls}}}\n\n'
        f'extern "C" asm void {name}(void) {{\n{body}\n}}\n'
    )
    return f"mw_calls_typed_size_{name}_{mode}.cpp", source, size, thumb


def instruction(insn, address, end, table, thumb, literal, pools, externs, calls):
    m, ops = insn.mnemonic, reg_names(insn.op_str)
    word = int.from_bytes(insn.bytes, "little")
    match = re.fullmatch(r"(\w+), \[pc(?:, #(-?0x[0-9a-f]+|-?\d+))?\]", insn.op_str)
    if m == "ldr" and match and not literal:
        at = ((insn.address + (4 if thumb else 8)) & ~3) + (int(match[2], 0) if match[2] else 0)
        value = pools[at]
        name = literal_name(value, table)
        if name:
            externs.add(name)
        return f"    ldr {reg_names(match[1])}, ={name or hex(value)}"
    if m == "ldr" and match:
        return f"    ldr {reg_names(match[1])}, [pc, #{int(match[2], 0) if match[2] else 0}]"
    if m.startswith("b") and insn.op_str.startswith("#"):
        target = int(insn.op_str[1:], 0)
        if address <= target < end:
            ops = f"@{target:08x}"
        else:
            name = f"target_{target:08x}"
            calls.add(name)
            ops = name
    m = re.sub(r"^svc", "swi", m)
    if m.startswith("swi"):
        ops = ops.replace("#", "")
    rrx = re.fullmatch(r"rrx(s?)(\w*)", m)
    if rrx:
        dest, src = [p.strip() for p in ops.split(",")]
        m, ops = "mov" + rrx[2] + rrx[1], f"{dest}, {src}, rrx"
    if insn.mnemonic.startswith(("push", "pop")) and not thumb and (word & 0x0E000000) == 0x04000000:
        # A single register pushed or popped with STR/LDR, not STM/LDM.
        reg = ops.strip("{} ")
        cond = insn.mnemonic[4:] if insn.mnemonic.startswith("push") else insn.mnemonic[3:]
        if insn.mnemonic.startswith("push"):
            return f"    str{cond} {reg}, [sp, #-4]!"
        return f"    ldr{cond} {reg}, [sp], #4"
    m = re.sub(r"^push(\w*)", r"stm\1fd", m)
    m = re.sub(r"^pop(\w*)", r"ldm\1fd", m)
    if insn.mnemonic.startswith(("push", "pop")):
        ops = "sp!, " + ops
    shift = re.match(r"^(lsl|lsr|asr|ror)(s?)(\w*)$", m)
    if shift and not thumb:
        parts = [p.strip() for p in ops.split(",")]
        if len(parts) == 3:
            m = "mov" + shift[3] + shift[2]
            ops = f"{parts[0]}, {parts[1]}, {shift[1]} {parts[2]}"
    ops = ops.replace("apsr", "cpsr")
    ops = re.sub(r"_nzcvqg\b", "_fs", ops)
    ops = re.sub(r"_nzcvq\b", "_f", ops)
    ops = re.sub(r"_g\b", "_s", ops)
    if m.startswith(("mcr", "mrc")):
        ops = ops.replace("#", "")
    m, ops = pre_ual(m, ops, thumb)
    return f"    {m} {ops}".rstrip()

def main():
    module, address = sys.argv[1], int(sys.argv[2], 16)
    out = Path(sys.argv[3]) if len(sys.argv) > 3 else ROOT / "build/asm_transcriptions"
    out.mkdir(parents=True, exist_ok=True)
    end, thumb = differential.function_table(module)[address]
    reason = eligible(module, address, end - address, thumb)
    if not reason:
        raise SystemExit("no assembly-only instructions; not eligible")
    error = "could not transcribe"
    for literal in (False, True):
        result = transcribe(module, address, literal)
        if result is None:
            continue
        name, source, size, thumb = result
        path = out / name
        path.write_text(source)
        compiled, error = differential.compile_candidate(path, module, address, thumb, allow_asm=True)
        if compiled is not None and compiled[1] == differential.image_bytes(module, address, size):
            print(path, "exact", reason, "literal" if literal else "symbolic")
            return
        error = error or "bytes differ"
    print(module, hex(address), f"not exact ({error})", reason)
    raise SystemExit(1)


if __name__ == "__main__":
    main()
