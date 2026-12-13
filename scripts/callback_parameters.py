"""Infer member-pointer parameter slots from callers that pass CodeWarrior's null constant."""
import argparse
import csv
import re
import zlib
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor

from cpp_types import cpp_types
from m2c_listings import FUNCTION
from m2c_matches import COLUMNS, emit, prepare
from modules import ROOT, modules
from null_callbacks import OWNER, publish, split_args, work
from register_objects import infer, TARGET
from runtime_calls import HELPERS
from sdk_matches import other_claims
from word_objects import call_args, location

def analyze(region,parts):
    null=f"&target_{HELPERS['__ptmf_null'][region=='eur']:08x}"
    common={a:('main',a) for k in ('main','itcm','dtcm') for _,_,_,a in parts[k].symbols}
    addresses={m:common|{a:(m,a) for _,_,_,a in p.symbols} for m,p in parts.items()}
    confirmed=set()
    asm={}
    for path in sorted((ROOT/"build/m2c-stackargs"/region).glob("*.s")):
        mod=path.stem.split("-")[0]
        for f in FUNCTION.finditer(path.read_text()):
            asm[mod,f[1]]=f[0]
            if null[8:] not in f[0]:continue
            for a,sites in infer(f[0]).items():
                for site in sites:
                    for slot,w in site:
                        if w.count==2 and w.start.base==null and w.start.offset==0:
                            confirmed.add((addresses[mod].get(a,(mod,a)),slot))
    bymod={mod:{(a,i) for a,k in addrs.items() for k2,i in confirmed if k==k2} for mod,addrs in addresses.items()}
    return null,bymod,asm

def forms(body,decls,groups,confirmed,null):
    calls=defaultdict(list)
    for m in TARGET.finditer(body):calls[int(m[2],16)&~1].append(m)
    protos={}
    for d in decls:
        m=re.fullmatch(r"(?:extern )?(.+?)\b(target_[a-f0-9]{8}(?:_a\d+)?)\((.*)\);",d)
        if m:protos[m[2]]=(m[1].strip(),split_args(m[3]) if m[3] and m[3]!="void" else [])
    for open_signature in (False,True):
        edits=[];newdecls=set()
        for a,matches in calls.items():
            sites=groups.get(a,())
            if len(sites)!=len(matches):continue
            for m,site in zip(matches,sites):
                cb=[(idx,w) for idx,w in site if w.count==2 and (a,idx) in confirmed]
                if not cb:continue
                args,end=call_args(body,m.end())
                if not args:continue
                args=list(args)
                ret,types=protos.get(m[1],("s32",[]))
                types=types[:] if len(types)==len(args) and not open_signature else []
                changed=False
                for idx,w in reversed(cb):
                    if idx>=len(args):continue
                    root=w.start
                    if root.base==null and root.offset==0:
                        expr="static_cast<Callback>(0)"
                    elif re.fullmatch(r"&target_[a-f0-9]{8}",root.base):
                        if not any(root.base[1:] in d for d in decls):
                            newdecls.add('extern "C" unsigned char '+root.base[1:]+'[];')
                        expr=f"M2C_FIELD({root.base}, const Callback *, {root.offset:#x})"
                    else:
                        spot=location(args[idx])
                        if not spot or spot[0]=="stack":continue
                        expr=f"M2C_FIELD({spot[0]}, const Callback *, {spot[1]:#x})"
                    count=min(2,len(args)-idx)
                    args[idx:idx+count]=[expr]
                    if types:types[idx:idx+count]=["Callback"]
                    changed=True
                if not changed:continue
                sig=", ".join(types) if types else "..."
                alias=f"target_{a:08x}_a{zlib.crc32((ret+sig).encode())}"
                newdecls.add(f'extern "C" {ret} {alias}({sig});')
                edits.append((m.start(),end,alias+"("+", ".join(args)+")"))
        if edits:
            updated=body;limit=len(body)
            for start,end,text in sorted(edits,reverse=True):
                if end>limit:continue
                updated=updated[:start]+text+updated[end:];limit=start
            yield updated,newdecls

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument("region",choices=("usa","eur"));ap.add_argument("--jobs",type=int,default=4)
    args=ap.parse_args();reg=args.region
    parts={m.name:m for m in modules(reg)};known=other_claims("")
    null,confirmed,asm=analyze(reg,parts)
    modes={a:mode for k in ("main","itcm","dtcm") for _,mode,_,a in parts[k].symbols}
    tasks=defaultdict(list);seen=defaultdict(set);traces={}
    for style in ("m2c-stackargs","m2c-callsite","m2c","m2c-records","m2c-verified"):
        for path in sorted((ROOT/"build"/style/reg).glob("*.c")):
            mod=path.stem.partition("-")[0]
            if mod not in parts or not confirmed[mod]:continue
            addr_strings={f"{a:08x}" for a,_ in confirmed[mod]}
            text=path.read_text(errors="replace")
            if not any(a in text for a in addr_strings):continue
            headers,items=prepare(path,parts[mod],modes,known,reg)
            for _,(row,body,ds,wanted) in items.items():
                _,mod,sym,at,mode,n,old=row
                if not any(a in body for a in addr_strings):continue
                key=mod,sym
                if key not in traces:traces[key]=infer(asm.get(key,""))
                ident=f"{mod}_{int(at,16):08x}_{reg}_callback_parameter"
                finalrow=(*row[:-1],ident)
                for b,extra in forms(body,ds,traces[key],confirmed[mod],null):
                    decls={('extern "C" '+d.removeprefix("extern ")).replace("();","(...);") for d in ds}|extra
                    newbody='extern "C" '+b.replace(old+"(",ident+"(",1)
                    source=cpp_types(emit([*headers,OWNER],{ident:(finalrow,newbody,decls,wanted)})[0])
                    if source in seen[key]:continue
                    seen[key].add(source)
                    tasks[key].append((finalrow,source,wanted))
    print(len(tasks),"functions with typed member-pointer arguments,",sum(map(len,tasks.values())),"source forms",flush=True)
    mf=ROOT/"data/matches"/f"native_callback_parameters_{reg}_matches.tsv"
    rows=list(csv.reader(mf.open(),delimiter="\t"))[1:] if mf.is_file() else []
    tmp=ROOT/"build/callback-parameters"/reg;dest=ROOT/"src/null_callbacks"/reg
    for d in (tmp,dest):d.mkdir(parents=True,exist_ok=True)
    with ThreadPoolExecutor(args.jobs) as pool:
        for i,r in enumerate(pool.map(work,[(v,dest,tmp) for v in tasks.values()]),1):
            publish(r,dest,mf,rows)
            if i%50==0 or r or i==len(tasks):
                print(i,"/",len(tasks),len(rows),"exact",sum(int(r[5]) for r in rows),"bytes",flush=True)
if __name__=="__main__":main()
