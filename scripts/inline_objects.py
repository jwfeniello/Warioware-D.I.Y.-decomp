"""Recover inline operations on a shared global object, retaining relocatable C symbols."""
import argparse
import csv
import json
import re
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from m2c_matches import COLUMNS, compile_subset, emit
from m2c_sweep import EXTRA
from modules import ROOT,modules
from sdk_matches import other_claims
from verify import BACKEND_PROFILES,mw_optimization,resolve_at
from word_objects import call_args

CALL=re.compile(r"(?m)^([ \t]*)(target_[a-f0-9]{8}(?:_a\d+)?)\(")
LIMIT=re.compile(r"(\b(?:[1-9]\d*U?)\s*)<\s*([1-9]\d*)\)")
def forms(body):
    seq=defaultdict(list)
    for m in CALL.finditer(body):
        args,end=call_args(body,m.end())
        if len(args)!=2 or not body[end:].startswith(";"):continue
        if not re.search(r"\btarget_[0-9a-f]{8}\b",args[0]) or not re.fullmatch(r"(?:0x[0-9A-Fa-f]+|\d+)[uU]?",args[1]):continue
        seq[m[2],args[0]].append((m.start(2),end,args[1]))
    if not any(len(group)>1 for group in seq.values()):return
    variants=[body]
    for m in LIMIT.finditer(body):
        variants.append(body[:m.start()]+m[1]+"<= "+str(int(m[2])-1)+")"+body[m.end():])
    for variant in variants:
        yield variant
        for (callee,obj),group in seq.items():
            if len(group)<2:continue
            for kind in ("inline","access","inline_access"):
                helper="shared_object_ID";invoke="shared_call_ID";prefix=""
                if kind in ("access","inline_access"):
                    prefix=f"static inline void *{helper}(void) {{ return (void *)({obj}); }}\n"
                arg=obj if kind=="inline" else helper+"()"
                if kind!="access":prefix+=f"static inline void {invoke}(unsigned int id) {{ {callee}({arg}, id); }}\n"
                text=variant
                for m in reversed(list(CALL.finditer(variant))):
                    if m[2]!=callee:continue
                    args,end=call_args(variant,m.end())
                    if len(args)!=2 or args[0]!=obj or not re.fullmatch(r"(?:0x[0-9A-Fa-f]+|\d+)[uU]?",args[1]):continue
                    rep=f"{callee}({helper}(), {args[1]})" if kind=="access" else f"{invoke}({args[1]})"
                    text=text[:m.start(2)]+rep+text[end:]
                yield prefix+text

def recover(task):
    region,rows,original=task
    row=tuple(rows[0][0]["row"]);mode=row[4];addr=int(row[3],16)
    ident=f"{row[1]}_{addr:08x}_{region}_inline_object"
    work=ROOT/"build/inline-objects"/region;out=ROOT/"src/inline_objects"/region
    for seed,headers in rows[:4]:
        source=seed["body"]
        variants=list(dict.fromkeys(forms(source)))
        if not variants:continue
        fast="size_" if seed.get("compact") else ""
        profiles=[(m,[]) for m in ["","size_","o2p_","o2s_","o3p_","o1p_","sp1p5_","dsi12_","cw12_"]]
        profiles.extend((fast+"backend_"+k+"_",BACKEND_PROFILES[k]) for k in ("common","copyprop","lifetimes","arm9"))
        for prefix,extra in profiles:
            f=work/("mw_calls_typed_"+prefix+ident+"_"+mode+".c")
            flags=[mw_optimization(f.name),*EXTRA,*extra]
            group={}
            for i,b in enumerate(variants):
                sym=ident+"_v"+str(i)
                group[sym]=row,b.replace(seed["row"][-1]+"(",sym+"(",1).replace("_ID","_"+sym),set(seed["decls"]),original
            for sym,obj in compile_subset(f,headers,group,mode,flags).items():
                if resolve_at(obj,addr)!=original:continue
                nr=row[:-1]+(ident,);body=group[sym][1].replace(sym,ident)
                exact={ident:(nr,body,group[sym][2],original)}
                check=compile_subset(f,headers,exact,mode,flags).get(ident)
                if check and resolve_at(check,addr)==original:
                    (out/f.name).write_text(emit(headers,exact)[0]);return nr
def main():
    parser=argparse.ArgumentParser();parser.add_argument("region");parser.add_argument("--jobs",type=int,default=2);parser.add_argument("--min-size",type=int,default=512);args=parser.parse_args()
    region=args.region;known=other_claims("");parts={p.name:p for p in modules(region)}
    mf=ROOT/"data/matches"/f"inline_objects_{region}_matches.tsv";existing=list(csv.reader(mf.open(),delimiter="\t"))[1:] if mf.is_file() else []
    options=defaultdict(dict)
    for path in (ROOT/"build/refine"/region).glob("m2c*/*.json"):
        doc=json.loads(path.read_text())
        for s in doc["candidates"]:
            row=s["row"];k=row[1],int(row[3],16)
            if row[5]<args.min_size or s["score"]>.4 or (region,*k) in known:continue
            b=s["body"].replace(row[-1]+"(","PRIMARY(",1)
            if b not in options[k] and next(forms(b),None) is not None:options[k][b]=(s,doc["structs"])
    tasks=[]
    for (mod,addr),opts in options.items():
        if not opts:continue
        choices=sorted(opts.values(),key=lambda e:e[0]["score"])
        off=addr-parts[mod].base;n=choices[0][0]["row"][5]
        tasks.append((region,choices,parts[mod].data[off:off+n]))
    tasks.sort(key=lambda t:-len(t[-1]))
    for d in ("build/inline-objects","src/inline_objects"):(ROOT/d/region).mkdir(parents=True,exist_ok=True)
    print(len(tasks),"functions",flush=True)
    with ThreadPoolExecutor(args.jobs) as pool:
        for row in pool.map(recover,tasks):
            if row and (region,row[1],int(row[3],16)) not in other_claims(mf.name):
                existing.append(row)
                with mf.with_suffix(".tmp").open("w",newline="") as f:
                    w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerows(existing)
                mf.with_suffix(".tmp").replace(mf);print(row[1],row[3],row[5],flush=True)
if __name__=="__main__":main()

