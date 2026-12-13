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


def first_calls(insns,i,dst):
    pending=[i+1];seen=set();out=set()
    while pending and len(seen)<48:
        n=pending.pop()
        if n in seen or n not in insns:continue
        seen.add(n);ins=insns[n];op=ins.mnemonic
        if op in ("bl","blx"):
            if ins.op_str.startswith("#"):out.add(int(ins.op_str[1:],0))
            continue
        if op=="bx" or op.startswith("pop") and "pc" in ins.op_str:continue
        if BRANCH.fullmatch(op) and ins.op_str.startswith("#"):
            target=int(ins.op_str[1:],0);delta=(target-ins.address)//4
            if abs(delta)<64:pending.append(n+delta)
            if op=="b":continue
        if not op.startswith(("cmp","cmn","tst","teq","str","b")) and ins.op_str.partition(",")[0]==dst:continue
        pending.append(n+1)
    return out


def groups_for(code,wanted,addr,body):
    original=list(arm_tokens(wanted,addr));compiled=list(arm_tokens(code,addr))
    dis=Cs(CS_ARCH_ARM,CS_MODE_ARM)
    table={i:ins for i in range(len(wanted)//4) if (ins:=next(dis.disasm(wanted[4*i:4*i+4],addr+4*i),None))}
    signature=body[:body.index("{")]
    params=re.findall(r"\b(?:arg\d+(?:_\d+)?|a\d+)\b",signature)
    regs={}
    for i in range(min(24,len(wanted)//4)):
        if i not in table:continue
        ins=table[i]
        if ins.mnemonic in ("bl","blx"):break
        if ins.mnemonic=="mov":
            m=re.fullmatch(r"(r[4-9]|sb|sl|fp), r([0-3])",ins.op_str)
            if m and int(m[2])<len(params):regs[REGISTER.get(m[1],m[1])]=params[int(m[2])]
    calls=defaultdict(list)
    for m in CALL.finditer(body):
        args,end=call_args(body,m.end())
        if end<=m.end():continue
        args=[a for a in args if a]
        calls[int(m[2],16)].append((m[1],m.start(),end,args))
    families=[]
    for op,a,b,c,d in SequenceMatcher(None,compiled,original,autojunk=False).get_opcodes():
        if op=="equal":continue
        for i in range(c,d):
            ins=table.get(i)
            if not ins:continue
            operands=ins.op_str.split(", ")
            dest=operands[0]
            if dest not in ("r0","r1","r2","r3"):continue
            narg=int(dest[1:])
            options=[]
            if ins.mnemonic=="ldr" and "[pc" in ins.op_str:
                word=int.from_bytes(wanted[4*i:4*i+4],"little")
                off=4*i+8+(word&4095)*(1 if word&0x800000 else -1)
                if not 0<=off<=len(wanted)-4:continue
                literal=int.from_bytes(wanted[off:off+4],"little")
                if 0x01ff0000<=literal<0x02400000:
                    options.append(f"&target_{literal:08x}")
                else:options.append(hex(literal)+"U")
            elif ins.mnemonic=="mvn" and len(operands)==2 and operands[1].startswith("#"):
                options.append(str(~int(operands[1][1:],0)))
            elif ins.mnemonic in ("mov","add","sub") and len(operands)>=2:
                src=REGISTER.get(operands[1],operands[1])
                if src.startswith("#"):options.append(src[1:])
                else:
                    if src in regs:options.append(regs[src])
                    options.extend(re.findall(r"\b(?:var_|temp_)"+src+r"(?:_\d+)?\b",body))
                    options.extend(params)
                if ins.mnemonic!="mov":
                    if len(operands)!=3 or not operands[2].startswith("#"):continue
                    sign="+" if ins.mnemonic=="add" else "-"
                    options=[f"((unsigned char *){v} {sign} {operands[2][1:]})" for v in options]
            options=list(dict.fromkeys(options))[:6]
            sites=[]
            for target in first_calls(table,i,dest):
                sites.extend(s for s in calls[target] if len(s[3])==narg)
            if sites and options:
                families.append((sites,options))
    return families


def rewrites(families,body,head):
    recipes=[]
    for sites,opts in families:
        choices=[]
        for expression in opts:
            subsets=[sites]
            if len(sites)>1:subsets.extend([s] for s in sites)
            for subset in subsets:
                choices.append([(s,expression) for s in subset])
        recipes.append(choices)
    # Source state is shared across conditional branches. Try fixing both
    # destinations of a saved receiver before spending trials on alternatives.
    combos=[]
    if len(recipes)>1:
        combos.extend(itertools.islice(itertools.product(*(g[:6] for g in recipes[:4])),120))
    combos.extend((edit,) for options in recipes for edit in options)
    seen=set()
    for pieces in combos:
        records={}
        for piece in pieces:
            for site,value in piece:
                if site[1] in records and records[site[1]][1]!=value:break
                records[site[1]]=site,value
        if not records:continue
        changed=body
        names={}
        for start,(site,value) in sorted(records.items(),reverse=True):
            name,_,end,args=site
            changed=changed[:start]+name+"("+", ".join([*args,value])+")"+changed[end:]
            names[name]=value
        for fallback in (False,True):
            hdr=head
            for literal in set(re.findall(r"&((?:target_)[a-f0-9]{8})",changed)):
                if literal not in hdr:
                    hdr+="\nextern unsigned char "+literal+"[];\n"
            for name,value in names.items():
                pattern=r"(?m)(^.*?\b"+re.escape(name)+r"\()([^;{}\n]*)(\);)"
                def expand(m):
                    old=m[2].strip()
                    if fallback:return m[1]+m[3]
                    typ="void *" if re.search(r"\*\s*"+re.escape(value)+r"\b",body[:body.index("{")]) else "int"
                    return m[1]+(old+", " if old not in ("","void") else "")+typ+m[3]
                hdr=re.sub(pattern,expand,hdr)
            tup=hdr,changed
            if tup not in seen:seen.add(tup);yield tup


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
    groups=groups_for(raw,wanted,addr,body)
    if not groups:return
    ident=f"{part.name}_{addr:08x}_{region}_call_args";opts=recipe(objfile.stem)
    temp=ROOT/"build/restored-args"/region/str(threading.get_ident());temp.mkdir(parents=True,exist_ok=True)
    path=temp/f"mw_calls_{opts}trial_arm.c"
    variants=defaultdict(list)
    for h,b in rewrites(groups,body,head):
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
    output=ROOT/"src/restored_args"/region;output.mkdir(parents=True,exist_ok=True)
    manifest=ROOT/"data/matches"/f"restored_args_{region}_matches.tsv";matched=0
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
