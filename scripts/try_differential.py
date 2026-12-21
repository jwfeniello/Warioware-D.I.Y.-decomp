"""Test one source file against retail and, when it passes, record it as a fuzzy source.

usage: python scripts/try_differential.py <source> [--promote]

The source's build name (data/sources.tsv, or the file name of a new
mw_calls_typed_size_<module>_<address>_usa_<Name>_<arm|thumb>.cpp) gives the
module, address and mode. Without --promote it only
reports the result, with the first difference from retail when it fails.
"""

import argparse
import csv
import re
import shutil
from pathlib import Path
from modules import ROOT, modules
import differential
import src_layout
from sweep_differential import MANIFEST, FIELDS, CASES, MIN_COVERAGE, counted
from src_layout import build_stem


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("source", type=Path)
    parser.add_argument("--promote", action="store_true")
    parser.add_argument("--cases", type=int, default=CASES)
    parser.add_argument("--level", help="fill,snapshot to test at one strength only, e.g. 64,8")
    parser.add_argument("--low-coverage-reason",
                        help="accept coverage below the gate for this function; recorded in differential_exceptions_usa.tsv")
    args = parser.parse_args()
    match = re.fullmatch(
        r"mw_calls_typed_size_(main|itcm|ov\d+)_([0-9a-f]{8})_usa_\w+_(arm|thumb)", build_stem(args.source)
    )
    if not match or args.source.suffix not in (".c", ".cpp"):
        raise SystemExit("name must be mw_calls_typed_size_<module>_<address>_usa_<Name>_<arm|thumb>.c[pp]")
    module, address, thumb = match[1], int(match[2], 16), match[3] == "thumb"
    sizes = {(m.name, a): s for m in modules("usa") for _, _, s, a in m.symbols}
    if (module, address) not in sizes:
        raise SystemExit(f"{module} {address:#x} is not a known USA function")
    size = sizes[(module, address)]
    levels = [tuple(int(x) for x in args.level.split(","))] if args.level else None
    result = differential.compare(
        module, address, size, thumb, args.source, cases=args.cases, levels=levels
    )
    print(result)
    if result["status"] != "pass":
        raise SystemExit(1)
    if result["coverage"] < MIN_COVERAGE and not args.low_coverage_reason:
        raise SystemExit(f"retail coverage {result['coverage']:.2f} is below {MIN_COVERAGE}")
    if not args.promote:
        return
    if re.search(r'#include\s+"build/', args.source.read_text(errors="replace")):
        raise SystemExit("promoted sources must not include headers from build/; inline them first")
    if (module, address) in counted():
        raise SystemExit("already counted")
    destination = src_layout.SRC / "usa" / src_layout.area(module, address) / "_nonmatching" / src_layout.build_name(args.source)
    destination.parent.mkdir(parents=True, exist_ok=True)
    if src_layout.relative(args.source) in src_layout._tables()[0]:
        destination = args.source   # already a registered source
    elif args.source.resolve() != destination.resolve():
        shutil.copyfile(args.source, destination)
        setup = differential.setup_path(args.source)
        if setup.exists():
            shutil.copyfile(setup, differential.setup_path(destination))
    existing = MANIFEST.exists()
    with MANIFEST.open("a", newline="", encoding="utf-8") as stream:
        writer = csv.DictWriter(stream, FIELDS, delimiter="\t")
        if not existing:
            writer.writeheader()
        writer.writerow(
            {
                "module": module,
                "address": f"0x{address:08x}",
                "size": size,
                "source": destination.relative_to(ROOT).as_posix(),
                "cases": args.cases,
                "pass": result["pass"],
                "partial": result["partial"],
                "skip": result["skip"],
                "coverage": f"{result['coverage']:.3f}",
                "fill": result["fill"],
                "snapshot": result["snapshot"],
            }
        )
    if result["coverage"] < MIN_COVERAGE:
        exceptions = ROOT / "data/differential_exceptions_usa.tsv"
        new = not exceptions.exists()
        with exceptions.open("a", encoding="utf-8") as stream:
            if new:
                stream.write("module\taddress\tcoverage\treason\n")
            stream.write(f"{module}\t0x{address:08x}\t{result['coverage']:.3f}\t{args.low_coverage_reason}\n")
    moved = src_layout.tidy()   # a copy under its build name gets a readable name
    print("promoted", moved.get(destination.relative_to(ROOT).as_posix(), (destination.relative_to(ROOT).as_posix(),))[0])


if __name__ == "__main__":
    main()
