"""Restore missing C call arguments from moves into ARM argument registers."""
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


def call_variants(head,body,wanted,addr):
    dis=Cs(CS_ARCH_ARM,CS_MODE_ARM)
    params=re.findall(r"\b(?:arg\d+(?:_\d+)?|a\d+)\b",body[:body.index("{")])
    saved={};current={};calls=defaultdict(list);first=True
    for i in range(0,len(wanted),4):
        ins=next(dis.disasm(wanted[i:i+4],addr+i),None)
        if not ins:continue
        op=ins.mnemonic;args=ins.op_str.split(", ");dst=args[0]
        if op in ("bl","blx"):
            if dst.startswith("#"):calls[int(dst[1:],0)].append(current.copy())
            current={};first=False;continue
        if op.startswith(("b","pop")):current={};continue
        if op.startswith(("str","cmp","tst","teq","push")):continue
        value=None
        if op in ("mov","mvn") and len(args)==2:
            src=args[1]
            if src.startswith("#"):
                num=int(src[1:],0);value=str(~num if op=="mvn" else num)
            elif op=="mov":
                if first and src in ("r0","r1","r2","r3") and int(src[1])<len(params):
                    value=params[int(src[1])]
                else:value=current.get(src) or saved.get(src)
        if op in ("add","sub") and len(args)==3 and args[2].startswith("#"):
            base=current.get(args[1]) or saved.get(args[1])
            if base:value=f"((u8 *)({base}) "+("+" if op=="add" else "-")+" "+args[2][1:]+")"
        if op=="ldr":
            word=int.from_bytes(wanted[i:i+4],"little")
            if (word&0x0f7f0000)==0x051f0000:
                pos=i+8+(word&4095)*(1 if word&0x800000 else -1)
                if 0<=pos<=len(wanted)-4:
                    lit=int.from_bytes(wanted[pos:pos+4],"little")
                    value=f"&target_{lit:08x}" if 0x01ff0000<=lit<0x02400000 else hex(lit)
            else:
                mem=re.fullmatch(r"r[0-3], \[(\w+)(?:, #(-?0x[0-9a-f]+|-?\d+))?\]",ins.op_str)
                if mem:
                    base=current.get(mem[1]) or saved.get(mem[1])
                    if base:value=f"M2C_FIELD({base}, void **, {mem[2] or '0'})"
        if dst not in ("r0","r1","r2","r3"):
            if first and value in params:saved[dst]=value
            elif dst in saved:saved.pop(dst)
        if value:current[dst]=value
        else:current.pop(dst,None)
    for m in CALL.finditer(body):
        args,end=call_args(body,m.end());args=[x for x in args if x];n=len(args)
        if n>=4:continue
        for regs in calls[int(m[2],16)]:
            extra=[]
            for index in range(n,4):
                if "r"+str(index) not in regs:break
                extra.append(regs["r"+str(index)])
                newargs=args+extra
                code=body[:m.start()]+m[1]+"("+", ".join(newargs)+")"+body[end:]
                hdr=head
                for sym in re.findall(r"&((?:target_)[a-f0-9]{8})"," ".join(extra)):
                    if sym not in hdr:hdr+="\nextern unsigned char "+sym+"[];\n"
                proto=r"(?m)(^.*?\b"+re.escape(m[1])+r"\()([^;{}\n]*)(\);)"
                def extend(match):
                    params=match[2].strip()
                    types=["void *" if ("*" in x or x.startswith("&")) else "int" for x in extra]
                    return match[1]+", ".join(([params] if params not in ("","void") else [])+types)+match[3]
                yield re.sub(proto,extend,hdr),code
                yield re.sub(proto,lambda z:z[1]+z[3],hdr),code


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
    ident=f"{part.name}_{addr:08x}_{region}_register_args";opts=recipe(objfile.stem)
    temp=ROOT/"build/register-call-args"/region/str(threading.get_ident());temp.mkdir(parents=True,exist_ok=True)
    path=temp/f"mw_calls_{opts}trial_arm.c"
    variants=defaultdict(list)
    for h,b in set(call_variants(head,body,wanted,addr)):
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
    output=ROOT/"src/register_call_args"/region;output.mkdir(parents=True,exist_ok=True)
    manifest=ROOT/"data/matches"/f"register_call_args_{region}_matches.tsv";matched=0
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
