"""Try CodeWarrior backend settings on the closest source candidates from every decompiler."""
import argparse
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import csv
import json
import threading
from modules import ROOT,modules
from m2c_matches import COLUMNS,compile_subset,emit
from m2c_sweep import EXTRA
from sdk_matches import other_claims
from verify import BACKEND_PROFILES,match_rows,resolve_at,mw_optimization

def main():
    p=argparse.ArgumentParser();p.add_argument("region",choices=("usa","eur"))
    p.add_argument("--threshold",type=float,default=.24);p.add_argument("--jobs",type=int,default=3)
    p.add_argument("--styles",type=int,default=3);p.add_argument("--versions",action="store_true")
    p.add_argument("--levels",action="store_true",help="check the closest reconstructions with alternate optimization levels")
    p.add_argument("--packed",action="store_true",help="batch independent functions with compatible declarations")
    args=p.parse_args();reg=args.region
    kind="compiler_levels" if args.levels else "compiler_versions" if args.versions else "backend"
    profiles={marker:[] for marker in ("sp1p5","dsi12","cw12")} if args.versions else BACKEND_PROFILES
    if args.levels:profiles={marker:[] for marker in ("o2p","o3p","o2s","o1p")}
    manifest=ROOT/"data/matches"/f"{kind}_{reg}_matches.tsv"
    dest=ROOT/"src/backend"/reg;work=ROOT/"build/backend"/reg
    for folder in (dest,work):folder.mkdir(parents=True,exist_ok=True)
    claimed={(r["module"],int(r["address"],16)) for r in match_rows() if r["region"]==reg}
    parts={m.name:m for m in modules(reg)}
    examples=defaultdict(dict)
    for file in (ROOT/"build/refine"/reg).glob("m2c*/*.json"):
        unit=json.loads(file.read_text())
        for seed in unit["candidates"]:
            row=seed["row"];key=row[1],int(row[3],16)
            if key in claimed or seed["score"]>args.threshold:continue
            body=seed["body"].replace(row[-1]+"(","recovered(",1)
            compact=False if args.levels else seed.get("compact",False);style=(body,compact)
            previous=examples[key].get(style)
            if previous is None or seed["score"]<previous[0]:
                examples[key][style]=(seed["score"],seed,tuple(unit["structs"]))
    groups=defaultdict(list)
    for key,options in examples.items():
        for rank,(_,seed,types) in enumerate(sorted(options.values(),key=lambda e:e[0])[:args.styles]):
            row=seed["row"]
            groups[types,False if args.levels else seed.get("compact",False),row[4],rank].append(seed)
    if args.packed:
        from candidate_batches import pack
        tasks=list(pack(groups))
    else:tasks=[(types,compact,mode,chunk[i:i+22]) for (types,compact,mode,rank),chunk in groups.items() for i in range(0,len(chunk),22)]
    def run(task):
        index,(types,compact,mode,seeds)=task
        result=[];items={}
        for seed in seeds:
            r=list(seed["row"]);a=int(r[3],16);part=parts[r[1]];off=a-part.base
            ident=f"{r[1]}_{a:08x}_{reg}_{kind}";body=seed["body"].replace(r[-1]+"(",ident+"(",1)
            r[-1]=ident;items[ident]=r,body,set(seed["decls"]),part.data[off:off+r[5]]
        opt="size_" if compact else ""
        for profile,flags in profiles.items():
            if not items:break
            prefix=f"mw_calls_typed_{opt}{kind}_{profile}_"
            path=work/f"{prefix}{threading.get_ident()}_{mode}.c"
            flags=[mw_optimization(path.name),*EXTRA,*flags]
            for ident,obj in compile_subset(path,types,items,mode,flags).items():
                row,body,decls,wanted=items[ident]
                if resolve_at(obj,int(row[3],16))!=wanted:continue
                accepted=work/f"{prefix}{index}_{ident}_{mode}.c";one={ident:items[ident]}
                check=compile_subset(accepted,types,one,mode,flags).get(ident)
                if check and resolve_at(check,int(row[3],16))==wanted:
                    result.append((row,prefix+ident+"_"+mode+".c",emit(types,one)[0]));del items[ident]
        return result
    rows=[]
    if manifest.is_file():
        with manifest.open() as f:rows=list(csv.reader(f,delimiter="\t"))[1:]
    print(len(examples),"functions;",len(tasks),"batches",flush=True)
    with ThreadPoolExecutor(args.jobs) as pool:
        for index,result in enumerate(pool.map(run,enumerate(tasks)),1):
            if result:
                known=other_claims(manifest.name)|{(r[0],r[1],int(r[3],16)) for r in rows}
                for row,filename,source in result:
                    key=reg,row[1],int(row[3],16)
                    if key in known:continue
                    (dest/filename).write_text(source);rows.append(row);known.add(key)
                with manifest.with_suffix(".tmp").open("w",newline="") as f:
                    w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerows(rows)
                manifest.with_suffix(".tmp").replace(manifest)
            if result or index%10==0 or index==len(tasks):print(index,"/",len(tasks),len(rows),"matches",sum(int(r[5]) for r in rows),"bytes",flush=True)
if __name__=="__main__":main()
