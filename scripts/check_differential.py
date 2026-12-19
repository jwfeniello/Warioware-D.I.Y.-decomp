"""Re-run the generic retail comparison for every source listed in differential_usa.tsv."""

import argparse
import csv
import time
from multiprocessing import Pool
from modules import ROOT, modules
import differential


def check(row):
    started = time.time()
    print("start", row["module"], row["address"], flush=True)
    module, address = row["module"], int(row["address"], 16)
    thumb = row["source"].rsplit("_", 1)[-1].startswith("thumb")
    result = differential.compare(
        module, address, int(row["size"]), thumb, ROOT / row["source"], cases=int(row["cases"])
    )
    # The manifest stores coverage rounded to 3 decimals.
    ok = result["status"] == "pass" and result["coverage"] >= float(row["coverage"]) - 0.0006
    print("ok" if ok else "FAILED", row["module"], row["address"], f"{time.time() - started:.0f} s", flush=True)
    return row, ok, result


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--workers", type=int, default=7)
    args = parser.parse_args()
    with (ROOT / "data/differential_usa.tsv").open(encoding="utf-8") as stream:
        rows = list(csv.DictReader(stream, delimiter="\t"))
    sizes = {(m.name, a): s for m in modules("usa") for _, _, s, a in m.symbols}
    for row in rows:
        if sizes.get((row["module"], int(row["address"], 16))) != int(row["size"]):
            raise ValueError(f"{row['module']} {row['address']}: size does not match symbols")
    failures = []
    with Pool(args.workers) as pool:
        for row, ok, result in pool.imap_unordered(check, rows):
            if not ok:
                failures.append((row["module"], row["address"], result))
    if failures:
        for failure in failures:
            print("FAILED", *failure)
        raise SystemExit(1)
    print(len(rows), "differential comparisons passed")


if __name__ == "__main__":
    main()
