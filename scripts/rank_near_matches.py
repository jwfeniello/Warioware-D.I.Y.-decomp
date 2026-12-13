"""Rank fuzzy USA sources by how close their compiled code is to retail.

For each source in differential_usa.tsv (and other fuzzy sources), compile it at
the retail address and compare word by word with the retail bytes. Same-length
results with few differing words are the cheapest to turn into byte matches.
Writes build/near_matches_usa.tsv sorted from closest to farthest.
"""

import csv
import re
from concurrent.futures import ProcessPoolExecutor
from modules import ROOT, modules
import differential
from src_layout import find, nonmatching


def score(row):
    module, address, size = row["module"], int(row["address"], 16), int(row["size"])
    thumb = row["source"].rsplit("_", 1)[-1].startswith("thumb")
    compiled, error = differential.compile_candidate(ROOT / row["source"], module, address, thumb)
    if compiled is None:
        return None
    code = compiled[1]
    retail = differential.image_bytes(module, address, size)
    step = 2 if thumb else 4
    same = sum(code[i : i + step] == retail[i : i + step] for i in range(0, min(len(code), size), step))
    words = size // step
    return {
        "module": module,
        "address": row["address"],
        "size": size,
        "built": len(code),
        "same_words": same,
        "differing_words": words - same + abs(len(code) - size) // step,
        "source": row["source"],
    }


def main():
    rows = list(csv.DictReader((ROOT / "data/differential_usa.tsv").open(encoding="utf-8"), delimiter="\t"))
    for path in nonmatching("usa", "*.c*"):
        match = re.fullmatch(r"mw_calls_typed_size_(main|itcm|ov\d+)_([0-9a-f]{8})_usa_\w+_(arm|thumb)", path.stem)
        if match:
            sizes = {(m.name, a): s for m in modules("usa") for _, _, s, a in m.symbols}
            rows.append({"module": match[1], "address": "0x" + match[2],
                         "size": sizes[(match[1], int(match[2], 16))],
                         "source": path.relative_to(ROOT).as_posix()})
    with ProcessPoolExecutor(3) as pool:
        results = [r for r in pool.map(score, rows) if r]
    results.sort(key=lambda r: (r["differing_words"], -r["size"]))
    with (ROOT / "build/near_matches_usa.tsv").open("w", newline="", encoding="utf-8") as stream:
        writer = csv.DictWriter(stream, list(results[0]), delimiter="\t")
        writer.writeheader()
        writer.writerows(results)
    exact = sum(r["differing_words"] == 0 for r in results)
    print(len(results), "ranked;", exact, "already byte-identical;",
          sum(0 < r["differing_words"] <= 5 for r in results), "within 5 words")


if __name__ == "__main__":
    main()
