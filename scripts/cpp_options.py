"""Check native C++ reconstructions with CodeWarrior's measured optimization settings."""
import argparse
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor, as_completed
import csv
import json
import re
import threading

from cpp_types import compile_cpp, cpp_types
from m2c_matches import COLUMNS
from modules import ROOT, modules
from refine_matches import reloc_distance
from runtime_calls import bind_runtime
from sdk_matches import other_claims
from verify import address_functions, resolve_at

FOLDERS=("virtual-cpp","global-methods","native-casts","native-constructors","virtual-definitions")
NAME=re.compile(r"((main|itcm|dtcm|ov\d+)_([\da-f]{8})_(usa|eur)_\w+)_(arm|thumb)$")


def main():
    p=argparse.ArgumentParser()
    p.add_argument("region");p.add_argument("--jobs",type=int,default=2)
    p.add_argument("--threshold",type=float,default=.42)
    opts=p.parse_args();reg=opts.region;claimed=other_claims("")
    mods={m.name:m for m in modules(reg)}
    index={(m.name,a):(sym,mode,size,m.data[a-m.base:a-m.base+size])
           for m in mods.values() for sym,mode,size,a in m.symbols if (reg,m.name,a) not in claimed}
    work=ROOT/"build/cpp-options"/reg;dest=ROOT/"src/cpp_options"/reg
    for d in (work,dest):d.mkdir(parents=True,exist_ok=True)
    manifest=ROOT/"data/matches"/f"cpp_options_{reg}_matches.tsv"
    rows=list(csv.reader(manifest.open(),delimiter="\t"))[1:] if manifest.is_file() else []
    groups=defaultdict(dict)
    for p in (ROOT/"build/virtual-near"/reg).glob("*.json"):
        d=json.loads(p.read_text());row=d["row"];key=row[1],int(row[3],16)
        if key in index and d["score"]<=opts.threshold:
            text=cpp_types(d["source"])
            groups[key][text]=(d["score"],row[-1])
    for folder in FOLDERS:
        for f in (ROOT/"build"/folder/reg).glob("mw_calls_typed_*.cpp"):
            label=NAME.search(f.stem)
            if not label:continue
            ident,mod,addr,_,mode=label.groups();key=mod,int(addr,16)
            if key not in index:continue
            text=cpp_types(f.read_text(errors="replace"))
            if text in groups[key] or not re.search(r"\b"+ident+r"\s*\(",text):continue
            out=f.with_suffix(".o")
            if not out.exists():continue
            fn=address_functions(out).get(ident)
            if not fn:continue
            blob=resolve_at(bind_runtime(ident,fn),key[1]);wanted=index[key][-1]
            if not blob or len(blob)<len(wanted)*.65 or len(blob)>len(wanted)*1.4:continue
            score=reloc_distance(blob,wanted,mode,key[1])
            if score<=opts.threshold:groups[key][text]=(score,ident)
    tasks=sorted(((k,v) for k,v in groups.items() if v),key=lambda kv:min(s for s,_ in kv[1].values()))
    print(len(tasks),"native C++ functions with comparable machine code",flush=True)
    def search(task):
        (mod,a),sources=task;sym,mode,n,wanted=index[mod,a]
        ident=f"{mod}_{a:08x}_{reg}_cpp_options"
        for text,(_,old) in sorted(sources.items(),key=lambda it:it[1][0])[:6]:
            text=re.sub(r"\b"+old+r"\b",ident,text)
            for opt in ("o2p_","o2s_","size_","","o3p_"):
                path=work/f"mw_calls_typed_{opt}worker{threading.get_ident()}_{mode}.cpp"
                built=compile_cpp(path,text,mode)
                if not built:continue
                fn=address_functions(built[0]).get(ident)
                if fn and resolve_at(bind_runtime(ident,fn),a)==wanted:
                    (dest/f"mw_calls_typed_{opt}{ident}_{mode}.cpp").write_text(built[1])
                    return reg,mod,sym,hex(a),mode,n,ident
    with ThreadPoolExecutor(opts.jobs) as ex:
        pending=[ex.submit(search,t) for t in tasks]
        for i,f in enumerate(as_completed(pending),1):
            row=f.result()
            if row and (reg,row[1],int(row[3],16)) not in other_claims(manifest.name):
                rows.append(row)
                with manifest.with_suffix(".tmp").open("w",newline="") as fh:
                    w=csv.writer(fh,delimiter="\t");w.writerow(COLUMNS);w.writerows(rows)
                manifest.with_suffix(".tmp").replace(manifest);print(row[1],row[3],row[5],flush=True)
            if i%50==0 or i==len(pending):print(i,"/",len(pending),len(rows),"exact",flush=True)

if __name__=="__main__":
    main()
