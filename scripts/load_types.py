"""Use ARM load/store widths and compiler line information to recover C types."""
import argparse
import csv
import json
import re
import sys
import threading
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from compiler_feedback import opt_tag
from line_matches import mismatch_lines, source_lines
from m2c_matches import COLUMNS, compile_subset, emit
from m2c_sweep import EXTRA
from modules import ROOT, modules
from refine_matches import score_batch
from sdk_matches import other_claims
from verify import mw_optimization, resolve_at

TYPE = re.compile(r"\b(?:unsigned short(?: int)?|signed short(?: int)?|unsigned char|signed char|short|char|undefined[12]|[us](?:8|16)|u?int(?:8|16)_t|ushort|sbyte|uchar|byte)\b")
KINDS = {"s8": 8, "u8": 8, "s16": 16, "u16": 16}
FIELDS = re.compile(r"(?:->|\.)\s*(\w+)")
IDS = re.compile(r"\b[A-Za-z_]\w*\b")


def forms(body, headers, decls, hot):
    lines = body.splitlines()
    hot = sorted(i for i in hot if 0 <= i < len(lines))
    seen = set()
    def output(changed, h=headers, d=decls):
        key = (changed, tuple(h), tuple(d))
        if key not in seen and (changed != body or h != headers or d != decls):
            seen.add(key)
            return changed, h, d
    def width(type_name):
        return 16 if any(n in type_name for n in ('16', 'short', 'undefined2')) else 8
    for i in hot:
        line = lines[i]
        variables = set(IDS.findall(line))
        fields = set(FIELDS.findall(line))
        for replacement, bits in KINDS.items():
            def sub(hit):
                return replacement if width(hit[0]) == bits else hit[0]
            # Recover casts on loads and on the matching destination assignment together.
            for pat in (TYPE,):
                edited = pat.sub(sub, line)
                if edited != line:
                    yield output('\n'.join(lines[:i] + [edited] + lines[i+1:]))
                    matches = [m for m in pat.finditer(line) if width(m[0]) == bits]
                    if len(matches) > 1:
                        for m in matches:
                            yield output('\n'.join(lines[:i]+[line[:m.start()]+replacement+line[m.end():]]+lines[i+1:]))
            # The argument or local declaration controls array indexing and load signedness.
            for j, original in enumerate(lines):
                if j == i: continue
                for m in TYPE.finditer(original):
                    var = re.match(r"\s*\**\s*(\w+)\s*[,;)=\[]", original[m.end():])
                    if var and var[1] in variables and width(m[0]) == bits and m[0] != replacement:
                        changed = original[:m.start()] + replacement + original[m.end():]
                        yield output('\n'.join(lines[:j] + [changed] + lines[j+1:]))
            for fi, definition in enumerate(headers):
                for fld in fields:
                    pat = re.compile(TYPE.pattern + r"(?=\s+" + re.escape(fld) + r"\b)")
                    changed = pat.sub(sub, definition)
                    if changed != definition:
                        yield output(body, headers[:fi] + [changed] + headers[fi+1:])
        for m in re.finditer(r"\((?:signed short|unsigned short|short|[su]16|ushort)\)\s*(?=\()", line):
            changed = line[:m.start()] + line[m.end():]
            yield output('\n'.join(lines[:i] + [changed] + lines[i+1:]))
        for m in re.finditer(r"=\s*\(([A-Za-z_]\w*)\s*=\s*(.*)\);\s*$", line):
            if not re.search(r"\b" + m[1] + r"\b", '\n'.join(lines[i+1:])):
                changed = line[:m.start()] + '= ' + m[2] + ';'
                yield output('\n'.join(lines[:i] + [changed] + lines[i+1:]))
        for m in re.finditer(r"\*\((\w+) \+ (target_\w+\([^;]*?\))\) = 0", line):
            for typ in ("u8", "s8", "u16", "s16"):
                for expr in (f"(({typ} *){m[1]})[{m[2]}]", f"*(({typ} *){m[1]} + {m[2]})"):
                    changed = line[:m.start()] + expr + " = 0" + line[m.end():]
                    yield output('\n'.join(lines[:i] + [changed] + lines[i+1:]))
    # Constructor/destructor array calls use a pair of function-pointer parameters.
    for call in set(re.findall(r"\b(target_020b5f70(?:_a5)?)\(", body)):
        for rv in ("void", "void *"):
            h = [*headers, "typedef M2C_UNK ArrayCallback();"]
            d = [re.sub(r"^(?:extern )?.*?\b" + call + r"\([^;]*\);$",
                        f"{rv} {call}(void *, unsigned, unsigned, ArrayCallback *, ArrayCallback *);", item) for item in decls]
            yield output(body, h, d)


