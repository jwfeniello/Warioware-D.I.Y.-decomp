"""Build a USA ROM that runs the fuzzy (behavior-tested, not byte-matched) sources.

usage: python scripts/build_fuzzy_rom.py

Every source under src/nonmatching/usa is compiled and placed at its retail
address in a copy of orig/usa/game.nds, as long as it fits the retail function's
size; the rest of the slot is zero-filled. Sources that compile larger than the
retail function are left as retail code and reported. The ROM is written to
build/matching/usa_fuzzy.nds and a per-function report to
build/matching/usa_fuzzy_report.tsv.
"""

import csv
import re
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from modules import ROOT, modules
from verify import rom_offsets
import differential
from src_layout import find, nonmatching
from src_layout import build_stem


def main():
    rom = bytearray((ROOT / "orig/usa/game.nds").read_bytes())
    parts = {m.name: m for m in modules("usa")}
    offsets = rom_offsets(rom, parts)
    sizes = {(m.name, a): s for m in parts.values() for _, _, s, a in m.symbols}
    jobs = {}
    for path in nonmatching("usa", "*.c*"):
        match = re.fullmatch(r"mw_calls_typed_size_(main|itcm|ov\d+)_([0-9a-f]{8})_usa_\w+_(arm|thumb)", build_stem(path))
        if match:
            jobs.setdefault((match[1], int(match[2], 16)), (path, match[3]))

    def build(item):
        (module, address), (path, mode) = item
        result, error = differential.compile_candidate(path, module, address, mode == "thumb")
        return module, address, path, result, error

    rows = []
    with ThreadPoolExecutor(4) as pool:
        for module, address, path, result, error in pool.map(build, jobs.items()):
            size = sizes[(module, address)]
            if result is None:
                rows.append((module, address, size, -1, "failed: " + error, path.name))
                continue
            code = result[1]
            if len(code) > size:
                rows.append((module, address, size, len(code), "too_big", path.name))
                continue
            offset = offsets[module] + address - parts[module].base
            rom[offset:offset + size] = code + bytes(size - len(code))
            rows.append((module, address, size, len(code), "spliced", path.name))

    out = ROOT / "build/matching"
    out.mkdir(parents=True, exist_ok=True)
    (out / "usa_fuzzy.nds").write_bytes(rom)
    with (out / "usa_fuzzy_report.tsv").open("w", newline="") as stream:
        writer = csv.writer(stream, delimiter="\t")
        writer.writerow(["module", "address", "retail_size", "compiled_size", "status", "source"])
        for row in sorted(rows):
            writer.writerow([row[0], hex(row[1]), *row[2:]])
    print(dict(Counter(r[4] for r in rows)))
    print("spliced bytes", sum(r[2] for r in rows if r[4] == "spliced"), "of", sum(r[2] for r in rows))


if __name__ == "__main__":
    main()
