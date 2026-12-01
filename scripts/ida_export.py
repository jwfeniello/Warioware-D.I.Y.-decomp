"""Run inside IDA after importing the main ARM9 and TCM function maps."""
import ida_auto
import ida_hexrays
import ida_loader
import ida_lines
import ida_pro
import idautils
from pathlib import Path

def export():
    ida_auto.auto_wait()
    database = Path(ida_loader.get_path(ida_loader.PATH_TYPE_IDB))
    assert ida_hexrays.init_hexrays_plugin()
    out = database.with_suffix(".pseudocode.c")
    errors = database.with_suffix(".skipped.txt")
    with out.open("w", encoding="utf-8") as listing, errors.open("w", encoding="utf-8") as skipped:
        for address in idautils.Functions():
            try:
                routine = ida_hexrays.decompile(address)
                body = "\n".join(ida_lines.tag_remove(line.line) for line in routine.get_pseudocode())
                listing.write(f"// {address:08x}\n{body}\n\n")
            except Exception as exc:
                skipped.write(f"{address:08x} {exc}\n")

try:
    export()
except Exception:
    import traceback
    traceback.print_exc()
    ida_pro.qexit(1)
ida_pro.qexit(0)

