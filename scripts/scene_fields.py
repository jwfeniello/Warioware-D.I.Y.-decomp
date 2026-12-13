"""Recover scene configuration receivers and byte offsets into scene objects."""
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
    decls=seed["decls"]
    cases=[(body,decls)]
    receiver="target_020c94f4"
    if receiver in body:
        for m in re.finditer(r"\b(target_02003e9c(?:_a0)?)\(\s*\)",body):
            name=m[1];alias=name.replace("_a0","_a1")
            if not any(receiver in d for d in decls) and receiver not in body[:m.start()]:continue
            hdr=[re.sub(re.escape(name)+r"\((?:void)?\)",alias+"(void *)",d) for d in decls]
            cases.append((body[:m.start()]+alias+"(&"+receiver+")"+body[m.end():],hdr))
    for text,headers in cases:
        if text!=body:yield text,headers
        fields=list(dict.fromkeys(re.findall(r"&\w+->field_[a-f0-9]+(?=\s*\+\s*(?:0x[0-9a-fA-F]+|\d+))",text)))
        groups=[[f] for f in fields]+([fields] if len(fields)>1 else [])
        for fields_to_cast in groups:
            changed=text
            for fld in fields_to_cast:
                changed=re.sub(re.escape(fld)+r"(?=\s*\+)","(u8 *)"+fld,changed)
            yield changed,headers


def solve(key, inputs, part):
    addr=key[1];mode,size=next((k,n) for _,k,n,a in part.symbols if a==addr)
    want=part.data[addr-part.base:addr-part.base+size]
    ident=f"{part.name}_{addr:08x}_usa_scene_fields";seen=set();best=1.0
    folder=ROOT/"build/scene-field-recovery"/str(threading.get_ident());folder.mkdir(parents=True,exist_ok=True)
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
                    save("scene-field",seed,headers,body,d,score)
                best=min(best,score)


def main():
    known=other_claims("");parts={m.name:m for m in modules("usa")}
    pattern=r"target_02003e9c|&[A-Za-z0-9_]+->field_[a-f0-9]+ \+"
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
    dest=ROOT/"src/scene_fields/usa";dest.mkdir(parents=True,exist_ok=True);manifest=ROOT/"data/matches"/"scene_fields_usa_matches.tsv"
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
