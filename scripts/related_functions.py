"""Identify related ARM functions by their operation sequence and recover changed C constants."""
import argparse
import csv
import hashlib
import json
import re
import struct
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from itertools import chain
from pathlib import Path

from modules import ROOT, modules
from sdk_matches import COLUMNS, bind, references
from verify import address_functions, compile_c, match_rows, resolve_at


def shape(data, addr, refs):
    # External call/data relocations are bound separately for every candidate.
    encoded=[]
    values={}
    for i,(word,) in enumerate(struct.iter_unpack("<I",data)):
        ref=refs.get(addr+4*i)
        if ref and ref[0] in ("load","arm_call","arm_branch","arm_call_thumb"):
            token=0 if ref[0]=="load" else (word>>24)<<24
            encoded.append(token)
            continue
        if (word&0x0e000000)==0x02000000:
            bits=word&0xff
            rot=((word>>8)&15)*2
            value=((bits>>rot)|(bits<<((32-rot)%32)))&0xffffffff
            token=word&~0xfff
        elif (word&0x0e000000)==0x04000000:
            value=word&0xfff
            token=word&~0xfff
        elif (word&0x0e400090)==0x00400090 and word&0x60:
            value=((word>>4)&0xf0)|(word&15)
            token=word&~0xf0f
        else:
            token=word
            value=None
        encoded.append(token)
        if value is not None:
            values[i]=value
    return hashlib.blake2s(struct.pack(f"<{len(encoded)}I",*encoded),digest_size=16).digest(),values


def functions():
    # Names in generated sources have a module/address prefix. Static helpers
    # remain in the preamble. Extract only complete, non-assembly definitions.
    symbol=re.compile(r"(?m)^(?:[\w\t *]+\s+|\w+\s*\*+)\b((?:main|itcm|dtcm|ov\d+)_\w+)\([^;{}\n]*\)\s*\{")
    result={}
    for file in (ROOT/"src").rglob("*.c"):
        if "families" in file.parts:
            continue
        contents=file.read_text(errors="replace")
        defs=list(symbol.finditer(contents))
        if not defs:
            continue
        head=contents[:defs[0].start()]
        for m in defs:
            end=contents.find("\n}",m.end())
            if end<0:
                continue
            result[m[1]]=(file,head,contents[m.start():end+2])
    return result


def candidates(region,sources,old):
    rows=match_rows()
    known={(r["region"],r["module"],int(r["address"],16)):r["implementation"] for r in rows}
    aliases=json.loads((ROOT/"data/transfer_sources.json").read_text())
    donors=defaultdict(list)
    targets=[]
    for reg in (region,"eur" if region=="usa" else "usa"):
        for m in modules(reg):
            refs=references(reg,m.name)
            for sym,mode,size,addr in m.symbols:
                if mode!="arm" or size<16 or size%4:
                    continue
                impl=known.get((reg,m.name,addr))
                if impl in aliases:
                    impl=aliases[impl]["source"]
                if impl and impl not in sources or not impl and reg!=region:
                    continue
                off=addr-m.base
                data=m.data[off:off+size]
                key,values=shape(data,addr,refs)
                if impl:
                    donors[key].append((impl,values))
                else:
                    targets.append((key,values,(region,m.name,sym,hex(addr),mode,size),data))
    work=[]
    for key,vals,row,data in targets:
        options=[]
        seen=set()
        for impl,oldvals in donors[key]:
            if impl in seen:
                continue
            seen.add(impl)
            diffs=[(oldvals[i],v) for i,v in vals.items() if i in oldvals and oldvals[i]!=v]
            if 0<len(diffs)<=48 and len(set(diffs))<=12:
                options.append((len(set(diffs)),impl,diffs))
        if options:
            work.append((row,data,sorted(options)[:12]))
    return sorted(work,key=lambda t:-t[0][5])


NUMBER=re.compile(r"(?<![\w.])(?:0[xX][\da-fA-F]+|[0-9]+)(?:[uUlL]*)\b")
def edits(body,diffs):
    numbers=list(NUMBER.finditer(body))
    mapping=defaultdict(set)
    for a,b in diffs:
        mapping[a].add(b)
    # Large member offsets can be split by the backend into ADD and LDR immediates.
    for i,(a,b) in enumerate(diffs):
        for c,d in diffs[max(i+1,0):i+4]:
            if a!=c and b!=d:
                mapping[a+c].add(b+d)
    def val(m):
        return int(m[0].rstrip("uUlL"),0)
    def subst(m,new):
        suffix=re.search(r"[uUlL]*$",m[0])[0]
        return (hex(new) if m[0].lower().startswith("0x") or new>=10 else str(new))+suffix
    stable={a:next(iter(bs)) for a,bs in mapping.items() if len(bs)==1}
    if stable:
        yield NUMBER.sub(lambda m:subst(m,stable[val(m)]) if val(m) in stable else m[0],body)
    for m in numbers:
        for v in sorted(mapping.get(val(m),())):
            yield body[:m.start()]+subst(m,v)+body[m.end():]
    # Repeated old values can represent distinct members, for example two
    # initial flags where only the first differs. Preserve source occurrence order.
    for a,bs in mapping.items():
        occurrences=[m for m in numbers if val(m)==a]
        ordered=[b for original,b in diffs if original==a]
        if len(occurrences)>=2 and len(occurrences)==len(ordered):
            variants=dict(stable)
            at={m.start():b for m,b in zip(occurrences,ordered)}
            yield NUMBER.sub(lambda m:subst(m,at.get(m.start(),variants.get(val(m),val(m)))),body)


