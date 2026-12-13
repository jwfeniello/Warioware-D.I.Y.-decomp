"""Recompile close USA C reconstructions with alternative CodeWarrior settings."""
import argparse
import csv
import json
import threading
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from cache_types import compile_group
from m2c_matches import PREAMBLE
from modules import ROOT, modules
from runtime_calls import bind_runtime
from sdk_matches import COLUMNS, other_claims
from verify import BACKEND_PROFILES, resolve_at


def compare(entry, part):
    seedfile = ROOT / entry["file"]
    doc = json.loads(seedfile.read_text())
    seed = doc["candidates"][0]
    row = seed["row"]
    addr = int(row[3], 16)
    start = addr - part.base
    expected = part.data[start:start + row[5]]
    name = f"{part.name}_{addr:08x}_usa_compiler_settings"
    body = seed["body"].replace(row[6]+"(", name+"(", 1)
    head = PREAMBLE + "\n".join(doc["structs"])
    folder = ROOT/"build/aligned-compilers"/str(threading.get_ident())
    folder.mkdir(exist_ok=True, parents=True)
    base = seed["optimization"]
    configs = [base+"backend_"+p+"_" for p in BACKEND_PROFILES if "backend_" not in base]
    configs += [version+level for version in ("", "sp1p5_", "dsi12_", "cw12_")
                for level in ("", "size_", "o2p_", "o2s_", "o3p_", "o1p_")]
    for flags in dict.fromkeys(configs):
        if flags == base:continue
        path = folder/f"mw_calls_typed_{flags}trial_arm.c"
        obj = compile_group(path, head, {name:body}).get(name)
        if obj and resolve_at(bind_runtime(name,obj),addr)==expected:
            return [*row[:6],name], f"mw_calls_typed_{flags}{name}_arm.c", path.read_text()


def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument("--index",type=Path,default=ROOT/"build/aligned-ast-seeds/index.json");args=ap.parse_args()
    parts={m.name:m for m in modules("usa")}
    known=other_claims("")
    entries=json.loads(args.index.read_text())
    entries=[e for e in entries if ("usa",e["mod"],int(e["addr"],16)) not in known]
    entries.sort(key=lambda e:-e["size"])
    dest=ROOT/"src/aligned_compilers/usa"
    dest.mkdir(parents=True,exist_ok=True)
    manifest=ROOT/"data/matches"/"aligned_compilers_usa_matches.tsv"
    with ThreadPoolExecutor(3) as pool:
        for index, result in enumerate(pool.map(lambda e:compare(e,parts[e["mod"]]), entries),1):
            if result:
                row, filename, source=result
                if ("usa",row[1],int(row[3],16)) not in other_claims(""):
                    (dest/filename).write_text(source)
                    new=not manifest.exists()
                    with manifest.open("a",newline="") as f:
                        writer=csv.writer(f,delimiter="\t",lineterminator="\n")
                        if new:writer.writerow(COLUMNS)
                        writer.writerow(row)
                    print("match",row[1],row[3],row[5],flush=True)
            if index%25==0 or index==len(entries):print(index,"/",len(entries),flush=True)


if __name__=="__main__":
    main()
