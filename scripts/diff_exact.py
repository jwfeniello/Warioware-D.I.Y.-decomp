"""Show how a USA source's compiled code differs from retail, instruction by instruction.

usage: python scripts/diff_exact.py <source>

Compiles exactly as verify.py does, then prints retail and rebuilt disassembly
side by side, marking differing lines with '!'. Ends with 'EXACT MATCH' when
every byte is identical.
"""

import re
import sys
from pathlib import Path
import capstone
from modules import modules
import differential
from promote_exact import exact_bytes


def main():
    source = Path(sys.argv[1])
    match = re.fullmatch(r"mw_calls_typed_size_(?:exact_)?(main|itcm|ov\d+)_([0-9a-f]{8})_usa_\w+_(arm|thumb)", source.stem)
    if not match:
        raise SystemExit("bad file name")
    module, address, mode = match[1], int(match[2], 16), match[3]
    sizes = {(m.name, a): s for m in modules("usa") for _, _, s, a in m.symbols}
    size = sizes[(module, address)]
    result = exact_bytes(source, module, address, mode)
    if result is None:
        raise SystemExit("compile failed or unresolved reference")
    built, retail = result[1], differential.image_bytes(module, address, size)
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if mode == "thumb" else capstone.CS_MODE_ARM)
    step = 2 if mode == "thumb" else 4

    def lines(code):
        out = []
        for i in range(0, len(code), step):
            chunk = code[i : i + step]
            insn = next(md.disasm(chunk, address + i), None)
            out.append(f"{insn.mnemonic} {insn.op_str}" if insn else f".word {chunk.hex()}")
        return out

    a, b = lines(retail), lines(built)
    differing = 0
    for i in range(max(len(a), len(b))):
        x = a[i] if i < len(a) else ""
        y = b[i] if i < len(b) else ""
        raw_same = retail[i * step : i * step + step] == built[i * step : i * step + step]
        differing += not raw_same
        print(f"{'!' if not raw_same else ' '} {address + i * step:08x}  {x:<38} {y}")
    print(f"retail {len(retail)} bytes, rebuilt {len(built)} bytes, {differing} differing units")
    if built == retail:
        print("EXACT MATCH")


if __name__ == "__main__":
    main()
