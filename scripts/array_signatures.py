"""Apply the verified array-runtime signatures to whole game constructors and destructors."""
import csv
import hashlib
import json
import re
import subprocess
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from compiler_feedback import opt_tag, save
from m2c_matches import COLUMNS, emit
from modules import ROOT, modules
from refine_matches import score_batch
from sdk_matches import other_claims
from word_objects import call_args


def variants(body, headers, decls):
    calls = list(re.finditer(r"\b(target_020b(?:5f70|6020)(?:_a[45])?)\(",body))
    cb = set()
    for match in calls:
        args,_=call_args(body,match.end())
        if len(args) in (4,5):
            for arg in args[3:]:
                cb.update(re.findall(r"target_[a-f0-9]{8}(?:_a\d+)?",arg))
    callees = {m[1] for m in calls}
    for pointer in ("M2C_UNK ArrayElement()", "void *ArrayElement(void *)", "void ArrayElement(void *)"):
        for typed_callbacks in (False,True):
            d=[]
            for decl in decls:
                matches=[name for name in callees if re.search(r"\b"+name+r"\(",decl)]
                if matches:
                    name=matches[0]
                    extra=", ArrayElement *" if "5f70" in name else ""
                    decl=f"extern void {name}(void *, unsigned, unsigned, ArrayElement *{extra});"
                elif typed_callbacks:
                    for name in cb:
                        if re.search(r"\b"+name+r"\b",decl):
                            decl=f"extern ArrayElement {name};";break
                d.append(decl)
            yield [*headers,"typedef "+pointer+";"],d


def work(task):
    mod, addr, want, seeds=task
    seen=set();best=1.0;count=0
    tmp=ROOT/"build/array-signatures"/mod/f"{addr:08x}"
    tmp.mkdir(parents=True,exist_ok=True)
    for doc, seed in sorted(seeds,key=lambda pair:pair[1]["score"]):
        headers=doc["structs"];body=seed["body"];row=seed["row"]
        ident=f"{mod}_{addr:08x}_usa_array_calls"
        opt=opt_tag(seed); path=tmp/f"mw_calls_typed_{opt}{ident}_{row[4]}.c"
        for h,d in variants(body,headers,seed["decls"]):
            source=body.replace(row[-1]+"(",ident+"(",1)
            record=row[:-1]+[ident]
            item={ident:(record,source,d,want)}
            text=emit(h,item)[0];key=(opt,hashlib.sha256(text.encode()).digest())
            if key in seen:continue
            seen.add(key);count+=1
            for _,score in score_batch(path,h,item,row[4]):
                if score==0:
                    return record,path.name,text,count,best
                if score<best:
                    best=score
                    if score<seed["score"]:save("arraycalls",seed,h,body,d,score)
    return None,None,None,count,best


def main():
    parts={p.name:p for p in modules("usa")}
    known=other_claims("")
    near=ROOT/"build/refine/usa"
    r=subprocess.run(["rg","-l","--no-ignore","-g","*.json","target_020b5f70|target_020b6020",near],capture_output=True,check=False)
    if r.returncode>1:raise RuntimeError(r.stderr.decode(errors="replace"))
    batches=defaultdict(list)
    for file in r.stdout.decode().splitlines():
        doc=json.loads(Path(file).read_text())
        for s in doc["candidates"]:
            region,mod,_,addr,_,size,_=s["row"];a=int(addr,16)
            if ("usa",mod,a) not in known and re.search(r"\btarget_020b(?:5f70|6020)(?:_a[45])?\(",s["body"]):
                batches[mod,a,size].append((doc,s))
    tasks=[(mod,a,parts[mod].data[a-parts[mod].base:a-parts[mod].base+size],seeds)
           for (mod,a,size),seeds in batches.items()]
    print(len(tasks),"functions",sum(map(len,batches.values())),"source candidates",flush=True)
    dest=ROOT/"src/array_runtime/usa";dest.mkdir(parents=True,exist_ok=True)
    manifest=ROOT/"data/matches"/"array_calls_usa_matches.tsv"
    with ThreadPoolExecutor(2) as pool:
        for task,res in zip(tasks,pool.map(work,tasks)):
            rec,name,text,count,best=res
            print(task[0],hex(task[1]),count,best, bool(rec),flush=True)
            if rec and ("usa",task[0],task[1]) not in other_claims(""):
                (dest/name).write_text(text)
                new=not manifest.exists()
                with manifest.open("a",newline="") as f:
                    w=csv.writer(f,delimiter="\t",lineterminator="\n")
                    if new:w.writerow(COLUMNS)
                    w.writerow(rec)

if __name__=="__main__":main()
