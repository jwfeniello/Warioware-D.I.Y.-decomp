"""Use whole-function compiler scores to combine struct, control and pointer recovery."""
import argparse
import csv
import json
import re
from concurrent.futures import ThreadPoolExecutor
from itertools import islice

from aggregate_calls import DEFS, variants as aggregates
from control_forms import variants as controls
from m2c_matches import COLUMNS, emit
from m2c_sweep import byte_addresses
from modules import ROOT, modules
from refine_matches import score_batch
from stack_frames import allocations, frames
from verify import match_rows
from word_objects import variants as objects

def expressions(body):
    # Single-use arithmetic temporaries in the same basic block can be inlined
    # when neither their inputs nor memory change in the intervening statement.
    lines=body.splitlines()
    changes=[]
    for i,line in enumerate(lines[:-1]):
        m=re.fullmatch(r"( +)(temp_\w+) = ([\w ()+*<>&|~^-]+);",line)
        if not m or "target_" in m[3] or "(" in m[3] and re.search(r"\w+\(",m[3]):
            continue
        token=re.compile(r"\b"+m[2]+r"\b")
        if not token.search(lines[i+1]) or token.search(m[3]):
            continue
        rest="\n".join(lines[i+2:])
        use=token.search(rest)
        if use and not re.match(r"\s*=(?!=)",rest[use.end():]):
            continue
        changes.append((i,token,m[3]))
    if changes:
        out=lines[:]
        last=len(out)
        for i,t,expr in reversed(changes):
            if i+1<last:
                out[i+1]=t.sub("("+expr+")",out[i+1])
                out.pop(i)
                last=i
        yield "inline", "\n".join(out)
    byte=byte_addresses(body)
    if byte!=body:
        yield "byte",byte

def transformations(body,allocation):
    for name,variant in objects(body):
        yield "object_"+name,variant
    yield from aggregates(body)
    yield from frames(body,allocation)
    yield from expressions(body)
    yield from controls(body)

def work(task):
    path,selected,module,allocation,workdir,out,region=task
    data=json.loads(path.read_text())
    structs=data["structs"]+DEFS
    results=[]
    for mode in ("arm","thumb"):
        seeds=[s for s in data["candidates"] if s["row"][-1] in selected and s["row"][4]==mode]
        if not seeds:
            continue
        # Each seed contains the original source, score, and raw object range.
        states={}
        for s in seeds:
            row=tuple(s["row"])
            n=row[-1]
            addr=int(row[3],16)-module.base
            target=module.data[addr:addr+row[5]]
            decls={re.sub(r"(\btarget_[0-9a-f]{8}(?:_a\d+)?(?:_pair)?)\([^;]*\);$",r"\1();",v) for v in s["decls"]}
            states[n]={"row":row,"decls":decls,"target":target,"seen":{s["body"]},
                       "beam":[(s["score"],s["body"])],"best":s["score"]}
        style=path.parent.name.replace("-","_")
        opt="size_" if path.parent.name.endswith("-size") else ""
        filename=f"mw_calls_typed_{opt}composed_{region}_{style}_{path.stem.replace('-','_')}_{mode}.c"
        tmp=workdir/filename
        exact={}
        for stage in range(3):
            options={}
            owners={}
            for n,state in states.items():
                if n in exact:
                    continue
                row=state["row"]
                for score,base in state["beam"]:
                    for key,src in islice(transformations(base,allocation.get(row[2],(0,False))),60):
                        if src in state["seen"]:
                            continue
                        state["seen"].add(src)
                        ident=n+"_try_"+str(len(options))
                        owners[ident]=(n,src)
                        options[ident]=(row,src.replace(n+"(",ident+"(",1),state["decls"],state["target"])
            ranks={}
            items=list(options.items())
            for start in range(0,len(items),45):
                batch=dict(items[start:start+45])
                for ident,score in score_batch(tmp,structs,batch,mode):
                    n,source=owners[ident]
                    state=states[n]
                    if n in exact:
                        continue
                    if score==0:
                        stable=n+"_"+opt+"composed"
                        stable_row=state["row"][:-1]+(stable,)
                        exact[n]=(stable_row,source.replace(n+"(",stable+"(",1),state["decls"],state["target"])
                    elif score < state["best"] or stage==0 and score==state["best"]:
                        ranks.setdefault(n,[]).append((score,source))
            for n,s in states.items():
                s["beam"]=sorted(ranks.get(n,[]),key=lambda x:x[0])[:2]
                if s["beam"]:
                    s["best"]=s["beam"][0][0]
            if not any(s["beam"] for n,s in states.items() if n not in exact):
                break
        if exact:
            final={v[0][-1]:v for v in exact.values()}
            ok={k for k,score in score_batch(tmp,structs,final,mode) if score==0}
            if ok:
                for key in sorted(ok):
                    single={key:final[key]}
                    if dict(score_batch(tmp,structs,single,mode)).get(key)!=0:
                        continue
                    dest=out/f"mw_calls_typed_{opt}{key}_{mode}.c"
                    dest.write_text(emit(structs,single)[0])
                    results.append(final[key][0])
    return results

