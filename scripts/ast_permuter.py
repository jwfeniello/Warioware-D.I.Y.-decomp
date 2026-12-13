"""Search plausible C syntax-tree variants and keep only byte-identical functions."""
import argparse
import copy
import csv
import json
import os
import random
import re
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

from compiler_feedback import opt_tag, save
from line_matches import mismatch_lines, source_lines
from m2c_matches import COLUMNS, compile_subset, emit
from m2c_sweep import EXTRA
from modules import ROOT, modules
from refine_matches import score_batch
from sdk_matches import other_claims
from verify import mw_optimization, mw_version, resolve_at

sys.path.insert(0, str(ROOT / "tools/decomp-permuter"))
from src import ast_util
from src.randomizer import RANDOMIZATION_PASSES, RandomizationFailure, Region, get_randomization_region

WEIGHTS = {
    "temp_for_expr": 10, "expand_expr": 7, "reorder_decls": 6,
    "reorder_stmts": 8, "commutative": 4, "add_sub": 2,
    "condition": 2, "reverse_cond": 2, "compound_assignment": 3,
    "inequalities": 2, "struct_ref": 2, "split_assignment": 3,
    "chain_assignment": 3, "long_chain_assignment": 2,
}
PASSES = [p for p in RANDOMIZATION_PASSES if p.__name__[5:] in WEIGHTS]
ODDS = [WEIGHTS[p.__name__[5:]] for p in PASSES]


def parse_function(source, headers, seed, wanted, name):
    row, body = seed["row"], seed["body"]
    marker = "typedef int AST_Permuter_Header_End;"
    text = emit(headers, {name: (row, body, seed["decls"], wanted)})[0]
    source.write_text(text.rsplit(body, 1)[0] + marker + "\n" + body + "\n")
    cw = ROOT / "tools/cw/mwccarm"
    out = source.with_suffix(".i")
    subprocess.run([cw / mw_version(source.name) / "mwccarm.exe", "-E", "-lang", "c99",
                    "-gccext,on", source, "-o", out], env=dict(os.environ, LM_LICENSE_FILE=str(cw / "license.dat")),
                   check=True, capture_output=True)
    expanded = re.sub(r"^\s*#[^\n]*", "", out.read_text(), flags=re.M)
    tree = ast_util.parse_c(expanded)
    fn, index = ast_util.extract_fn(tree, name)
    ast_util.normalize_ast(fn, tree)
    if len(wanted) < 180 or seed["score"] > 0.20:
        return tree, index, ()
    # Compile the pretty-printed function so DWARF and AST coordinates refer
    # to the same lines after macro expansion and source normalization.
    rendered = ast_util.to_c(fn)
    item = {name: (row, rendered, seed["decls"], wanted)}
    flags = ["-g", mw_optimization(source.name), *EXTRA]
    objs = compile_subset(source, headers, item, row[4], flags)
    if name not in objs:
        return tree, index, ()
    addr = int(row[3], 16)
    data = resolve_at(objs[name], addr)
    if not data:
        return tree, index, ()
    mapping = source_lines(source.with_suffix(".o"), name)
    _, hot = mismatch_lines(data, wanted, row[4], mapping, emit(headers, item)[1][0][0], addr)
    prefix = expanded.split(marker, 1)[0] + marker + "\n"
    tree = ast_util.parse_c(prefix + rendered)
    fn, index = ast_util.extract_fn(tree, name)
    ast_util.normalize_ast(fn, tree)
    origin = prefix.count("\n") + 1
    return tree, index, tuple(sorted(origin + n for n in hot if n >= 0))


def mutate(tree, index, parent, rng, hot):
    trial = copy.copy(tree)
    trial.ext = tree.ext.copy()
    fn = trial.ext[index] = copy.deepcopy(parent)
    indices = ast_util.compute_node_indices(fn)
    region = get_randomization_region(fn, indices, rng)
    if hot and rng.random() < 0.75:
        line, radius = rng.choice(hot), rng.choice((1, 2, 4))
        nearby = [node for node in indices.starts
                  if getattr(node, "coord", None) and abs(node.coord.line - line) <= radius
                  and type(node).__name__ not in ("FuncDef", "Compound", "If", "Switch", "While", "For", "DoWhile")]
        if nearby:
            region = Region(min(indices.starts[n] for n in nearby) - 1,
                            max(indices.ends[n] for n in nearby) + 1, indices)
    for transform in rng.choices(PASSES, weights=ODDS, k=15):
        try:
            transform(fn, trial, indices, region, rng)
            return fn
        except RandomizationFailure:
            pass
    return None


