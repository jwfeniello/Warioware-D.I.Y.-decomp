"""Find C candidates whose ARM instruction sequences differ by a few edits."""
import argparse
import json
import struct
import subprocess
import sys
from collections import defaultdict
from pathlib import Path
from compiled_candidates import ID, IGNORED, PREFIX, symbols
from modules import ROOT, modules
from sdk_matches import other_claims, references

sys.path.insert(0,str(ROOT/"tools/cache-search-python"))
from rapidfuzz.distance import Levenshtein


def tokens(data,places):
    out=[]
    for n,(w,) in enumerate(struct.iter_unpack("<I",data)):
        if w & 0x0e000000 == 0x0a000000:
            out.append(w&0xff000000)
        elif n*4 in places:
            out.append(0x100000000)
        elif w & 0x0f7f0000 == 0x051f0000:
            out.append(w&0xff7ff000)
        else:
            out.append(w)
    return out


def instruction_shapes(data, places):
    result = []
    for i, word in enumerate(tokens(data, places)):
        if word > 0xffffffff:
            result.append(word)
        elif word & 0x0e000000 == 0x0a000000:
            result.append(word & 0xff000000)
        elif word & 0x0ffffff0 in (0x012fff10, 0x012fff30):
            result.append(word & 0xfffffff0)
        elif word & 0x0c000000 == 0x04000000:
            result.append(word & (0xfff00fff if not word & 0x02000000 else 0xfff00ff0))
        elif word & 0x0e000000 == 0x08000000:
            result.append(word & 0xfff00000)
        elif word & 0x0e000090 == 0x00000090:
            result.append(word & 0xfff000f0)
        elif word & 0x0c000000 == 0:
            result.append(word & (0xfff00fff if word & 0x02000000 else 0xfff00ff0))
        else:
            result.append(word)
    return result


def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument("--region",default="usa")
    ap.add_argument("--minimum",type=int,default=40);ap.add_argument("--keep",type=int,default=4)
    ap.add_argument("--max-distance",type=int,default=18)
    ap.add_argument("--maximum",type=int,help="maximum candidate function size in bytes")
    ap.add_argument("--output",type=Path)
    ap.add_argument("--instruction-shapes",action="store_true",help="rank source candidates with register assignments masked")
    opts=ap.parse_args();reg=opts.region;known=other_claims("");targets={};sizes=set()
    tokenize=instruction_shapes if opts.instruction_shapes else tokens
    for m in modules(reg):
        refs=references(reg,m.name)
        for _,mode,n,addr in m.symbols:
            if (reg,m.name,addr) in known or mode!="arm" or n%4 or n<opts.minimum or (opts.maximum is not None and n>opts.maximum):continue
            raw=m.data[addr-m.base:addr-m.base+n]
            loc={i for i in range(0,n,4) if addr+i in refs and refs[addr+i][0]=="load"}
            maximum=min(opts.max_distance,max(3,n//20))
            targets[m.name,addr]=n,tokenize(raw,loc),maximum
            sizes.update(range(max(4,n-maximum*4),n+(maximum+1)*4,4))
    r=subprocess.run(["rg","--files","--no-ignore","-g","*.o","build"],cwd=ROOT,capture_output=True,check=True)
    files=[]
    for f in r.stdout.decode().splitlines():
        p=Path(f)
        if len(p.parts)<3 or p.parts[1] in IGNORED or not p.stem.startswith("mw_calls_") or not p.stem.endswith("_arm"):continue
        files.append((next((i for i,v in enumerate(PREFIX) if p.parts[1].startswith(v)),99),p))
    files.sort()
    out=opts.output or ROOT/f"build/compiled-aligned-{reg}.json";seen={};kept=defaultdict(list);count=0
    def publish():
        data=[r for options in kept.values() for _,_,r in options]
        data.sort(key=lambda r:(r["diffs"],-r["size"],r["mod"],r["addr"]))
        tmp=out.with_suffix(".new");tmp.write_text(json.dumps(data));tmp.replace(out)
        print(i,"/",len(files),count,"own-function candidates",len(kept),"targets",len(data),"sources",flush=True)
    for i,(_,p) in enumerate(files,1):
        path=ROOT/p
        if not path.with_suffix(".c").is_file():continue
        raw=path.read_bytes()
        for at,code,places in symbols(raw,sizes):
            if len(code)%4:continue
            name=raw[at:raw.index(0,at)].decode(errors="replace")
            if not ID.match(name):continue
            fields=name.split("_",3);key=fields[0],int(fields[1],16)
            if fields[2]!=reg or key not in targets:continue
            size,expected,maximum=targets[key]
            if abs(len(code)-size)>maximum*4:continue
            count+=1;sig=hash((key,code,places))
            if sig in seen:score=seen[sig]
            else:
                score=Levenshtein.distance(tokenize(code,set(places)),expected,score_cutoff=maximum)
                seen[sig]=score
            if score>maximum:continue
            group=kept[key]
            record=dict(mod=key[0],addr=key[1],file=str(p),name=name,size=size,diffs=score,candidate_size=len(code))
            # Retain distinct instruction sequences for the source-level solver.
            if any(s==sig for _,s,_ in group):continue
            rank=(score,abs(size-len(code)),len(name))
            if len(group)>=opts.keep and rank>=group[-1][0]:continue
            group.append((rank,sig,record));group.sort(key=lambda v:v[0])
            if len(group)>opts.keep:group.pop()
        if i%12000==0:publish()
    publish()


if __name__=="__main__":main()
