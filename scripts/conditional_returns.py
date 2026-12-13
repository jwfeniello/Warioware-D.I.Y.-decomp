"""Try equivalent early returns in terminal if/else blocks of candidate C functions."""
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

def guard_forms(body):
    tail=re.search(r"return\s+(-?(?:0x[0-9a-fA-F]+|\d+))\s*;\s*}\s*$",body)
    if not tail or re.search(r"\b(?:goto|case|default|for|while|do)\b",body):return
    fallback=tail[0].split(";")[0]+";"
    for test in re.finditer(r"(?m)^([ \t]*)if \(([^\n]+)\) \{",body[:tail.start()]):
        depth=1
        for brace in re.finditer(r"[{}]",body[test.end():]):
            depth+=1 if brace[0]=="{" else -1
            if depth==0:break
        else:continue
        closing=test.end()+brace.start()
        if not re.fullmatch(r"[\s}]*",body[closing+1:tail.start()]):continue
        cond=test[2];guard="!("+cond+")"
        if re.fullmatch(r"\w+ != (?:NULL|0)",cond):guard=cond.replace(" != "," == ")
        yield body[:test.start()]+test[1]+"if ("+guard+") "+fallback+"\n"+body[test.end():closing]+body[closing+1:]


def return_forms(head,body):
    for first in guard_forms(body):
        yield head,first
        for second in guard_forms(first):yield head,second
    if re.search(r"\b(?:for|while|do|switch|goto)\b",body):return
    tail=re.search(r"return\s+(-?(?:0x[0-9a-fA-F]+|\d+))\s*;\s*}\s*$",body)
    if not tail:return
    ret="return "+tail[1]+";"
    for block in re.finditer(r"(?m)^( *)(?:}\s*else\s*\{)([^{}]*)^\1}",body):
        after=body[block.end():]
        if not re.fullmatch(r"(?:\s|}|"+re.escape(ret)+r")*",after):continue
        if "return" in block[2]:continue
        for first,second in [(True,False),(False,True),(True,True)]:
            replacement=block[0].replace("} else", (ret+" " if first else "")+"} else",1)
            if second:replacement=replacement[:-1]+ret+" }"
            yield head,body[:block.start()]+replacement+after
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
    ident=f"{part.name}_{addr:08x}_{region}_conditional_returns";opts=recipe(objfile.stem)
    temp=ROOT/"build/conditional-returns"/region/str(threading.get_ident());temp.mkdir(parents=True,exist_ok=True)
    path=temp/f"mw_calls_{opts}trial_arm.c"
    variants=defaultdict(list)
    for h,b in set(return_forms(head,body)):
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
