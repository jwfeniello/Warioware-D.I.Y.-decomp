"""Search C declaration order for near-identical functions with different ARM register assignments."""
import argparse
import csv
import json
import random
import re
import threading
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from cache_types import compile_group
from compiled_candidates import extracts,recipe
from modules import ROOT,modules
from runtime_calls import bind_runtime
from sdk_matches import other_claims
from verify import resolve_at

decl=re.compile(r"(?m)^[ \t]*(?:(?:const|unsigned|signed|struct)\s+)?(?:\w+)\s*\**\s+\**\w+;[ \t]*$")
def attempt(task):
    mod,addr,rows=task
    part=parts[mod];sym,mode,size,_=next(x for x in part.symbols if x[3]==addr)
    want=part.data[addr-part.base:addr-part.base+size]
    ident=f"{mod}_{addr:08x}_usa_recovered_locals"
    folder=ROOT/"build/register-search"/str(threading.get_ident());folder.mkdir(parents=True,exist_ok=True)
    for row in rows:
        f=ROOT/row["file"]; donor=extracts(f.with_suffix(".c"),row["name"])
        if not donor:continue
        h,b=donor;b=b.replace(row["name"]+"(",ident+"(",1)
        matches=list(decl.finditer(b))
        if not 2<=len(matches)<=28:continue
        # Only reorder contiguous declarations at the top of the function.
        group=[matches[0]]
        for m in matches[1:]:
            if b[group[-1].end():m.start()].strip():break
            group.append(m)
        n=len(group)
        if n<2:continue
        before=b[:group[0].start()];after=b[group[-1].end():];lines=[m[0] for m in group]
        opts=recipe(f.stem);path=folder/f"mw_calls_{opts}{ident}_arm.c"
        seed=tuple(range(n));seen=set();best=1e20;rng=random.Random(addr);beam=[seed]
        for round_no in range(5):
            orders=[seed] if round_no==0 else []
            for perm in beam:
                for i in range(n):
                    for j in range(i+1,n):
                        order=list(perm);order[i],order[j]=order[j],order[i];orders.append(tuple(order))
            for _ in range(25):
                order=list(beam[0]);rng.shuffle(order);orders.append(tuple(order))
            orders=[q for q in dict.fromkeys(orders) if q not in seen];seen.update(orders)
            ranked=[]
            for start in range(0,len(orders),24):
                batch={};lookup={}
                for j,q in enumerate(orders[start:start+24]):
                    k=ident+"_v"+str(j);lookup[k]=q
                    batch[k]=(before+"\n".join(lines[i] for i in q)+after).replace(ident+"(",k+"(",1)
                for k,obj in compile_group(path,h,batch).items():
                    if k not in batch:continue
                    raw=resolve_at(bind_runtime(k,obj),addr)
                    if raw is None:continue
                    score=sum(a!=b for a,b in zip(want,raw))+abs(len(want)-len(raw))
                    ranked.append((score,lookup[k]))
                    if raw!=want:continue
                    src=batch[k].replace(k+"(",ident+"(",1)
                    obj=compile_group(path,h,{ident:src}).get(ident)
                    if not obj or resolve_at(bind_runtime(ident,obj),addr)!=want:continue
                    with lock:
                        if ("usa",mod,addr) not in other_claims(""):
                            (ROOT/"src/guided_codegen/usa"/path.name).write_text(path.read_text())
                            with (ROOT/"data/matches"/"guided_codegen_usa_matches.tsv").open("a",newline="") as fp:
                                csv.writer(fp,delimiter="\t",lineterminator="\n").writerow(("usa",mod,sym,hex(addr),mode,size,ident))
                            print("match",mod,hex(addr),size,flush=True)
                    return
            if not ranked:break
            ranked.sort()
            if ranked[0][0]>=best:break
            best=ranked[0][0];beam=[p for _,p in ranked[:2]]
    return

if __name__=="__main__":
    ap=argparse.ArgumentParser();ap.add_argument("--index",type=Path,required=True)
    ap.add_argument("--max-distance",type=int,default=2);ap.add_argument("--jobs",type=int,default=3)
    args=ap.parse_args();parts={p.name:p for p in modules("usa")};known=other_claims("")
    groups=defaultdict(list)
    for e in json.loads(args.index.read_text()):
        if e["diffs"]<=args.max_distance and ("usa",e["mod"],e["addr"]) not in known:
            groups[e["mod"],e["addr"]].append(e)
    tasks=[(m,a,rows) for (m,a),rows in groups.items()]
    tasks.sort(key=lambda t:(t[2][0]["diffs"],-t[2][0]["size"]))
    lock=threading.Lock();print(len(tasks),"functions",flush=True)
    with ThreadPoolExecutor(args.jobs) as pool:
        for i,_ in enumerate(pool.map(attempt,tasks),1):
            if i%10==0:print(i,"/",len(tasks),flush=True)
