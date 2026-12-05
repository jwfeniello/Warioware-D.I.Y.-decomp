"""Run decomp-permuter over near-miss fuzzy USA sources and keep verified byte matches.

usage: python scripts/permute_batch.py --objdump <arm-none-eabi-objdump.exe>
           [--max-diff 30] [--minutes 10] [--parallel 3] [--limit N]

For each fuzzy source (closest first, from build/near_matches_usa.tsv):
1. C++ sources are converted to C when that is mechanical (extern "C" blocks,
   struct tags used without `struct`). The C version is kept only if it
   compiles to the same bytes as the original, so the search starts from an
   equivalent program.
2. A permuter directory is prepared (scripts/permute_setup.py) and the
   permuter runs for a fixed time.
3. A zero-score result is accepted only if it compiles to the exact retail
   bytes and passes the retail behavior comparison. Accepted files are copied
   to build/permute/accepted/ for scripts/promote_exact.py.
"""

import argparse
import csv
import os
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from modules import ROOT
from promote_exact import exact_bytes
import differential

PERMUTER = ROOT / "tools/decomp-permuter"
ACCEPTED = ROOT / "build/permute/accepted"
BASH = r"C:\Program Files\Git\bin\bash.exe"
CPP = str(ROOT / "tools/python/ziglang/zig.exe") + " cc -E -x c"


def to_c(text):
    """Mechanical C++ to C: drop extern "C" wrappers, typedef struct tags."""
    out, i = [], 0
    while i < len(text):
        block = re.match(r'extern\s+"C"\s*\{', text[i:])
        if block:
            depth, j = 1, i + block.end()
            while j < len(text) and depth:
                depth += {"{": 1, "}": -1}.get(text[j], 0)
                j += 1
            out.append(text[i + block.end() : j - 1])
            i = j
            continue
        out.append(text[i])
        i += 1
    text = "".join(out)
    text = re.sub(r'extern\s+"C"\s+', "", text)
    tags = sorted(set(re.findall(r"\bstruct\s+(\w+)\s*\{", text)))
    if tags:
        text = "".join(f"typedef struct {t} {t};\n" for t in tags) + text
    if re.search(r"\b(class|template|namespace|static_cast|reinterpret_cast|dynamic_cast|operator|::|&\s*\w+\s*[,)=])", text):
        return None
    return text


def prepare(row, objdump):
    module, address = row["module"], int(row["address"], 16)
    source = ROOT / row["source"]
    work = ROOT / "build/permute/src" / f"{module}_{address:08x}"
    work.mkdir(parents=True, exist_ok=True)
    mode = "thumb" if source.stem.endswith("_thumb") else "arm"
    stem = re.sub(r"_(arm|thumb)$", "", source.stem) + f"_{mode}"
    c_path = work / (stem + ".c")
    if source.suffix == ".c":
        shutil.copyfile(source, c_path)
    else:
        text = to_c(source.read_text(errors="replace"))
        if text is None:
            return None, "not mechanically convertible to C"
        c_path.write_text(text)
        original = exact_bytes(source, module, address, mode)
        try:
            converted = exact_bytes(c_path, module, address, mode)
        except Exception:
            converted = None
        if original is None or converted is None or original[1] != converted[1]:
            return None, "C version compiles differently"
    subprocess.run([sys.executable, str(ROOT / "scripts/permute_setup.py"), str(c_path), objdump],
                   check=True, capture_output=True)
    return ROOT / "build/permute" / f"{module}_{address:08x}", c_path


def permute(folder, minutes):
    env = dict(os.environ, PERMUTER_CPP=CPP, PERMUTER_BASH=BASH)
    relative = os.path.relpath(folder, PERMUTER).replace("\\", "/")
    try:
        subprocess.run([sys.executable, "permuter.py", relative, "--stop-on-zero", "-j2"],
                       cwd=PERMUTER, env=env, timeout=minutes * 60,
                       stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    except subprocess.TimeoutExpired:
        pass
    return sorted(folder.glob("output-0-*"))


def accept(row, c_path, outputs):
    module, address, size = row["module"], int(row["address"], 16), int(row["size"])
    mode = "thumb" if c_path.stem.endswith("_thumb") else "arm"
    retail = differential.image_bytes(module, address, size)
    for out in outputs:
        candidate = c_path.parent / ("permuted_" + c_path.name)
        candidate = c_path.parent / c_path.name.replace("_usa_", "_usa_Permuted", 1)
        shutil.copyfile(out / "source.c", candidate)
        result = exact_bytes(candidate, module, address, mode)
        if result is None or result[1] != retail:
            continue
        check = subprocess.run([sys.executable, str(ROOT / "scripts/try_differential.py"), str(candidate), "--cases", "40"],
                               capture_output=True, text=True)
        if check.returncode != 0:
            continue
        ACCEPTED.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(candidate, ACCEPTED / c_path.name)
        return "EXACT"
    return "no zero-score result" if not outputs else "zero score but not exact or not passing"


def run_one(row, objdump, minutes):
    label = f"{row['module']} {row['address']} ({row['differing_words']} words)"
    try:
        folder, c_path = prepare(row, objdump)
        if folder is None:
            return f"{label}: skipped, {c_path}"
        if exact_bytes(c_path, row["module"], int(row["address"], 16), "arm") and \
                exact_bytes(c_path, row["module"], int(row["address"], 16), "arm")[1] == \
                differential.image_bytes(row["module"], int(row["address"], 16), int(row["size"])):
            ACCEPTED.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(c_path, ACCEPTED / c_path.name)
            return f"{label}: EXACT already"
        return f"{label}: {accept(row, c_path, permute(folder, minutes))}"
    except Exception as error:
        return f"{label}: error {error!r}"


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--objdump", required=True)
    parser.add_argument("--max-diff", type=int, default=30)
    parser.add_argument("--minutes", type=float, default=10)
    parser.add_argument("--parallel", type=int, default=3)
    parser.add_argument("--limit", type=int, default=0)
    args = parser.parse_args()
    rows = [r for r in csv.DictReader((ROOT / "build/near_matches_usa.tsv").open(encoding="utf-8"), delimiter="\t")
            if 1 <= int(r["differing_words"]) <= args.max_diff and (ROOT / r["source"]).exists()]
    done = {p.name.split("_usa_")[0] for p in ACCEPTED.glob("*.c")} if ACCEPTED.exists() else set()
    rows = [r for r in rows if f"mw_calls_typed_size_{r['module']}_{r['address'][2:]}" not in done]
    if args.limit:
        rows = rows[: args.limit]
    print(len(rows), "candidates", flush=True)
    with ThreadPoolExecutor(args.parallel) as pool:
        for line in pool.map(lambda r: run_one(r, args.objdump, args.minutes), rows):
            print(line, flush=True)


if __name__ == "__main__":
    main()
