"""Use compiler feedback to refine C source for individual ARM functions."""
import argparse
import csv
import difflib
import hashlib
import json
import re
import struct
import sys
from concurrent.futures import ThreadPoolExecutor,as_completed
from pathlib import Path

from modules import ROOT,modules
from m2c_matches import COLUMNS,compile_subset,emit,prepare
from m2c_sweep import EXTRA,byte_addresses
from verify import match_rows,resolve_at
from verify import backend_flags, mw_optimization
from compiler_feedback import opt_tag

def distance(data,original,mode):
    width=4 if mode=="arm" else 2
    if not data or len(data)%width or len(original)%width:
        return 1.0
    if data==original:
        return 0.0
    fmt="<I" if width==4 else "<H"
    expected=[x[0] for x in struct.iter_unpack(fmt,original)]
    actual=[x[0] for x in struct.iter_unpack(fmt,data)]
    if min(len(expected),len(actual))<0.55*max(len(expected),len(actual)):
        return 1.0
    matcher=difflib.SequenceMatcher(None,expected,actual,autojunk=True)
    return 1.0-matcher.ratio()

def arm_tokens(data,addr):
    """Normalize PC-relative encodings for ranking independently compiled C."""
    words=[x[0] for x in struct.iter_unpack("<I",data)]
    out=[]
    for i,w in enumerate(words):
        pc=addr+4*i+8
        if w & 0x0e000000 == 0x0a000000:
            disp=((w & 0xffffff)^0x800000)-0x800000
            target=(pc+4*disp)&0xffffffff
            if w>>28==15:
                target+=((w>>24)&1)*2
            tag=w>>24
            out.append((tag,"internal") if addr<=target<addr+len(data) else (tag,target))
        elif w & 0x0f7f0000 == 0x051f0000:
            delta=w&0xfff
            pos=pc-addr+(delta if w & 0x00800000 else -delta)
            if pos%4==0 and 0<=pos//4<len(words):
                out.append((w&0xff7ff000,words[pos//4]))
            else:out.append(w)
        else:out.append(w)
    return out

def reloc_distance(data,original,mode,addr):
    raw=distance(data,original,mode)
    if not raw or mode!="arm" or not data or len(data)%4 or len(original)%4:return raw
    if min(len(data),len(original))<.55*max(len(data),len(original)):return raw
    compiled=arm_tokens(data,addr);expected=arm_tokens(original,addr)
    normalized=1-difflib.SequenceMatcher(None,compiled,expected,autojunk=True).ratio()
    # Retain strict byte equality as the unique zero even when all differences
    # cancel in the normalized view (including altered local branch targets).
    return min(raw, max(1/(len(compiled)+len(expected)),normalized+.04*raw))

def score_batch(path,structs,items,mode):
    flag=mw_optimization(path.name)
    objs=compile_subset(path,structs,items,mode,[flag,*EXTRA,*backend_flags(path.name)])
    for ident,obj in objs.items():
        row,source,decls,wanted=items[ident]
        output=resolve_at(obj,int(row[3],16))
        if output:
            yield ident,reloc_distance(output,wanted,mode,int(row[3],16))

def seed_one(path,module,syms,known,region,out,compact=False):
    structs,items=prepare(path,module,syms,known,region)
    rows=[]
    for mode in ("arm","thumb"):
        group={n:t for n,t in items.items() if t[0][4]==mode and t[0][5]>=24}
        if not group:
            continue
        opt="size_" if compact else ""
        file=out/f"mw_calls_typed_{opt}seed_{path.stem}_{mode}.c"
        for ident,score in score_batch(file,structs,group,mode):
            if score>0.48:
                continue
            row,source,decls,original=group[ident]
            rows.append(dict(row=row,score=score,body=source,decls=sorted(decls),compact=compact))
    (out/(path.stem+".json")).write_text(json.dumps({"structs":structs,"candidates":rows}))
    return len(rows),sum(s["row"][5] for s in rows)

def mutations(body,name,limit):
    from permute import Source,mutations as collect
    src=Source(body,name)
    mutations=collect(src)
    # Distribute the budget across mutation families before trying a second site.
    groups={}
    for mutation in mutations:
        groups.setdefault(mutation.name.partition("[")[0],[]).append(mutation)
    emitted=set()
    def reorder(values):
        return sorted(values,key=lambda m:hashlib.blake2s(f"{name}/{m.name}/{m.line}".encode()).digest())
    groups=[reorder(v) for v in groups.values()]
    other=byte_addresses(body)
    if other!=body:
        emitted.add(other)
        yield other
    for i in range(max(map(len,groups),default=0)):
        for group in groups:
            if i>=len(group):
                continue
            candidate=group[i].apply(src)
            alternate=candidate.text if candidate else None
            if alternate and alternate!=body and alternate not in emitted:
                emitted.add(alternate)
                yield alternate
                if len(emitted)>=limit:
                    return

def search_one(task,workdir,dest,region,limit,rounds):
    structs,seed,wanted=task
    row,initial=seed["row"],seed["body"]
    base_name=row[-1]
    mode=row[4]
    row=tuple(row)
    decls=set(seed["decls"])
    bestscore,best=seed["score"],initial
    seen={initial}
    prefix=f"{row[1]}_{int(row[3],16):08x}_{region}_refined"
    opt=opt_tag(seed)
    path=workdir/f"mw_calls_typed_{opt}{prefix}_{mode}.c"
    def record(source):
        body=re.sub(r"\b"+re.escape(base_name)+r"\(",prefix+"(",source,count=1)
        item=(row[:-1]+(prefix,),body,decls,wanted)
        # Verify the final single-function source with its permanent symbol name.
        selected={prefix:item}
        if dict(score_batch(path,structs,selected,mode)).get(prefix)!=0:
            return None
        (dest/path.name).write_text(emit(structs,selected)[0])
        return item[0]
    if bestscore==0:
        return record(best),0.0
    for round_id in range(rounds):
        options={}
        for i,edit in enumerate(mutations(best,base_name,limit)):
            if edit in seen:
                continue
            seen.add(edit)
            name=f"{prefix}_try{i}"
            source=edit.replace(base_name+"(",name+"(",1)
            options[name]=(row[:-1]+(name,),source,decls,wanted)
        previous=bestscore
        for name,score in score_batch(path,structs,options,mode):
            if score<bestscore:
                bestscore=score
                best=options[name][1].replace(name+"(",base_name+"(",1)
                if score==0:
                    return record(best),0.0
        if bestscore>=previous:
            break
    return None,bestscore

def main():
    p=argparse.ArgumentParser()
    p.add_argument("region",choices=["usa","eur"])
    p.add_argument("stage",choices=["seed","search"])
    p.add_argument("styles",nargs="+")
    p.add_argument("--jobs",type=int,default=5)
    p.add_argument("--budget",type=int,default=45)
    p.add_argument("--rounds",type=int,default=3)
    p.add_argument("--limit",type=int,default=1600)
    p.add_argument("--size",action="store_true")
    args=p.parse_args()
    region=args.region
    manifest=ROOT/"data/matches"/f"refined_{region}_matches.tsv"
    known={(r["region"],r["module"],int(r["address"],16)) for r in match_rows()}
    parts={m.name:m for m in modules(region)}
    syms={a:mode for key in ("main","itcm","dtcm") for _,mode,_,a in parts[key].symbols}
    root=ROOT/"build/refine"/region
    root.mkdir(parents=True,exist_ok=True)
    if args.stage=="seed":
        tasks=[]
        with ThreadPoolExecutor(args.jobs) as pool:
            for style in args.styles:
                out=root/(style+"-size" if args.size else style)
                out.mkdir(exist_ok=True)
                for path in sorted((ROOT/"build"/style/region).glob("*-?????.c")):
                    tasks.append(pool.submit(seed_one,path,parts[path.stem.split("-")[0]],syms,known,region,out,args.size))
            count=size=0
            for i,result in enumerate(as_completed(tasks),1):
                n,b=result.result()
                count+=n;size+=b
                if i%50==0 or i==len(tasks):
                    print(i,"/",len(tasks),"candidates",count,"bytes",size,flush=True)
        return
    sys.path.insert(0,str(ROOT/"tools/aletheia/tools"))
    import permute
    best={}
    for style in args.styles:
        for path in (root/style).glob("*.json"):
            seed=json.loads(path.read_text())
            for item in seed["candidates"]:
                row=item["row"];k=region,row[1],int(row[3],16)
                if k in known or k in best and best[k][1]["score"]<=item["score"]:
                    continue
                mod=parts[row[1]];pos=k[2]-mod.base
                best[k]=(seed["structs"],item,mod.data[pos:pos+row[5]])
    tasks=sorted(best.values(),key=lambda x:(x[1]["score"],-x[1]["row"][5]))[:args.limit]
    dest=ROOT/"src/refined"/region
    workdir=root/"attempts"
    dest.mkdir(parents=True,exist_ok=True)
    workdir.mkdir(exist_ok=True)
    rows=[]
    if manifest.is_file():
        with manifest.open() as f:
            rows=[tuple(r[k] for k in COLUMNS) for r in csv.DictReader(f,delimiter="\t")]
    old=len(rows)
    with ThreadPoolExecutor(args.jobs) as pool:
        jobs={pool.submit(search_one,t,workdir,dest,region,args.budget,args.rounds):t for t in tasks}
        for i,j in enumerate(as_completed(jobs),1):
            row,score=j.result()
            if row:
                rows.append(row)
            if i%100==0 or i==len(tasks):
                print(i,"/",len(tasks),"matched",len(rows)-old,"new bytes",sum(int(r[5]) for r in rows[old:]),flush=True)
    others=set()
    for file in (ROOT / "data/matches").glob("*_matches.tsv"):
        if file!=manifest:
            with file.open() as f:
                others.update((r["region"],r["module"],int(r["address"],16)) for r in csv.DictReader(f,delimiter="\t"))
    with manifest.with_suffix(".tmp").open("w",newline="") as f:
        w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS)
        w.writerows(sorted(r for r in rows if (r[0],r[1],int(r[3],16)) not in others))
    manifest.with_suffix(".tmp").replace(manifest)

if __name__=="__main__":
    main()

