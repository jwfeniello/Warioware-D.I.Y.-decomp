"""Compare C variable lifetimes and declaration order to register allocation in USA routines."""
import argparse
import csv
import json
import re
import threading
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path

from cache_types import compile_group
from compiled_candidates import extracts, recipe
from modules import ROOT, modules
from runtime_calls import bind_runtime
from sdk_matches import COLUMNS, other_claims
from verify import address_functions, resolve_at

def register_forms(head,body):
    prefix,separator,statements=body.partition("{")
    if not separator:return
    variables=list(re.finditer(r"(?m)^([ \t]+)(s32|u32|int|uint|u8|s8|s16|u16|short|unsigned int|void \*|s32 \*)\s*(\w+);[ \t]*$",statements))
    if not 2<=len(variables)<=24:return
    end=variables[-1].end();decls=statements[:end];code=statements[end:]
    live={}
    for v in variables:
        occurrences=list(re.finditer(r"\b"+v[3]+r"\b",code))
        if occurrences:live[v[3]]=occurrences[0].start(),occurrences[-1].end()
    for i,x in enumerate(variables):
        for y in variables[i+1:]:
            yield head,prefix+"{"+decls[:x.start()]+y[0]+decls[x.end():y.start()]+x[0]+decls[y.end():]+code
            if x[2]!=y[2] or x[3] not in live or y[3] not in live:continue
            a,b=live[x[3]];c,d=live[y[3]]
            if not (b<c or d<a):continue
            if re.search(r"&\s*\b(?:"+x[3]+"|"+y[3]+r")\b",code):continue
            yield head,prefix+"{"+decls[:y.start()]+decls[y.end():]+re.sub(r"\b"+y[3]+r"\b",x[3],code)
    for x in variables:
        if x[3] not in live:continue
        for match in re.finditer(r"(?m)^\s*"+x[3]+r"\s*=\s*(?![=])",code):
            if match.start()<=live[x[3]][0]:continue
            rhs=code[match.end():].partition(";")[0]
            if re.search(r"\b"+x[3]+r"\b",rhs):continue
            # Only split a sequence at function block scope, outside branches and loops.
            if code[:match.start()].count("{")!=code[:match.start()].count("}"):continue
            fresh=x[3]+"_next"
            yield head,prefix+"{"+decls+"\n    "+x[2]+" "+fresh+";"+code[:match.start()]+re.sub(r"\b"+x[3]+r"\b",fresh,code[match.start():])
def attempt(ent,part,region):
    addr=ent["addr"];orig=ent["name"];objfile=ROOT/ent["file"]
    obj=address_functions(objfile).get(orig)
    if not obj:return
    raw=resolve_at(bind_runtime(orig,obj),addr)
    if not raw or len(raw)%4:return
    wanted=part.data[addr-part.base:addr-part.base+ent["size"]]
    if len(raw)>len(wanted)+128:return
    donor=extracts(objfile.with_suffix(".c"),orig)
    if not donor:return
    head,body=donor
    ident=f"{part.name}_{addr:08x}_{region}_variable_lifetimes";opts=recipe(objfile.stem)
    temp=ROOT/"build/variable-lifetimes"/region/str(threading.get_ident());temp.mkdir(parents=True,exist_ok=True)
    path=temp/f"mw_calls_{opts}trial_arm.c"
    variants=defaultdict(list)
    for h,b in set(register_forms(head,body)):
        variants[h].append(b.replace(orig+"(",ident+"(",1))
    for h,arr in variants.items():
        for start in range(0,len(arr),24):
            batch={}
            for i,b in enumerate(arr[start:start+24]):
                k=ident+"_v"+str(i);batch[k]=b.replace(ident+"(",k+"(",1)
            objects=compile_group(path,h,batch)
            for k in batch.keys()&objects.keys():
                if resolve_at(bind_runtime(k,objects[k]),addr)!=wanted:continue
                src=batch[k].replace(k+"(",ident+"(",1)
                final=compile_group(path,h,{ident:src}).get(ident)
                if final and resolve_at(bind_runtime(ident,final),addr)==wanted:
                    return f"mw_calls_{opts}{ident}_arm.c",h.rstrip()+"\n\n"+src.strip()+"\n",ident


def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument("--jobs",type=int,default=2)
    ap.add_argument("--index",type=Path)
    ap.add_argument("--max-distance",type=int,default=8);ap.add_argument("--region",choices=["usa","eur"],default="usa");args=ap.parse_args()
    region=args.region
    known=other_claims("");parts={m.name:m for m in modules(region)}
    entries=defaultdict(list)
    for ent in json.loads((args.index or ROOT/f"build/compiled-aligned-{region}.json").read_text()):
        if ent["diffs"]<=args.max_distance and (region,ent["mod"],ent["addr"]) not in known:
            entries[ent["mod"],ent["addr"]].append(ent)
    def work(key):
        for ent in entries[key]:
            hit=attempt(ent,parts[key[0]],region)
            if hit:return hit
    output=ROOT/"src/guided_codegen"/region;output.mkdir(parents=True,exist_ok=True)
    manifest=ROOT/"data/matches"/f"guided_codegen_{region}_matches.tsv";matched=0
    with ThreadPoolExecutor(args.jobs) as pool:
        jobs={pool.submit(work,key):key for key in entries}
        for i,job in enumerate(as_completed(jobs),1):
            mod,addr=jobs[job];hit=job.result()
            if hit and (region,mod,addr) not in other_claims(""):
                file,text,name=hit
                (output/file).write_text(text)
                sym,mode,size,_=next(s for s in parts[mod].symbols if s[3]==addr)
                new=not manifest.exists()
                with manifest.open("a",newline="") as f:
                    w=csv.writer(f,delimiter="\t",lineterminator="\n")
                    if new:w.writerow(COLUMNS)
                    w.writerow((region,mod,sym,hex(addr),mode,size,name))
                print("match",mod,hex(addr),size,flush=True);matched+=1
            if i%40==0 or i==len(jobs):print(i,"/",len(jobs),matched,"matches",flush=True)


if __name__=="__main__":main()
