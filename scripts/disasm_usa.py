"""Print a USA function's retail disassembly with literal-pool values resolved.

usage: python scripts/disasm_usa.py <module> <address>
"""

import sys
import capstone
from modules import modules
import differential


def main():
    module, address = sys.argv[1], int(sys.argv[2], 16)
    table = differential.function_table(module)
    if address not in table:
        raise SystemExit("unknown function")
    end, thumb = table[address]
    code = differential.image_bytes(module, address, end - address)
    md = capstone.Cs(
        capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if thumb else capstone.CS_MODE_ARM
    )
    print(f"{module} {address:#x} size {end - address} {'thumb' if thumb else 'arm'}")
    pools = set()
    for insn in md.disasm(code, address):
        note = ""
        if "[pc" in insn.op_str and insn.mnemonic.startswith("ldr"):
            try:
                offset = int(insn.op_str.split("#")[1].rstrip("]"), 0)
            except (IndexError, ValueError):
                offset = 0
            at = ((insn.address + (4 if thumb else 8)) & ~3) + offset
            pools.add(at)
            value = differential.image_bytes(module, at, 4)
            if value:
                v = int.from_bytes(value, "little")
                note = f"  ; ={v:#x}"
                if v in table or (v & ~1) in table:
                    note += " (function)"
        if insn.address in pools:
            print(f"{insn.address:08x}  .word {int.from_bytes(insn.bytes, 'little'):#x}")
            continue
        if insn.mnemonic in ("bl", "blx", "b") and insn.op_str.startswith("#"):
            target = int(insn.op_str[1:], 0)
            if not address <= target < end:
                note = "  ; call" if insn.mnemonic != "b" else "  ; tail call"
        print(f"{insn.address:08x}  {insn.mnemonic} {insn.op_str}{note}")


if __name__ == "__main__":
    main()
