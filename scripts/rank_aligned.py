"""Rank fuzzy USA sources by aligned instruction distance to retail.

Writes build/aligned_matches_usa.tsv with each source's size, aligned
differing-instruction count and bytes gained per differing instruction, best
first. Use it to pick byte-matching work with the most coverage per effort.
"""

import csv
import difflib
import re
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
from modules import ROOT, modules
import differential
from promote_exact import exact_bytes
from diff_exact import disassemble
from src_layout import find, nonmatching


def score(path):
    match = re.fullmatch(r"mw_calls_typed_size_(main|itcm|ov\d+)_([0-9a-f]{8})_usa_\w+_(arm|thumb)", path.stem)
    if not match:
        return None
    module, address, mode = match[1], int(match[2], 16), match[3]
    sizes = {(m.name, a): s for m in modules("usa") for _, _, s, a in m.symbols}
    size = sizes.get((module, address))
    try:
        result = exact_bytes(path, module, address, mode)
    except Exception:
        return None
    if result is None or size is None:
        return None
    thumb = mode == "thumb"
    a = [t for _, _, t in disassemble(differential.image_bytes(module, address, size), address, thumb)]
    b = [t for _, _, t in disassemble(result[1], address, thumb)]
    differing = sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in
                    difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes() if tag != "equal")
    return {"module": module, "address": f"0x{address:08x}", "size": size, "built": len(result[1]),
            "differing": differing, "bytes_per_fix": round(size / max(differing, 1), 1),
            "source": path.relative_to(ROOT).as_posix()}


def main():
    paths = nonmatching("usa", "*.c*")
    paths = [p for p in paths if "setups" not in p.parts and p.suffix in (".c", ".cpp")]
    with ProcessPoolExecutor(3) as pool:
        rows = [r for r in pool.map(score, paths) if r]
    rows.sort(key=lambda r: (-r["bytes_per_fix"], -r["size"]))
    with (ROOT / "build/aligned_matches_usa.tsv").open("w", newline="", encoding="utf-8") as stream:
        writer = csv.DictWriter(stream, list(rows[0]), delimiter="\t")
        writer.writeheader()
        writer.writerows(rows)
    print(len(rows), "ranked")


if __name__ == "__main__":
    main()
