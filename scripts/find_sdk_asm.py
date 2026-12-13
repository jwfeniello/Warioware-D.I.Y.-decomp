"""Find fuzzy USA functions whose retail code is an `asm` function from the SDK sources.

Every `asm` function body under tools/NitroSDK, tools/NitroSystem, tools/NitroWiFi
and tools/NitroDWC is reduced to its sequence of instruction mnemonics. Each
fuzzy function's retail code is reduced the same way. Close sequences of the
same length are reported, with the SDK function and file, as candidates for
byte-exact assembly transcription.

usage: python scripts/find_sdk_asm.py
"""

import csv
import sys
import difflib
import re
from pathlib import Path
import capstone
from modules import ROOT
import differential

LIBRARIES = ["tools/NitroSDK", "tools/NitroSystem", "tools/NitroWiFi", "tools/NitroDWC"]
THRESHOLD = float(sys.argv[1]) if len(sys.argv) > 1 else 0.85
HEAD = re.compile(r"\basm\s+[\w\s\*]*?\b(\w+)\s*\(([^)]*)\)\s*\{")


def base(mnemonic):
    """Reduce a mnemonic to its operation, dropping conditions, S and size suffixes."""
    m = mnemonic.lower().split(".")[0]
    for op in ("ldm", "stm", "ldr", "str", "push", "pop", "swi", "svc", "mrs", "msr", "mcr", "mrc",
               "bl", "bx", "b", "mov", "mvn", "add", "adc", "sub", "sbc", "rsb", "rsc", "mul", "mla",
               "umull", "umlal", "smull", "smlal", "and", "orr", "eor", "bic", "cmp", "cmn", "tst",
               "teq", "lsl", "lsr", "asr", "ror", "clz", "swp", "nop"):
        if m.startswith(op):
            if op in ("push", "stm"):
                return "stm"
            if op in ("pop", "ldm"):
                return "ldm"
            if op in ("swi", "svc"):
                return "swi"
            if op in ("lsl", "lsr", "asr", "ror"):
                return "mov"
            return op
    return m


def sdk_functions():
    out = []
    for library in LIBRARIES:
        for path in (ROOT / library).rglob("*.c"):
            text = path.read_text(errors="replace")
            for match in HEAD.finditer(text):
                depth, i = 1, match.end()
                while i < len(text) and depth:
                    depth += {"{": 1, "}": -1}.get(text[i], 0)
                    i += 1
                body = text[match.end() : i - 1]
                seq = []
                for line in body.splitlines():
                    line = re.sub(r"//.*|/\*.*?\*/|;.*", "", line).strip()
                    line = re.sub(r"^@?\w+:\s*", "", line)
                    if not line or line.startswith(("#", "@")):
                        continue
                    word = line.split()[0]
                    if word.lower() in ("dcd", "dcw", "dcb", "fralloc", "frfree", "nofralloc"):
                        continue
                    seq.append(base(word))
                if len(seq) >= 2:
                    out.append((match[1], path.relative_to(ROOT).as_posix(), seq))
    return out


def retail_sequence(module, address, size, thumb):
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if thumb else capstone.CS_MODE_ARM)
    code = differential.image_bytes(module, address, size)
    return [base(i.mnemonic) for i in md.disasm(code, address)]


def main():
    sdk = sdk_functions()
    print(len(sdk), "asm functions in the SDK sources")
    rows = list(csv.DictReader((ROOT / "data/differential_usa.tsv").open(encoding="utf-8"), delimiter="\t"))
    found = []
    for row in rows:
        module, address, size = row["module"], int(row["address"], 16), int(row["size"])
        thumb = row["source"].rsplit("_", 1)[-1].startswith("thumb")
        seq = retail_sequence(module, address, size, thumb)
        best = None
        for name, path, body in sdk:
            if abs(len(body) - len(seq)) > max(2, len(seq) // 10):
                continue
            ratio = difflib.SequenceMatcher(None, seq, body, autojunk=False).ratio()
            if ratio >= THRESHOLD and (best is None or ratio > best[0]):
                best = (ratio, name, path)
        if best:
            found.append((module, address, size, *best))
    found.sort(key=lambda f: -f[3])
    with (ROOT / "build/sdk_asm_candidates_usa.tsv").open("w", encoding="utf-8") as stream:
        stream.write("module\taddress\tsize\tratio\tsdk_function\tsource\n")
        for module, address, size, ratio, name, path in found:
            stream.write(f"{module}\t0x{address:08x}\t{size}\t{ratio:.3f}\t{name}\t{path}\n")
            print(f"{module} 0x{address:08x} {size:5} {ratio:.3f} {name}  ({path})")
    print(len(found), "candidates")


if __name__ == "__main__":
    main()
