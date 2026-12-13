"""Fold redundant temporary addresses of subobjects into their uses."""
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
    changes=[]
    for m in re.finditer(r"(?m)^\s*(\w+) = (&arg\d+->(?:padding_\w+\[[^\]\n]+\]|field_\w+));",body):
        var,value=m.groups();tail=body[m.end():]
        if re.search(r"\b"+var+r"\s*=(?!=)",tail):continue
        ref=r"(?:\(\(void \*\)"+var+r"\)|\b"+var+r"\b)"
        if not re.search(ref,tail):continue
        change=body[:m.start()]+re.sub(ref,value,tail)
        changes.append((m,ref,value));yield change,seed["decls"]
    if len(changes)>1:
        new=body
        for m,ref,value in reversed(changes):
            new=new[:m.start()]+re.sub(ref,value,new[m.end():])
        yield new,seed["decls"]


def solve(key, inputs, part):
    addr=key[1];mode,size=next((k,n) for _,k,n,a in part.symbols if a==addr)
    want=part.data[addr-part.base:addr-part.base+size]
    ident=f"{part.name}_{addr:08x}_usa_subobject_address";seen=set();best=1.0
    folder=ROOT/"build/subobject-address"/str(threading.get_ident());folder.mkdir(parents=True,exist_ok=True)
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
                    save("subobject-address",seed,headers,body,d,score)
                best=min(best,score)


def main():
    known=other_claims("");parts={m.name:m for m in modules("usa")}
    pattern=r"= &arg[0-9]+->(padding_|field_)"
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
    dest=ROOT/"src/subobject_addresses/usa";dest.mkdir(parents=True,exist_ok=True);manifest=ROOT/"data/matches"/"subobject_addresses_usa_matches.tsv"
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
