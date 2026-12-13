"""Recover arena arguments and allocation results from calls in the two game regions."""
import csv
import itertools
import json
import re
import subprocess
import threading
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor, as_completed

from compiler_feedback import opt_tag, save
from m2c_matches import COLUMNS, emit
from modules import ROOT, modules
from refine_matches import score_batch
from sdk_matches import other_claims, references
from word_objects import call_args


def literals(part, addr, size, arena):
    data=part.data;points=[]
    refs=references("usa",part.name)
    for loc in range(addr,addr+size,4):
        if refs.get(loc)!=("arm_call",arena):continue
        value=None
        for site in range(loc-4,max(addr-4,loc-40),-4):
            at=site-part.base;word=int.from_bytes(data[at:at+4],"little")
            if word & 0x0e000000 == 0x0a000000:break
            if word & 0x0f7ff000 == 0x051f0000:
                displacement=word&0xfff
                p=at+8+(displacement if word&0x800000 else -displacement)
                if p>=0 and p+4<=len(data):value=int.from_bytes(data[p:p+4],"little")
                break
            if (word>>12)&15==0 and word&0x0c000000!=0x08000000:break
        if value is None or not 0x01ff0000<=value<0x02400000:return []
        points.append(value)
    return points


def variants(seed, arena_values):
    body=seed["body"];ds=list(seed["decls"])
    arena_re=r"\b(target_0200283c(?:_a0)?)\(\s*(?:void)?\s*\)"
    sites=list(re.finditer(arena_re,body))
    forms=[(body,ds)]
    if sites and len(sites)==len(arena_values):
        new=body;decls=ds[:]
        for match,location in reversed(list(zip(sites,arena_values))):
            n=match[1];var=f"target_{location:08x}";alias=n.replace("_a0","_a1")
            if not any(re.search(r"\b"+var+r"\b",d) for d in decls):
                decls.append(f"extern unsigned char {var}[];")
            decls=[re.sub(r"\b"+n+r"\([^;]*\);",alias+"(void *);",d) for d in decls]
            new=new[:match.start()]+alias+"((void *)&"+var+")"+new[match.end():]
        forms.append((new,decls))
    for src,decls in forms:
        yield src,decls
        calls=list(re.finditer(r"\b(target_02002730(?:_a2)?)\(",src))
        if not calls:continue
        for ret in ("void *","u32"):
            h=[]
            for d in decls:
                m=re.match(r"^(?:extern\s+)?[\w *]+?\b(target_02002730(?:_a2)?\(.*)",d)
                h.append("extern "+ret+" "+m[1] if m else d)
            if h!=decls:yield src,h
            states=[src]
            for m in reversed(calls):
                args,end=call_args(src,m.end())
                if len(args)!=2 or not src[end:].lstrip().startswith(";"):continue
                call=src[m.start():end];before=src[:m.start()]
                if not before[before.rfind("\n")+1:].isspace():continue
                size=args[0].strip();options=[]
                # A missing return type may leave the pre-call value of r0
                # assigned to a local immediately before the allocator call.
                p=re.search(r"(?m)^([ \t]*)(\w+)\s*=\s*([^;\n]+);\s*$",before)
                if p and p[3].strip().endswith(size):
                    options.append((p.start(),end,p[1]+p[2]+" = "+call))
                after=src[end:];n=re.match(r";\s*\n([ \t]*)([^;\n=]+)\s*=\s*([^;\n]+);",after)
                if n and (n[3].strip().endswith(size) or n[3].strip()=="0"):
                    options.append((m.start(),end+n.end(),n[2].strip()+" = "+call+";"))
                if not options:continue
                states+= [state[:a]+replacement+state[b:] for state in states[:6] for a,b,replacement in options]
            for state in states[1:]:yield state,h


def solve(key, inputs, part):
    addr=key[1];mode,size=next((k,n) for _,k,n,a in part.symbols if a==addr)
    want=part.data[addr-part.base:addr-part.base+size];arena=literals(part,addr,size,0x0200283c)
    ident=f"{part.name}_{addr:08x}_usa_arena";seen=set();best=1.0
    folder=ROOT/"build/arena-calls"/str(threading.get_ident());folder.mkdir(parents=True,exist_ok=True)
    for headers,seed in sorted(inputs,key=lambda pair:pair[1]["score"]):
        row=seed["row"];rec=row[:-1]+[ident]
        name=f"mw_calls_typed_{opt_tag(seed)}{ident}_{mode}.c"
        path=folder/f"mw_calls_typed_{opt_tag(seed)}trial_{mode}.c"
        for body,d in variants(seed,arena):
            b=body.replace(row[-1]+"(",ident+"(",1)
            item={ident:(rec,b,d,want)}
            text=emit(headers,item)[0];sig=hash((name,text))
            if sig in seen:continue
            seen.add(sig)
            for _,score in score_batch(path,headers,item,mode):
                if score==0:return rec,name,text
                if score<best and score<seed["score"]:
                    save("arena",seed,headers,body,d,score)
                best=min(best,score)


def main():
    known=other_claims("");parts={m.name:m for m in modules("usa")}
    pattern="target_0200283c|target_02002730"
    files=subprocess.run(["rg","-l","--no-ignore","-g","*.json",pattern,ROOT/"build/refine/usa"],capture_output=True)
    if files.returncode>1:raise RuntimeError(files.stderr)
    groups=defaultdict(list)
    for f in files.stdout.decode().splitlines():
        from pathlib import Path
        doc=json.loads(Path(f).read_text())
        for s in doc["candidates"]:
            _,mod,_,a,_,_,_=s["row"];key=mod,int(a,16)
            if ("usa",*key) not in known and re.search(pattern,s["body"]):groups[key].append((doc["structs"],s))
    print(len(groups),"targets",sum(map(len,groups.values())),"source candidates",flush=True)
    dest=ROOT/"src/arena_calls/usa";dest.mkdir(parents=True,exist_ok=True);manifest=ROOT/"data/matches"/"arena_calls_usa_matches.tsv"
    with ThreadPoolExecutor(2) as pool:
        jobs={pool.submit(solve,key,items,parts[key[0]]):key for key,items in groups.items()}
        for i,job in enumerate(as_completed(jobs),1):
            result=job.result();key=jobs[job]
            if result and ("usa",*key) not in other_claims(""):
                row,name,text=result;(dest/name).write_text(text);new=not manifest.exists()
                with manifest.open("a",newline="") as f:
                    w=csv.writer(f,delimiter="\t",lineterminator="\n")
                    if new:w.writerow(COLUMNS)
                    w.writerow(row)
                print("match",key[0],hex(key[1]),row[5],flush=True)
            if i%5==0 or i==len(jobs):print(i,"/",len(jobs),flush=True)


if __name__=="__main__":main()
