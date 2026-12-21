"""Show how a USA source's compiled code differs from retail, instruction by instruction.

usage: python scripts/diff_exact.py <source> [--full]

Compiles exactly as verify.py does, aligns rebuilt and retail instructions
(so one inserted instruction does not make everything after it differ), and
prints only the differing hunks with a little context. --full prints every
line side by side. Ends with 'EXACT MATCH' when every byte is identical.
"""

import difflib
import re
import sys
from pathlib import Path
import capstone
from modules import modules
import differential
from promote_exact import exact_bytes
from src_layout import build_stem


def disassemble(code, address, thumb):
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if thumb else capstone.CS_MODE_ARM)
    step = 2 if thumb else 4
    out = []
    for i in range(0, len(code), step):
        chunk = code[i : i + step]
        insn = next(md.disasm(chunk, address + i), None)
        text = f"{insn.mnemonic} {insn.op_str}" if insn else f".word {chunk.hex()}"
        # Branch targets differ whenever code shifts; compare them relative to the function.
        text = re.sub(r"#0x([0-9a-f]{7,8})", lambda m: f"#+{int(m[1], 16) - address:#x}"
                      if address <= int(m[1], 16) < address + 0x100000 else m[0], text)
        out.append((address + i, chunk, text))
    return out


def main():
    source = Path(sys.argv[1])
    full = "--full" in sys.argv
    match = re.fullmatch(r"mw_calls_typed_size_(?:exact_)?(main|itcm|ov\d+)_([0-9a-f]{8})_usa_\w+_(arm|thumb)", build_stem(source))
    if not match:
        raise SystemExit("bad file name")
    module, address, mode = match[1], int(match[2], 16), match[3]
    thumb = mode == "thumb"
    sizes = {(m.name, a): s for m in modules("usa") for _, _, s, a in m.symbols}
    size = sizes[(module, address)]
    result = exact_bytes(source, module, address, mode)
    if result is None:
        raise SystemExit("compile failed or unresolved reference")
    built, retail = result[1], differential.image_bytes(module, address, size)
    a, b = disassemble(retail, address, thumb), disassemble(built, address, thumb)
    if full:
        for i in range(max(len(a), len(b))):
            x = a[i] if i < len(a) else (0, b"", "")
            y = b[i] if i < len(b) else (0, b"", "")
            print(f"{'!' if x[1] != y[1] else ' '} {address + i * (2 if thumb else 4):08x}  {x[2]:<40} {y[2]}")
    matcher = difflib.SequenceMatcher(None, [x[2] for x in a], [y[2] for y in b], autojunk=False)
    differing = 0
    for tag, i1, i2, j1, j2 in matcher.get_opcodes():
        if tag == "equal":
            continue
        differing += max(i2 - i1, j2 - j1)
        if full:
            continue
        print(f"--- retail {a[i1][0] if i1 < len(a) else address + len(retail):08x}  {tag}")
        for k in range(max(i1 - 2, 0), min(i2 + 2, len(a))):
            print(f"  {'-' if i1 <= k < i2 else ' '} {a[k][0]:08x}  {a[k][2]}")
        for k in range(j1, j2):
            print(f"  + rebuilt   {b[k][2]}")
    print(f"retail {len(retail)} bytes, rebuilt {len(built)} bytes, {differing} differing instructions (aligned)")
    if built == retail:
        print("EXACT MATCH")


if __name__ == "__main__":
    main()