def recover(work,sources,workdir,out):
    row,wanted,options=work
    region,module,sym,addr_str,mode,size=row
    addr=int(addr_str,16)
    stable=f"{module}_{addr:08x}_{region}_family"
    for _,impl,diffs in options:
        original,head,source=sources[impl]
        if not original.name.startswith("mw_"):
            continue
        # Match the donor compiler, optimization, interworking, and ABI settings.
        prefix="mw_calls_"+("typed_" if "_typed_" in original.name else "")+("size_" if "size_" in original.name else "")
        version=next((v for v in ("sp1p5","dsi12","cw12") if "_"+v+"_" in original.name),"sp2p4")
        name=prefix+version+"_"+stable+"_arm.c"
        path=workdir/name
        variants=list(dict.fromkeys(edit for edit in edits(source,diffs) if edit!=source))[:120]
        if not variants:
            continue
        group={stable+"_v"+str(i):v for i,v in enumerate(variants)}
        def rename(text,old,new):
            return re.sub(r"\b"+re.escape(old)+r"\b",new,text)
        contents=head+"\n\n"+"\n\n".join(rename(body,impl,n) for n,body in group.items())
        path.write_text(contents)
        try:
            obj=compile_c(path,mode,path.with_suffix(".o"),quiet=True)
        except Exception:
            continue
        for key,object_code in address_functions(obj).items():
            if key not in group:
                continue
            binding=bind(object_code,addr,references(region,module))
            if not binding or resolve_at(binding[0],addr)!=wanted:
                continue
            # Emit explicit target-region addresses and verify again after renaming.
            addresses=binding[1]
            aliases={k:f"target_{v:08x}_a{1000+j}" for j,(k,v) in enumerate(sorted(addresses.items()))}
            def replace(m):
                return aliases.get(m[0],m[0])
            text=head+"\n\n"+rename(group[key],impl,stable)+"\n"
            text=re.sub(r"\btarget_[0-9a-f]{8}(?:_a\d+)?(?:_pair)?\b",replace,text)
            path.write_text(text)
            try:
                obj=compile_c(path,mode,path.with_suffix(".o"),quiet=True)
            except Exception:
                continue
            code=address_functions(obj).get(stable)
            if code and resolve_at(code,addr)==wanted:
                (out/name).write_text(text)
                return row+(stable,)


def main():
    p=argparse.ArgumentParser()
    p.add_argument("region",choices=["usa","eur"])
    p.add_argument("--scan",action="store_true")
    p.add_argument("--jobs",type=int,default=3)
    args=p.parse_args()
    region=args.region
    sources=functions()
    work=candidates(region,sources,set())
    print(len(work),"related unmatched functions",sum(row[5] for row,_,_ in work),"candidate bytes",flush=True)
    print([(r[1],r[3],r[5]) for r,_,_ in work[:12]],flush=True)
    if args.scan:
        return
    out=ROOT/"src/families"/region
    workdir=ROOT/"build/families"/region
    for folder in (out,workdir):
        folder.mkdir(exist_ok=True,parents=True)
    manifest=ROOT/"data/matches"/f"families_{region}_matches.tsv"
    rows=[]
    if manifest.is_file():
        with manifest.open() as f:
            rows=[tuple(r[k] for k in COLUMNS) for r in csv.DictReader(f,delimiter="\t")]
    def save():
        others=set()
        for p in (ROOT / "data/matches").glob("*_matches.tsv"):
            if p!=manifest:
                with p.open() as f:
                    others.update((r["region"],r["module"],int(r["address"],16)) for r in csv.DictReader(f,delimiter="\t"))
        unique=[r for r in rows if (r[0],r[1],int(r[3],16)) not in others]
        tmp=manifest.with_suffix(".tmp")
        with tmp.open("w",newline="") as f:
            w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerows(sorted(unique))
        tmp.replace(manifest)
        return len(unique),sum(int(r[5]) for r in unique)
    with ThreadPoolExecutor(args.jobs) as pool:
        for i,res in enumerate(pool.map(lambda t:recover(t,sources,workdir,out),work),1):
            if res:
                rows.append(res)
            if i%25==0 or i==len(work):
                print(i,"/",len(work),"credited functions and bytes",save(),flush=True)

if __name__=="__main__":
    main()
