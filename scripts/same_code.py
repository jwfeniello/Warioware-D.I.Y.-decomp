"""Check that edited sources still compile to the same code as the last verify run.

Readability edits (names, struct types, comments) must not change a matched
function. This compiles each given source and compares every function's
code and relocations with the object `scripts/verify.py` left in
build/matching. Run verify.py afterwards for the full ROM check.

    python scripts/same_code.py src/usa/main/script/run_script_command.cpp [...]

A file with no object there yet (new, renamed or split) is compared with the
retail code instead: every function whose link name carries an address must
give the bytes at that address. `--retail` does that for all the files given.
"""
import re
import sys
import tempfile
from pathlib import Path

from modules import ROOT, modules
from runtime_calls import bind_runtime
from src_layout import build_name, build_stem
from verify import address_functions, compile_c, functions_in_object, module_memory, resolve_at


def code_of(obj, name):
    if name.startswith(("mw_calls", "clang_calls")):
        return address_functions(obj)
    return functions_in_object(obj)


def retail_differences(source, obj):
    """(functions checked, names that differ from the retail code at their address)."""
    region = "eur" if "_eur_" in build_name(source) else "usa"
    parts = {m.name: m for m in modules(region)}
    sizes = {(m.name, a): size for m in parts.values() for _, _, size, a in m.symbols}
    checked, wrong = 0, []
    for name, code in address_functions(obj).items():
        found = re.match(r"(main|itcm|ov\d{3})_([0-9a-f]{8})_" + region, name)
        if not found:
            continue
        part, address = parts[found[1]], int(found[2], 16)
        size = sizes.get((found[1], address))
        built = resolve_at(bind_runtime(name, code), address, module_memory(part))
        checked += 1
        if size is None or built != module_memory(part)(address, size):
            wrong.append(name)
    return checked, wrong


def main(paths):
    bad = 0
    retail = "--retail" in paths
    paths = [p for p in paths if p != "--retail"]
    with tempfile.TemporaryDirectory() as tmp:
        for p in map(Path, paths):
            p = p.resolve()
            stem = build_stem(p)
            old = ROOT / "build/matching" / (stem + ".o")
            new = Path(tmp) / (stem + ".o")
            mode = stem.rsplit("_", 1)[-1]
            try:
                compile_c(p, mode, new, quiet=True)
            except Exception as e:
                print(f"{p.name}: compile failed ({e.__class__.__name__})")
                bad += 1
                continue
            if retail or not old.is_file():
                count, wrong = retail_differences(p, new)
                bad += bool(wrong) or not count
                print(f"{p.name}: same as retail ({count} function(s))" if count and not wrong else
                      f"{p.name}: DIFFERENT from retail: {' '.join(wrong) or 'no function found'}")
                continue
            before, after = code_of(old, build_name(p)), code_of(new, build_name(p))
            if before == after:
                print(f"{p.name}: same ({len(after)} function(s))")
            else:
                bad += 1
                for k in sorted(set(before) | set(after)):
                    if before.get(k) != after.get(k):
                        print(f"{p.name}: DIFFERENT {k}")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main(sys.argv[1:])