def main():
    p=argparse.ArgumentParser()
    p.add_argument("region",choices=["usa","eur"])
    p.add_argument("--jobs",type=int,default=4)
    args=p.parse_args()
    region=args.region
    manifest=ROOT/"data/matches"/f"composed_{region}_matches.tsv"
    known={(r["region"],r["module"],int(r["address"],16)) for r in match_rows()}
    parts={m.name:m for m in modules(region)}
    origin=ROOT/"build/refine"/region
    out=ROOT/"src/composed"/region
    workdir=origin/"composed"
    for directory in (workdir,out):
        directory.mkdir(parents=True,exist_ok=True)
    candidates={}
    for path in origin.glob("m2c*/*.json"):
        for s in json.loads(path.read_text())["candidates"]:
            row=s["row"]
            key=(region,row[1],int(row[3],16))
            if key not in known:
                candidates.setdefault(key,[]).append((s["score"],path,row[-1],row[5]))
    groups={}
    for group in candidates.values():
        # Keep two distinct decompiler inputs when their initial scores are close.
        group.sort()
        for score,path,n,size in group[:2]:
            if score<=group[0][0]+0.06:
                groups.setdefault(path,{})[n]=size
    tasks=[]
    for path,sel in sorted(groups.items(),key=lambda x:-sum(x[1].values())):
        asm=ROOT/"build"/path.parent.name.removesuffix("-size")/region/(path.stem+".s")
        tasks.append((path,sel,parts[path.stem.split("-")[0]],allocations(asm.read_text()),workdir,out,region))
    rows=[]
    if manifest.exists():
        with manifest.open() as f:
            rows=[tuple(r[k] for k in COLUMNS) for r in csv.DictReader(f,delimiter="\t")]
    def save():
        others=set()
        for file in (ROOT / "data/matches").glob("*_matches.tsv"):
            if file!=manifest:
                with file.open() as f:
                    others.update((r["region"],r["module"],int(r["address"],16)) for r in csv.DictReader(f,delimiter="\t"))
        accepted=[]
        for row in rows:
            key=(row[0],row[1],int(row[3],16))
            if key not in others:
                accepted.append(row)
                others.add(key)
        tmp=manifest.with_suffix(".tmp")
        with tmp.open("w",newline="") as f:
            w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerows(accepted)
        tmp.replace(manifest)
        return len(accepted),sum(int(r[5]) for r in accepted)
    with ThreadPoolExecutor(args.jobs) as pool:
        for i,found in enumerate(pool.map(work,tasks),1):
            rows.extend(found)
            if i%25==0 or i==len(tasks):
                print(i,"/",len(tasks),"credited functions and bytes",save(),flush=True)

if __name__=="__main__":
    main()
