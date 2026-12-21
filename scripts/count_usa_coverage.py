"""Count USA ARM9 symbol bytes covered by exact and behavior-tested sources."""

import csv
import re
from modules import modules, ROOT
from src_layout import find, nonmatching
from src_layout import build_stem


def main():
    sizes = {(m.name, a): size for m in modules("usa") for _, _, size, a in m.symbols}
    with (ROOT / "data/functions.tsv").open(encoding="utf-8") as stream:
        exact = [
            (row[1], int(row[2], 16))
            for row in csv.reader(stream, delimiter="\t")
            if row and row[0] == "usa"
        ]
    fuzzy = []
    for path in nonmatching("usa", "*.c*"):
        match = re.fullmatch(
            r"mw_calls_typed_size_(main|itcm|ov\d+)_(\w{8})_usa_(\w+)_(?:arm|thumb)", build_stem(path)
        )
        if path.suffix not in (".c", ".cpp"):
            continue
        if not match:
            raise ValueError(f"unrecognized source {path}")
        fuzzy.append((match[1], int(match[2], 16)))
    combined = exact + fuzzy
    if len(set(combined)) != len(combined):
        raise ValueError("duplicate function address in coverage")
    total = sum(sizes.values())
    for label, keys in (
        ("Byte-matched", exact),
        ("Fuzzy-only", fuzzy),
        ("Combined", combined),
    ):
        covered = sum(sizes[k] for k in keys)
        print(
            f"{label}: {covered:,}/{total:,} bytes ({covered / total:.4%}), {len(keys):,} functions"
        )


if __name__ == "__main__":
    main()
