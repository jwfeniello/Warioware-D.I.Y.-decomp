"""Compare C reconstructions of one function and compile combinations of their differences."""
import argparse
from concurrent.futures import ThreadPoolExecutor, as_completed
import csv
import difflib
import itertools
import json
import re
import threading

from compiler_feedback import opt_tag, save
from m2c_matches import COLUMNS, compile_subset, emit
from m2c_sweep import EXTRA
from modules import ROOT, modules
from refine_matches import reloc_distance
from sdk_matches import other_claims
from verify import mw_optimization, resolve_at


def body_of(seed):
    return re.sub(r"\b" + seed["row"][-1] + r"\s*\(", "candidate(", seed["body"], count=1)


def variants(base, donor, limit):
    left, right = base.splitlines(), donor.splitlines()
    if len(left) > 350 or len(right) > 350:
        return
    delta = [(i,j,k,l) for op,i,j,k,l in difflib.SequenceMatcher(None,left,right,False).get_opcodes()
             if op != "equal"]
    if len(delta) < 2 or len(delta) > 30:
        return
    eligible = [i for i,(a,b,c,d) in enumerate(delta) if b-a+d-c <= 24]
    by_size = sorted(eligible,key=lambda i:sum((delta[i][1]-delta[i][0],delta[i][3]-delta[i][2])))
    groups = itertools.chain(((i,) for i in eligible),
                             (tuple(j for j in eligible if j!=i) for i in eligible),
                             itertools.combinations(by_size[:8],2))
    seen = set()
    for which in groups:
        indices = tuple(sorted(which))
        if not indices or indices in seen or len(indices)==len(delta):
            continue
        seen.add(indices)
        out = left.copy()
        for i in reversed(indices):
            a,b,c,d = delta[i]
            out[a:b] = right[c:d]
        yield "\n".join(out)
        if len(seen) >= limit:
            break


def dependencies(base, donor):
    header = {}
    for st in itertools.chain(donor[1],base[1]):
        header[st.split("{",1)[0].strip()] = st
    decls = {}
    for decl in itertools.chain(donor[0]["decls"],base[0]["decls"]):
        symbol = re.search(r"\b(target_[a-f0-9]{8}(?:_a\d+)?)\b",decl)
        decls[symbol[1] if symbol else decl] = decl
    return list(header.values()), set(decls.values())


def main():
    p=argparse.ArgumentParser()
    p.add_argument("region");p.add_argument("--jobs",type=int,default=3)
    p.add_argument("--threshold",type=float,default=.20);p.add_argument("--limit",type=int,default=1000)
    args=p.parse_args();region=args.region
    known=other_claims("");parts={m.name:m for m in modules(region)}
    work=ROOT/"build/hybrid"/region;dest=ROOT/"src/hybrid"/region
    work.mkdir(parents=True,exist_ok=True);dest.mkdir(parents=True,exist_ok=True)
    manifest=ROOT/"data/matches"/f"hybrid_{region}_matches.tsv"
    rows=list(csv.reader(manifest.open(),delimiter="\t"))[1:] if manifest.exists() else []
    pool={}
    for path in (ROOT/"build/refine"/region).glob("*/*.json"):
        doc=json.loads(path.read_text())
        for seed in doc["candidates"]:
            r=seed["row"];a=int(r[3],16);key=(r[1],a)
            if (region,*key) in known or seed["score"]>args.threshold+.15:
                continue
            body=body_of(seed);old=pool.setdefault(key,{}).get(body)
            if old is None or seed["score"]<old[0]["score"]:
                pool[key][body]=seed,doc["structs"]
    tasks=[]
    for key,group in pool.items():
        candidates=sorted(group.items(),key=lambda item:item[1][0]["score"])
        if len(candidates)>1 and candidates[0][1][0]["score"]<=args.threshold:
            tasks.append((key,candidates))
    tasks.sort(key=lambda t:t[1][0][1][0]["score"]);tasks=tasks[:args.limit]
    print(len(tasks),"functions with multiple C reconstructions",flush=True)
    def search(task):
        (mod,a),seeds=task;initial=seeds[0][1][0];old=initial["row"]
        ident=f"{mod}_{a:08x}_{region}_hybrid";mode=old[4]
        target=parts[mod].data[a-parts[mod].base:a-parts[mod].base+int(old[5])]
        row=(*old[:-1],ident);best=initial["score"]
        for base,context in seeds[:2]:
            select=context[0];opt=opt_tag(select)
            scratch=work/f"mw_calls_typed_{opt}worker{threading.get_ident()}_{mode}.c"
            path=dest/f"mw_calls_typed_{opt}{ident}_{mode}.c"
            flags=[mw_optimization(path.name),*EXTRA]
            seen={b for b,_ in seeds}
            # Closely related donors usually preserve variables and control flow.
            nearby=sorted(((b,c) for b,c in seeds if b!=base),
                          key=lambda it:abs(len(it[0])-len(base))/max(1,len(base))+.8*it[1][0]["score"])
            for donor,other in nearby[:8]:
                headers,decls=dependencies(context,other)
                alternatives=[]
                for b in variants(base,donor,20):
                    if b not in seen:seen.add(b);alternatives.append(b)
                for start in range(0,len(alternatives),16):
                    batch={}
                    for i,b in enumerate(alternatives[start:start+16]):
                        name=f"{ident}_v{i}"
                        batch[name]=(row,b.replace("candidate(",name+"(",1),decls,target)
                    for name,obj in compile_subset(scratch,headers,batch,mode,flags).items():
                        binary=resolve_at(obj,a)
                        if not binary:continue
                        b=batch[name][1].replace(name+"(",ident+"(",1)
                        if binary==target:
                            one={ident:(row,b,decls,target)}
                            obj=compile_subset(scratch,headers,one,mode,flags).get(ident)
                            if obj and resolve_at(obj,a)==target:
                                path.write_text(emit(headers,one)[0]);return row
                        elif len(binary)>=len(target)*.8 and len(binary)<=len(target)*1.2:
                            score=reloc_distance(binary,target,mode,a)
                            if score<best:
                                best=score
                                save("hybrid",dict(row=row,optimization=opt),headers,b,decls,score)
    with ThreadPoolExecutor(args.jobs) as executor:
        futures=[executor.submit(search,x) for x in tasks]
        for i,f in enumerate(as_completed(futures),1):
            row=f.result()
            if row and (region,row[1],int(row[3],16)) not in other_claims(manifest.name):
                rows.append(row)
                with manifest.with_suffix(".tmp").open("w",newline="") as stream:
                    w=csv.writer(stream,delimiter="\t");w.writerow(COLUMNS);w.writerows(rows)
                manifest.with_suffix(".tmp").replace(manifest)
                print(row[1],row[3],row[5],flush=True)
            if i%30==0 or i==len(futures):
                print(i,"/",len(futures),len(rows),"functions",flush=True)

if __name__=="__main__":
    main()
