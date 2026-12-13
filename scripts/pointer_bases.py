"""Recover byte-pointer bases in USA indexed memory accesses."""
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


def split_add(expr):
    expr=expr.strip()
    while expr.startswith("(") and expr.endswith(")"):
        depth=0
        for i,char in enumerate(expr):
            depth+=(char=="(")-(char==")")
            if depth==0:break
        if i!=len(expr)-1:break
        expr=expr[1:-1].strip()
    depth=0
    for i in range(len(expr)-1,-1,-1):
        c=expr[i];depth+=(c==")")-(c=="(")
        if depth==0 and expr[i:i+3]==" + ":
            return expr[:i],expr[i+3:]


def variants(seed):
    body=seed["body"];changes=[]
    for m in re.finditer(r"\b(?:M2C_FIELD|VOL_FIELD)\(",body):
        args,end=call_args(body,m.end())
        if len(args)!=3:continue
        base=args[0];pair=split_add(base)
        if not pair:continue
        left,right=pair
        if not re.search(r"\b(?:var_|arg|temp_)",right):continue
        for base_expr in (f"((u8 *)({left}) + ({right}))",f"((u8 *)({right}) + ({left}))"):
            replacement=body[m.start():end].replace(base,base_expr,1)
            changes.append((body[m.start():end],replacement))
    for old,new in changes:yield body.replace(old,new),seed["decls"]
    for direction in (0,1):
        candidate=body
        for old,new in changes[direction::2]:candidate=candidate.replace(old,new)
        if candidate!=body:yield candidate,seed["decls"]


def solve(key, inputs, part):
    addr=key[1];mode,size=next((k,n) for _,k,n,a in part.symbols if a==addr)
    want=part.data[addr-part.base:addr-part.base+size]
    ident=f"{part.name}_{addr:08x}_usa_pointer_base";seen=set();best=1.0
    folder=ROOT/"build/pointer-base"/str(threading.get_ident());folder.mkdir(parents=True,exist_ok=True)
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
                    save("pointer-base",seed,headers,body,d,score)
                best=min(best,score)


def main():
    known=other_claims("");parts={m.name:m for m in modules("usa")}
    pattern=r"(M2C_FIELD|VOL_FIELD)\(.* \+ (arg|temp_|var_)"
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
    dest=ROOT/"src/pointer_bases/usa";dest.mkdir(parents=True,exist_ok=True);manifest=ROOT/"data/matches"/"pointer_bases_usa_matches.tsv"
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
