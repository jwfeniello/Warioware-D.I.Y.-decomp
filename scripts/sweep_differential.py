"""Test existing candidate sources for uncounted USA functions against retail behavior.

Each uncounted function's candidate files are deduplicated by content and
compiled under the fuzzy-source name they would be published as. A candidate
that survives a short screen gets the full comparison from differential.py.
Passing sources are copied to src/nonmatching/usa/differential and recorded in
differential_usa.tsv with their case counts and retail code coverage.
"""

import argparse
import csv
import hashlib
import os
import re
import shutil
import sys
import tempfile
from multiprocessing import Pool
from pathlib import Path
from modules import ROOT, modules
import differential
from src_layout import legacy_destination, nonmatching
from src_layout import build_stem

MANIFEST = ROOT / "data/differential_usa.tsv"
FIELDS = ["module", "address", "size", "source", "cases", "pass", "partial", "skip", "coverage", "fill", "snapshot"]
SCREEN = 10
CASES = 80
MIN_COVERAGE = 0.6


def counted():
    keys = set()
    with (ROOT / "data/functions.tsv").open(encoding="utf-8") as stream:
        for row in csv.reader(stream, delimiter="\t"):
            if row and row[0] == "usa":
                keys.add((row[1], int(row[2], 16)))
    for path in nonmatching("usa"):
        match = re.fullmatch(
            r"mw_calls_typed_size_(main|itcm|ov\d+)_(\w{8})_usa_\w+_(?:arm|thumb)", build_stem(path)
        )
        if match and path.suffix in (".c", ".cpp"):
            keys.add((match[1], int(match[2], 16)))
    return keys


def remaining():
    done = counted()
    return [
        (m.name, a, size, mode == "thumb")
        for m in modules("usa")
        for _, mode, size, a in m.symbols
        if (m.name, a) not in done
    ]


def candidates():
    found = {}
    pattern = re.compile(r"(main|itcm|ov\d{3})_([0-9a-f]{8})_usa")
    for top in ("src", "build"):
        for folder, _, files in os.walk(ROOT / top):
            if {"nonmatching", "_nonmatching", "_older", "asm_transcriptions", "handwork", "asm"} & set(Path(folder).parts):
                continue
            for name in files:
                if not name.endswith((".c", ".cpp")):
                    continue
                for m in pattern.finditer(name):
                    found.setdefault((m[1], int(m[2], 16)), []).append(Path(folder) / name)
    return found


def final_name(path, module, address, thumb):
    key = f"{module}_{address:08x}_usa_"
    tail = path.stem.split(key, 1)[1] if key in path.stem else "candidate"
    tail = re.sub(r"_(arm|thumb)$", "", tail)
    tail = re.sub(r"\W", "_", tail) or "candidate"
    mode = "thumb" if thumb else "arm"
    return f"mw_calls_typed_size_{key}{tail}_tested_{mode}{path.suffix}"


def test_function(job):
    module, address, size, thumb, paths = job
    seen = set()
    log = []
    with tempfile.TemporaryDirectory() as folder:
        for path in paths:
            try:
                text = path.read_bytes()
            except OSError:
                continue
            digest = hashlib.sha256(text + path.suffix.encode()).digest()
            if digest in seen:
                continue
            seen.add(digest)
            name = final_name(path, module, address, thumb)
            staged = Path(folder) / name
            staged.write_bytes(text)
            try:
                quick = differential.compare(module, address, size, thumb, staged, cases=SCREEN)
                if quick["status"] != "pass":
                    log.append((path.name, quick.get("reason")))
                    continue
                full = differential.compare(module, address, size, thumb, staged, cases=CASES)
            except Exception as error:  # a candidate must never stop the sweep
                log.append((path.name, f"error {error!r}"))
                continue
            if full["status"] != "pass":
                log.append((path.name, full.get("reason")))
                continue
            if full["coverage"] < MIN_COVERAGE:
                log.append((path.name, f"coverage {full['coverage']:.2f}"))
                continue
            # Passing drafts go to their area's _nonmatching folder.
            out = legacy_destination(Path("src/usa/nonmatching") / name)[0] / name
            out.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(staged, out)
            return {
                "module": module,
                "address": f"0x{address:08x}",
                "size": size,
                "source": out.relative_to(ROOT).as_posix(),
                "cases": CASES,
                "pass": full["pass"],
                "partial": full["partial"],
                "skip": full["skip"],
                "coverage": f"{full['coverage']:.3f}",
                "fill": full["fill"],
                "snapshot": full["snapshot"],
            }, log, job
    return None, log, job


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--workers", type=int, default=7)
    parser.add_argument("--limit", type=int, default=0)
    parser.add_argument("--largest", action="store_true")
    args = parser.parse_args()
    found = candidates()
    jobs = [(m, a, s, t, found[(m, a)]) for m, a, s, t in remaining() if (m, a) in found]
    jobs.sort(key=lambda j: -j[2] if args.largest else j[2])
    if args.limit:
        jobs = jobs[: args.limit]
    print(len(jobs), "functions with candidates", flush=True)
    existing = MANIFEST.exists()
    with MANIFEST.open("a", newline="", encoding="utf-8") as stream, open(
        ROOT / "build/differential_sweep.log", "a", encoding="utf-8"
    ) as log_stream:
        writer = csv.DictWriter(stream, FIELDS, delimiter="\t")
        if not existing:
            writer.writeheader()
        passed = 0
        with Pool(args.workers, maxtasksperchild=4) as pool:
            for row, log, job in pool.imap_unordered(test_function, jobs):
                for name, reason in log:
                    log_stream.write(f"{job[0]}\t{job[1]:#x}\t{name}\t{reason}\n")
                log_stream.flush()
                if row:
                    writer.writerow(row)
                    stream.flush()
                    passed += 1
                    print("pass", row["module"], row["address"], row["size"], row["coverage"], flush=True)
                else:
                    print("none", job[0], hex(job[1]), job[2], flush=True)
        print(passed, "functions passed", flush=True)
    import src_layout
    src_layout.tidy()   # passing drafts get readable names; the manifest follows


if __name__ == "__main__":
    main()
