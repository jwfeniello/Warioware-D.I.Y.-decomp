"""Rank existing C compilations against every unmatched same-sized ARM function."""
import argparse
import bisect
import hashlib
import heapq
import json
import re
import struct
import subprocess
from collections import defaultdict
from pathlib import Path

from compiled_candidates import ID, IGNORED, PREFIX, recipe, spans, symbols
from modules import ROOT, modules
from sdk_matches import other_claims


def windows(chunks, number):
    largest=[(start-end,start,end) for start,end in chunks]
    heapq.heapify(largest)
    while len(largest)<number:
        length,start,end=heapq.heappop(largest)
        half=start+((end-start)//8)*4
        if half<=start:
            heapq.heappush(largest,(length,start,end))
            break
        heapq.heappush(largest,(start-half,start,half))
        heapq.heappush(largest,(half-end,half,end))
    return [(lo,hi) for _,lo,hi in heapq.nsmallest(number,largest)]


def differences(code, wanted, chunks, maximum):
    result=[]
    for start,end in chunks:
        if code[start:end]==wanted[start:end]:continue
        for i in range(start,end,4):
            if code[i:i+4]!=wanted[i:i+4]:
                result.append(i)
                if len(result)>maximum:return None
    return result


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--region",default="usa",choices=("usa","eur"))
    ap.add_argument("--keep",default=8,type=int)
    ap.add_argument("--minimum",default=64,type=int)
    args=ap.parse_args()
    region=args.region;known=other_claims("");targets=defaultdict(list)
    for m in modules(region):
        for sym,mode,size,addr in m.symbols:
            if (region,m.name,addr) in known or mode!="arm" or size%4 or size<args.minimum:continue
            targets[size].append((m.name,addr,m.data[addr-m.base:addr-m.base+size]))
    run=subprocess.run(["rg","--files","--no-ignore","-g","*.o","build"],cwd=ROOT,capture_output=True,check=True)
    folders=[]
    for line in run.stdout.decode().splitlines():
        p=Path(line)
        if len(p.parts)<3 or p.parts[1] in IGNORED or not p.stem.startswith("mw_calls_") or not p.stem.endswith("_arm"):continue
        folder=p.parts[1]
        folders.append((next((i for i,k in enumerate(PREFIX) if folder.startswith(k)),99),p))
    folders.sort()
    cache={}; choices=defaultdict(list);claimed_shapes=defaultdict(set)
    out=ROOT/f"build/compiled-near-{region}.json"
    def report():
        rows=[]
        for group in choices.values():rows.extend(r[-1] for r in group)
        rows.sort(key=lambda r:(r["diffs"],-r["size"],r["mod"],r["addr"]))
        temp=out.with_suffix(".new");temp.write_text(json.dumps(rows));temp.replace(out)
        print(scanned,"objects,",evaluated,"functions,",len(choices),"targets,",len(rows),"candidates",flush=True)
    evaluated=scanned=0
    for _,relative in folders:
        scanned+=1
        file=ROOT/relative
        if not file.with_suffix(".c").is_file():continue
        raw=file.read_bytes()
        for name_at,data,places in symbols(raw,targets):
            evaluated+=1
            if any(x%4 for x in places):continue
            size=len(data);sig=hash((data,places))
            if sig not in cache:
                cuts=list(spans(size,places));cap=2 if size<112 else 3 if size<320 else 5
                if not cuts:cache[sig]=None;continue
                bands=[(a,b,data[a:b]) for a,b in windows(cuts,cap+1)]
                matches=[]
                for mod,addr,wanted in targets[size]:
                    if not any(wanted[a:b]==sample for a,b,sample in bands):continue
                    delta=differences(data,wanted,cuts,cap)
                    if delta is not None and delta:matches.append((mod,addr,tuple(delta)))
                cache[sig]=matches or None
            if not cache[sig]:continue
            name=raw[name_at:raw.index(0,name_at)].decode(errors="replace")
            if not ID.match(name):continue
            source_tuple=name.split("_",3)
            for mod,addr,diff in cache[sig]:
                key=(mod,addr)
                # Reserve independent C formulations of near-identical code.
                # Prefer sources recovered at this function's own address.
                direct=(source_tuple[0]==mod and source_tuple[1]==f"{addr:08x}" and source_tuple[2]==region)
                group=choices[key];shape=(sig,relative.parts[1],direct)
                if shape in claimed_shapes[key]:continue
                rank=(len(diff),not direct,len(name),str(relative))
                if len(group)>=args.keep and rank>=group[-1][0]:continue
                record=dict(mod=mod,addr=addr,size=size,diffs=len(diff),offsets=diff,file=str(relative),name=name)
                group.append((rank,shape,record));group.sort(key=lambda x:x[0])
                claimed_shapes[key].add(shape)
                if len(group)>args.keep:
                    _,discard,_=group.pop();claimed_shapes[key].remove(discard)
        if scanned%8000==0:report()
    report()


if __name__=="__main__":main()
