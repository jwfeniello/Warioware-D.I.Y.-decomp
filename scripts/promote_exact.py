"""Move a fuzzy USA source that now compiles to the exact retail bytes into the byte-matched set.

usage: python scripts/promote_exact.py <source> [<source> ...]

The source must compile, under the same flags verify.py uses, to exactly the
retail bytes at its address. It is copied to src/exact/usa, listed in
exact_usa_matches.tsv, and removed from the fuzzy set (its file, setup and
manifest row). Run verify.py and index_matches.py afterwards so functions.tsv
counts it.
"""

import csv
import re
import shutil
import sys
from pathlib import Path
from tempfile import TemporaryDirectory
from modules import ROOT, modules
from verify import compile_c, address_functions, resolve_at, module_memory
from runtime_calls import bind_runtime
import differential
from src_layout import find, nonmatching
from src_layout import build_stem, build_name, build_copy
import src_layout

FIELDS = ["region", "module", "symbol", "address", "mode", "size", "implementation"]
EXACT = ROOT / "src/exact/usa"
MANIFEST = ROOT / "data/matches" / "exact_usa_matches.tsv"
FUZZY = ROOT / "data/differential_usa.tsv"
FUZZY_FIELDS = "module address size source cases pass partial skip coverage fill snapshot".split()


def exact_bytes(path, module, address, mode):
    """Compile as verify.py would and return (implementation, bytes) or None."""
    key = f"{module}_{address:08x}_usa"
    with TemporaryDirectory() as folder:
        obj = compile_c(path, mode, Path(folder) / "x.o", True)
        functions = address_functions(obj)
    names = [n for n in functions if n.startswith(key)]
    if len(names) != 1:
        return None
    # Literals naming the file's own constant data resolve only to identical retail data.
    code = resolve_at(bind_runtime(names[0], functions[names[0]]), address,
                      module_memory(differential.module_image(module)))
    return (names[0], code) if code is not None else None


def main():
    symbols = {(m.name, a): (n, mode, size) for m in modules("usa") for n, mode, size, a in m.symbols}
    rows = list(csv.DictReader(MANIFEST.open(encoding="utf-8"), delimiter="\t")) if MANIFEST.exists() else []
    fuzzy = list(csv.DictReader(FUZZY.open(encoding="utf-8"), delimiter="\t"))
    stems = {}
    for arg in sys.argv[1:]:
        source = Path(arg)
        match = re.fullmatch(r"mw_calls_typed_size_(main|itcm|ov\d+)_([0-9a-f]{8})_usa_\w+_(arm|thumb)", build_stem(source))
        if not match:
            print("skip, bad name:", source)
            continue
        # The name block belongs to build copies only; adopting the file would fail after it was moved.
        if build_name(source) != source.name and "/* NAMES BEGIN" in source.read_text(encoding="utf-8", errors="replace"):
            print("skip, carries a name block of its own:", source)
            continue
        module, address, mode = match[1], int(match[2], 16), match[3]
        symbol, symbol_mode, size = symbols[(module, address)]
        retail = differential.image_bytes(module, address, size)
        # Drafts are named for -O4,s, the game's option; the libraries were built with -O4,p.
        prefixes = ["mw_calls_typed_size_exact_", "mw_calls_typed_exact_"]
        if module == "ov030" or module == "main" and address >= 0x2050000:
            prefixes.reverse()
            prefixes += ["mw_calls_typed_sp1p2_exact_",      # CPS_Startup's compiler release
                         "mw_calls_typed_cw12p3_exact_",     # the CRYPTO library's
                         "mw_calls_typed_backend_wholefile_exact_"]  # std::string
        with TemporaryDirectory() as folder:
            for prefix in prefixes:
                trial = Path(folder) / build_name(source).replace("mw_calls_typed_size_", prefix, 1)
                shutil.copyfile(build_copy(source), trial)
                result = exact_bytes(trial, module, address, mode)
                if result is not None and result[1] == retail:
                    break
            else:
                print("not exact:", source.name)
                continue
        implementation = result[0]
        EXACT.mkdir(parents=True, exist_ok=True)
        destination = EXACT / trial.name
        # The stem pattern for fuzzy sources no longer matches, so it is not counted twice.
        # The copy carries its build name and name block; tidy() below takes it in.
        shutil.copyfile(build_copy(source), destination)
        # A draft that already has a readable file name keeps it.
        if build_name(source) != source.name:
            stems[src_layout.relative(destination)] = source.stem
        rows.append(dict(region="usa", module=module, symbol=symbol, address=hex(address),
                         mode=symbol_mode, size=size, implementation=implementation))
        relative = source.resolve().relative_to(ROOT).as_posix() if source.resolve().is_relative_to(ROOT) else None
        kept = []
        for row in fuzzy:
            if (row["module"], int(row["address"], 16)) == (module, address):
                old = ROOT / row["source"]
                setup = differential.setup_path(old)
                for path in (old, setup):
                    if path.exists():
                        path.unlink()
                continue
            kept.append(row)
        fuzzy = kept
        for other in nonmatching("usa", f"mw_calls_typed_size_{module}_{address:08x}_usa_*"):
            other.unlink()
        print("exact:", destination.relative_to(ROOT).as_posix(), relative or "")
    with MANIFEST.open("w", newline="", encoding="utf-8") as stream:
        writer = csv.DictWriter(stream, FIELDS, delimiter="\t")
        writer.writeheader()
        writer.writerows(rows)
    with FUZZY.open("w", newline="", encoding="utf-8") as stream:
        writer = csv.DictWriter(stream, FUZZY_FIELDS, delimiter="\t")
        writer.writeheader()
        writer.writerows(fuzzy)
    src_layout.tidy(stems=stems)


if __name__ == "__main__":
    main()