def search(arg):
    entry, wanted, budget = arg
    addr = int(entry["addr"], 16)
    doc = json.loads((ROOT / entry["file"]).read_text())
    seed = min((s for s in doc["candidates"] if int(s["row"][3],16) == addr), key=lambda s: s["score"])
    headers, decls, row, body = doc["structs"], seed["decls"], seed["row"], seed["body"]
    if len(body) > 42000:
        return None
    region, mod, _, _, mode, _, base = row
    ident = f"{mod}_{addr:08x}_{region}_loadtypes"
    body = re.sub(r"\b" + base + r"\b", ident, body, count=1)
    row = row[:-1] + [ident]
    temp = ROOT / "build/load-types" / str(threading.get_ident())
    temp.mkdir(parents=True, exist_ok=True)
    path = temp / f"mw_calls_typed_{opt_tag(seed)}loadtypes_{mode}.c"
    name = f"mw_calls_typed_{opt_tag(seed)}{ident}_{mode}.c"
    base_item = {ident: (row, body, decls, wanted)}
    objs = compile_subset(path, headers, base_item, mode, ["-g", mw_optimization(path.name), *EXTRA])
    if ident not in objs: return None
    data = resolve_at(objs[ident], addr)
    if not data: return None
    mapping = source_lines(path.with_suffix(".o"), ident)
    start = emit(headers, base_item)[1][0][0]
    _, hot = mismatch_lines(data, wanted, mode, mapping, start, addr)
    hot = sorted(hot)[:18]
    groups = {}
    for opt in forms(body, headers, decls, hot):
        if opt:
            amended, h, d = opt
            groups.setdefault((tuple(h), tuple(d)), []).append(amended)
    tested = 0
    for (h, d), sources in groups.items():
        if tested >= budget: break
        # Candidate source declarations are shared inside this compilation.
        sources = sources[:budget-tested]
        trial = {}
        for i, amended in enumerate(sources):
            k = f"{ident}_v{i}"
            trial[k] = (row, amended.replace(ident+"(", k+"(",1), d, wanted)
        for key, score in score_batch(path, list(h), trial, mode):
            if score: continue
            item = {ident: (row, trial[key][1].replace(key+"(", ident+"(",1), d, wanted)}
            if list(score_batch(path, list(h), item, mode)) == [(ident, 0)]:
                return row, name, emit(list(h), item)[0]
        tested += len(trial)
    return None


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--limit", type=int, default=850)
    parser.add_argument("--jobs", type=int, default=3)
    parser.add_argument("--budget", type=int, default=140)
    args = parser.parse_args()
    merged = {}
    for path in [ROOT/"build/closest-current.json", *sorted((ROOT/"build").glob("ast-grid-*.json"))]:
        for e in json.loads(path.read_text()):
            k=(e["mod"],e["addr"])
            if k not in merged or merged[k]["score"]>e["score"]: merged[k]=e
    parts={p.name:p for p in modules("usa")}; claimed=other_claims("")
    targets=[]
    for e in sorted(merged.values(),key=lambda e:e["score"]):
        p=parts[e["mod"]];addr=int(e["addr"],16)
        if ("usa",p.name,addr) in claimed: continue
        targets.append((e,p.data[addr-p.base:addr-p.base+e["size"]],args.budget))
        if len(targets)==args.limit: break
    manifest=ROOT/"data/matches"/"load_types_usa_matches.tsv"
    dest=ROOT/"src/load_types/usa";dest.mkdir(parents=True,exist_ok=True)
    matches=0
    with ThreadPoolExecutor(args.jobs) as pool:
        for i, result in enumerate(pool.map(search,targets),1):
            if result:
                row, name, source=result
                if (row[0],row[1],int(row[3],16)) not in other_claims(""):
                    (dest/name).write_text(source)
                    new=not manifest.exists()
                    with manifest.open("a",newline="") as stream:
                        w=csv.writer(stream,delimiter="\t",lineterminator="\n")
                        if new:w.writerow(COLUMNS)
                        w.writerow(row)
                    matches+=1
                    print("match",row[1],row[3],row[5],flush=True)
            if i%50==0 or i==len(targets):print(i,len(targets),matches,flush=True)

if __name__=="__main__":main()