def search(args):
    entry, wanted, rounds, width, salt = args
    doc = json.loads((ROOT / entry["file"]).read_text())
    addr = int(entry["addr"], 16)
    seed = min((s for s in doc["candidates"] if int(s["row"][3], 16) == addr),
               key=lambda s: s["score"])
    headers = doc["structs"]
    row = seed["row"]
    region, module, _, _, mode, _, name = row
    temp = ROOT / "build/ast-permuter" / str(os.getpid())
    temp.mkdir(parents=True, exist_ok=True)
    recipe = opt_tag(seed)
    path = temp / f"mw_calls_typed_{recipe}ast_trial_{mode}.c"
    filename = f"mw_calls_typed_{recipe}{module}_{addr:08x}_{region}_ast_{mode}.c"
    try:
        tree, index, hot = parse_function(path, headers, seed, wanted, name)
    except Exception as exc:
        return row, 0, None, f"parse {exc}"
    rng = random.Random(addr + salt)
    base = tree.ext[index]
    best = [(seed["score"], base)]
    tried = {seed["body"]}
    compiled = 0
    texts = {}
    for level in range(rounds):
        trials = {}
        nodes = {}
        for _ in range(width * 4):
            parent = base if not level or rng.random() < 0.30 else rng.choice(best)[1]
            try:
                fn = mutate(tree, index, parent, rng, hot)
                if fn is None:
                    continue
                body = ast_util.to_c(fn)
            except (AssertionError, KeyError, TypeError, ValueError, IndexError):
                continue
            if body in tried:
                continue
            tried.add(body)
            key = f"{name}_p{len(trials)}"
            renamed = re.sub(r"\b" + re.escape(name) + r"\b", key, body, count=1)
            trials[key] = (row, renamed, seed["decls"], wanted)
            nodes[key] = fn
            texts[key] = body
            if len(trials) == width:
                break
        scored = list(score_batch(path, headers, trials, mode))
        compiled += len(scored)
        for key, score in scored:
            if score == 0:
                clean = texts[key]
                ident = f"{module}_{addr:08x}_{region}_ast"
                clean = re.sub(r"\b" + re.escape(name) + r"\b", ident, clean, count=1)
                record = row[:-1] + [ident]
                item = {ident: (record, clean, seed["decls"], wanted)}
                if list(score_batch(path, headers, item, mode)) == [(ident, 0)]:
                    return record, compiled, (filename, emit(headers, item)[0]), ""
            if score < best[0][0]:
                save("ast", seed, headers, texts[key], seed["decls"], score)
            if not any(abs(score - s) < 1e-12 for s, _ in best):
                best.append((score, nodes[key]))
                best = sorted(best, key=lambda x: x[0])[:4]
    return row, compiled, None, ""


def write_match(row, result):
    name, source = result
    dest = ROOT / "src/ast_permuter" / row[0]
    dest.mkdir(parents=True, exist_ok=True)
    (dest / name).write_text(source)
    manifest = ROOT / "data/matches" / f"ast_permuter_{row[0]}_matches.tsv"
    new = not manifest.exists()
    with manifest.open("a", newline="") as stream:
        writer = csv.writer(stream, delimiter="\t", lineterminator="\n")
        if new:
            writer.writerow(COLUMNS)
        writer.writerow(row)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--index", type=Path, default=ROOT / "build/closest-current.json")
    parser.add_argument("--jobs", type=int, default=4)
    parser.add_argument("--limit", type=int, default=96)
    parser.add_argument("--skip", type=int, default=0)
    parser.add_argument("--rounds", type=int, default=5)
    parser.add_argument("--width", type=int, default=16)
    parser.add_argument("--salt", type=int, default=0)
    args = parser.parse_args()
    claimed = other_claims("")
    parts = {p.name: p for p in modules("usa")}
    tasks = []
    for entry in json.loads(args.index.read_text()):
        mod, addr, size = entry["mod"], int(entry["addr"], 16), entry["size"]
        if ("usa", mod, addr) in claimed or size < 40:
            continue
        off = addr - parts[mod].base
        tasks.append((entry, parts[mod].data[off:off + size], args.rounds, args.width, args.salt))
    tasks = tasks[args.skip:args.skip + args.limit]
    print("Searching", len(tasks), "functions", flush=True)
    attempted = matched = 0
    with ProcessPoolExecutor(args.jobs) as pool:
        for index, (row, count, result, error) in enumerate(pool.map(search, tasks), 1):
            attempted += count
            if result and (row[0], row[1], int(row[3], 16)) not in other_claims(""):
                write_match(row, result)
                matched += 1
                print("match", row[1], row[3], row[5], flush=True)
            if error:
                print(row[1], row[3], error[:200], flush=True)
            if index < 5 or index % 8 == 0 or index == len(tasks):
                print(index, "/", len(tasks), attempted, "compiled variants,", matched, "matches", flush=True)


if __name__ == "__main__":
    main()
