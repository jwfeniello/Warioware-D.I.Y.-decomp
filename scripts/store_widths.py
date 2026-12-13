"""Recover the element widths of related pointer stores in USA code."""
import argparse
import csv
import itertools
import json
import re
import threading
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor, as_completed
from difflib import SequenceMatcher
from pathlib import Path

from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM
from cache_types import compile_group
from compiled_candidates import extracts, recipe
from modules import ROOT, modules
from refine_matches import arm_tokens
from runtime_calls import bind_runtime
from sdk_matches import COLUMNS, other_claims
from verify import address_functions, resolve_at
from word_objects import call_args

MOV=re.compile(r"^(r[0-3]), (r[0-9]+|sb|sl|fp|ip|#-?(?:0x[a-f0-9]+|\d+))$")
REGISTER={"sb":"r9","sl":"r10","fp":"r11","ip":"r12"}
BRANCH=re.compile(r"b(?:eq|ne|hs|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le|al)?$")
CALL=re.compile(r"\b(target_([a-f0-9]{8})(?:_a\d+)?(?:_pair)?)\(")


def store_forms(head,body):
    # Group accesses through the same global or object. Palette entries and
    # other homogeneous arrays can have many writes with the same width.
    groups=defaultdict(list)
    pattern=r"(?m)^\s*(?:\(\s*)?\*\s*\(\s*\*?\s*\(\s*(u32|s32|uint|int|undefined4|u16|s16|ushort|undefined2|u8|s8|uchar|undefined1)\s*\*(?:\s*\*)?\s*\)\s*([^;\n=]+?)\s*\)*\s*=(?!=)"
    for m in re.finditer(pattern,body):
        symbols=re.findall(r"\b(?:target_[0-9a-f]{8}|arg\d+|temp_\w+|[av]\d+)\b",m[2])
        if not symbols:continue
        groups[m[1],symbols[0]].append(m.span(1))
    for (old,sym),positions in groups.items():
        for typ in ("u16","u8","u32"):
            if typ==old:continue
            updated=body
            for i,j in reversed(positions):updated=updated[:i]+typ+updated[j:]
            yield head,updated


def attempt(ent,part,region):
    addr=ent["addr"];orig=ent["name"];objfile=ROOT/ent["file"]
    obj=address_functions(objfile).get(orig)
    if not obj:return
    raw=resolve_at(bind_runtime(orig,obj),addr)
    if not raw or len(raw)%4:return
    wanted=part.data[addr-part.base:addr-part.base+ent["size"]]
    if len(raw)>len(wanted)+16:return
    donor=extracts(objfile.with_suffix(".c"),orig)
    if not donor:return
    head,body=donor
    ident=f"{part.name}_{addr:08x}_{region}_store_widths";opts=recipe(objfile.stem)
    temp=ROOT/"build/store-widths"/region/str(threading.get_ident());temp.mkdir(parents=True,exist_ok=True)
    path=temp/f"mw_calls_{opts}trial_arm.c"
    variants=defaultdict(list)
    for h,b in set(store_forms(head,body)):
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
    output=ROOT/"src/store_widths"/region;output.mkdir(parents=True,exist_ok=True)
    manifest=ROOT/"data/matches"/f"store_widths_{region}_matches.tsv";matched=0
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
