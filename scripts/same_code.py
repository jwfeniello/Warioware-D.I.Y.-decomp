"""Check that edited sources still compile to the same code as the last verify run.

Readability edits (names, struct types, comments) must not change a matched
function. This compiles each given source and compares every function's
code and relocations with the object `scripts/verify.py` left in
build/matching. Run verify.py afterwards for the full ROM check.

    python scripts/same_code.py src/exact/usa/mw_calls_..._arm.cpp [...]
"""
import sys
import tempfile
from pathlib import Path

from modules import ROOT
from verify import address_functions, compile_c, functions_in_object


def code_of(obj, name):
    if name.startswith(("mw_calls", "clang_calls")):
        return address_functions(obj)
    return functions_in_object(obj)


def main(paths):
    bad = 0
    with tempfile.TemporaryDirectory() as tmp:
        for p in map(Path, paths):
            p = p.resolve()
            old = ROOT / "build/matching" / (p.stem + ".o")
            if not old.is_file():
                print(f"{p.name}: no previous object (run verify.py first)")
                bad += 1
                continue
            new = Path(tmp) / (p.stem + ".o")
            mode = p.stem.rsplit("_", 1)[-1]
            try:
                compile_c(p, mode, new, quiet=True)
            except Exception as e:
                print(f"{p.name}: compile failed ({e.__class__.__name__})")
                bad += 1
                continue
            before, after = code_of(old, p.name), code_of(new, p.name)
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
