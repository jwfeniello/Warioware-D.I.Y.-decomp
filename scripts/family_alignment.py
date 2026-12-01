"""Find related gameplay implementations across modules using aligned ARM operations."""
from collections import Counter, defaultdict
from difflib import SequenceMatcher
import json
import struct

from modules import ROOT, modules
from related_functions import functions
from sdk_matches import other_claims, references
from verify import match_rows


def describe(blob, addr, refs):
    words=[w[0] for w in struct.iter_unpack("<I",blob)]
    pools=set()
    for i,w in enumerate(words):
        if w&0x0f7f0000==0x051f0000:
            byte=4*i+8+((w&0xfff) if w&0x800000 else -(w&0xfff))
            if byte%4==0 and 0<=byte<len(blob):pools.add(byte//4)
    ops=[];values={}
    for i,w in enumerate(words):
        ref=refs.get(addr+i*4);cond=w>>28
        if i in pools or ref and ref[0]=="load":
            op=0x100000000
            if not ref:values[i]=w
        elif w&0x0e000000==0x0a000000:
            op=w&0xff000000
        elif w&0x0e000000==0x08000000:
            op=w&0xfff00000 | (w&0x8000) | (w&0x4000)
        elif w&0x0c000000==0x04000000:
            op=w&0xfff00000 | (0x10000 if (w>>16)&15==13 else 0)
            if not w&0x02000000:values[i]=w&0xfff
        elif w&0x0e000090==0x00000090:
            op=w&0xfff000f0
            if w&0x400000 and w&0x60:values[i]=((w>>4)&0xf0)|(w&15)
        elif w&0x0c000000==0:
            if w&0x0ffffff0 in (0x012fff10,0x012fff30):
                op=w&0xfffffff0
            else:
                op=(w&0xfff00000) | ((w&0x70) if not w&0x02000000 else 0)
                if w&0x02000000:
                    v=w&255;rot=(w>>8&15)*2;values[i]=((v>>rot)|(v<<((32-rot)%32)))&0xffffffff
        else:op=w&0xfff000f0
        ops.append(op)
    return tuple(ops),values


def shingles(ops):
    return set(hash(ops[i:i+5]) for i in range(len(ops)-4))


def scan(region):
    sources=functions()
    rows=match_rows();known=other_claims("")
    origins={(r["region"],r["module"],int(r["address"],16)):r["implementation"] for r in rows
             if r["implementation"] in sources and sources[r["implementation"]][0].name.startswith("mw_")}
    donors=[];targets=[];lookup=defaultdict(list)
    for reg in (region,"eur" if region=="usa" else "usa"):
        for m in modules(reg):
            refs=references(reg,m.name)
            for sym,mode,n,a in m.symbols:
                if mode!="arm" or n<40 or n%4:continue
                key=(reg,m.name,a);name=origins.get(key)
                if not name and (key in known or reg!=region):continue
                data=m.data[a-m.base:a-m.base+n]
                ops,values=describe(data,a,refs)
                fingerprint=shingles(ops)
                if len(fingerprint)<3:continue
                if name:
                    idx=len(donors)
                    donors.append((key,name,ops,values))
                    for h in fingerprint:lookup[h].append(idx)
                else:targets.append((key,ops,values,fingerprint))
    print(len(donors),"source donors,",len(targets),"unmatched functions",flush=True)
    found=[]
    for key,ops,values,sh in targets:
        scores=Counter()
        for h in sh:
            choices=lookup.get(h,())
            if not choices or len(choices)>220:continue
            for idx in choices:
                old=donors[idx][2]
                if abs(len(old)-len(ops))<=max(3,.17*len(ops)):
                    scores[idx]+=1 if len(choices)>24 else 4
        options=[]
        for idx,_ in scores.most_common(10):
            orig,name,old,oldvalues=donors[idx]
            diff=SequenceMatcher(None,old,ops,autojunk=False)
            if diff.quick_ratio()<.84:continue
            blocks=diff.get_matching_blocks()
            aligned=sum(b.size for b in blocks)
            similarity=2*aligned/(len(old)+len(ops))
            if similarity<.84:continue
            changes=[(oldvalues[b.a+j],values[b.b+j]) for b in blocks for j in range(b.size)
                     if b.a+j in oldvalues and b.b+j in values and oldvalues[b.a+j]!=values[b.b+j]]
            options.append(dict(origin=orig,name=name,similarity=round(similarity,5),
                                correspondence=[(b.a,b.b,b.size) for b in blocks if b.size],changes=changes))
        if options:found.append(dict(target=key,size=len(ops)*4,options=sorted(options,key=lambda v:-v["similarity"])))
    file=ROOT/"build"/f"aligned-families-{region}.json"
    file.write_text(json.dumps(found))
    print(len(found),"related functions,",sum(g["size"] for g in found),"bytes",flush=True)
    for limit in (.99,.95,.9):
        group=[g for g in found if g["options"][0]["similarity"]>=limit]
        print(limit,len(group),sum(g["size"] for g in group),flush=True)


if __name__=="__main__":
    import sys
    scan(sys.argv[1])
