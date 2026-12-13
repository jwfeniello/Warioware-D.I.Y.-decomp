"""Recover local base pointers reused across accesses to the same game object."""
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


def variants(seed):
    body=seed["body"]
    assigned=r"(?m)^\s*(\w+) = (M2C_FIELD\(&target_[a-f0-9]+, [^,]+, [^)]+\)) \+ (0x[0-9a-fA-F]+|\d+);"
    for m in re.finditer(assigned,body):
        var,expr,offset=m.groups()
        tail=body[m.end():]
        if re.search(r"\b"+var+r"\s*=",tail):continue
        regex=re.escape(expr)+r" \+ (0x[0-9a-fA-F]+|\d+)"
        def cached(hit):
            delta=int(hit[1],0)-int(offset,0)
            if not delta:return var
            return var+(" + " if delta>0 else " - ")+hex(abs(delta))
        rewritten=re.sub(regex,cached,tail)
        if rewritten!=tail:
            yield body[:m.end()]+rewritten,seed["decls"]
            for add in re.finditer(r"\(([^()\n]+ \* [^()\n]+)\) \+ \(([^()\n]+)\) \+ (\w+)",rewritten):
                left="("+add[1]+") + ("+add[2]+")"
                for alt in ("(u8 *)("+left+") + "+add[3],add[3]+" + ("+left+")"):
                    yield body[:m.end()]+rewritten.replace(add[0],alt),seed["decls"]


def solve(key, inputs, part):
    addr=key[1];mode,size=next((k,n) for _,k,n,a in part.symbols if a==addr)
    want=part.data[addr-part.base:addr-part.base+size]
    ident=f"{part.name}_{addr:08x}_usa_cached_base";seen=set();best=1.0
    folder=ROOT/"build/cached-base"/str(threading.get_ident());folder.mkdir(parents=True,exist_ok=True)
    for headers,seed in sorted(inputs,key=lambda pair:pair[1]["score"]):
        row=seed["row"];rec=row[:-1]+[ident]
        name=f"mw_calls_typed_{opt_tag(seed)}{ident}_{mode}.c"
        path=folder/f"mw_calls_typed_{opt_tag(seed)}trial_{mode}.c"
        for body,d in variants(seed):
            b=body.replace(row[-1]+"(",ident+"(",1)
            item={ident:(rec,b,d,want)}
            text=emit(headers,item)[0];sig=hash((name,text))
            if sig in seen:continue
            seen.add(sig)
            for _,score in score_batch(path,headers,item,mode):
                if score==0:return rec,name,text
                if score<best and score<seed["score"]:
                    save("cached-base",seed,headers,body,d,score)
                best=min(best,score)


def main():
    known=other_claims("");parts={m.name:m for m in modules("usa")}
    pattern=r"= M2C_FIELD\(&target_[a-f0-9]+, [^,]+, [^)]+\) \+"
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
    dest=ROOT/"src/cached_bases/usa";dest.mkdir(parents=True,exist_ok=True);manifest=ROOT/"data/matches"/"cached_bases_usa_matches.tsv"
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
