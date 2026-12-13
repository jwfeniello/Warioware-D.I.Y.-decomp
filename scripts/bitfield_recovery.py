"""Recover contiguous bitfields in USA game structures."""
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
    edits=[]
    pattern=r"(?m)^([ \t]*)([^\n;]+?) = ([^\n;]+? & ~(0[xX][0-9a-fA-F]+|\d+)\b[^\n;]*? \| [^\n;]+);$"
    for mat in re.finditer(pattern,body):
        pad,lhs,rhs,mask=mat.groups()
        if lhs not in rhs or not ("FIELD(" in lhs or "->" in lhs or "[" in lhs):continue
        mask=int(mask,0)
        if not mask:continue
        pos=(mask&-mask).bit_length()-1;width=(mask>>pos).bit_length()
        if mask!=((1<<width)-1)<<pos:continue
        value=rhs.split(" | ")[-1].strip()
        literal=re.fullmatch(r"(0[xX][a-fA-F0-9]+|\d+)[uU]?\)*",value)
        if literal:
            num=int(literal[1],0)
            if num&~mask:continue
            value=str(num>>pos)
        else:
            var=re.search(r"\b((?:arg|var_|temp_)\w*)\s*(?:<<|&)",value)
            if not var:continue
            value=var[1]
        typ="unsigned char" if mask<256 and not re.search(r"\b(?:s32|u32|s16|u16) \*",lhs) else "unsigned short" if mask<65536 and not re.search(r"\b(?:s32|u32) \*",lhs) else "unsigned int"
        skip=f"{typ} : {pos}; " if pos else ""
        statement=pad+"((struct { "+skip+f"{typ} value : {width};"+" } *)&("+lhs+"))->value = "+value+";"
        edits.append((mat[0],statement))
    if edits:
        changed=body
        for old,new in edits:
            yield body.replace(old,new),seed["decls"]
            changed=changed.replace(old,new)
        yield changed,seed["decls"]


def solve(key, inputs, part):
    addr=key[1];mode,size=next((k,n) for _,k,n,a in part.symbols if a==addr)
    want=part.data[addr-part.base:addr-part.base+size]
    ident=f"{part.name}_{addr:08x}_usa_bitfield";seen=set();best=1.0
    folder=ROOT/"build/bitfield-recovery"/str(threading.get_ident());folder.mkdir(parents=True,exist_ok=True)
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
                    save("bitfield",seed,headers,body,d,score)
                best=min(best,score)


def main():
    known=other_claims("");parts={m.name:m for m in modules("usa")}
    pattern=r" & ~"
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
    dest=ROOT/"src/bitfield_recovery/usa";dest.mkdir(parents=True,exist_ok=True);manifest=ROOT/"data/matches"/"bitfields_usa_matches.tsv"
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
