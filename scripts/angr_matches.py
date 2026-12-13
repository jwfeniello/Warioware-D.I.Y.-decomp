"""Recompile angr's inferred C structures and functions with the game's ARM compiler."""
import argparse
import csv
import json
import re
from concurrent.futures import ThreadPoolExecutor
from m2c_matches import COLUMNS,compile_subset,emit
from m2c_sweep import EXTRA
from modules import ROOT,modules
from refine_matches import reloc_distance
from sdk_matches import other_claims
from verify import resolve_at

FUNC=re.compile(r"\b(?:func_(?:ov\d+_)?|sub_)([0-9a-fA-F]{7,8})\b")
DATA=re.compile(r"\bg_([0-9a-fA-F]{6,8})\b")
STANDARD=["typedef unsigned char uint8_t; typedef signed char int8_t;",
          "typedef unsigned short uint16_t; typedef signed short int16_t;",
          "typedef unsigned int uint32_t; typedef int int32_t;",
          "typedef unsigned long long uint64_t; typedef long long int64_t;",
          "typedef _Bool bool;","#define false 0","#define true 1"]

def normalize(raw,ident,symbol,functions,protos,typed):
    raw=re.sub(r"//[^\n]*","",raw)
    main=re.search(r"(?m)^(?!extern\b)([A-Za-z_][\w \t*]+?)\b"+re.escape(symbol)+r"\s*\(",raw)
    if not main:return
    header=raw[:main.start()];body=raw[main.start():].strip().replace(symbol+"(",ident+"(",1)
    if "__asm" in body or "Unsupported" in body:return
    decls=set()
    for m in list(FUNC.finditer(body)):
        a=int(m[1],16)&~1
        if a not in functions:return
        n=f"target_{(a|int(functions[a]=='thumb')):08x}"
        proto=protos.get(a)
        if typed and proto and re.fullmatch(r"[\w *]+\([^()]*\);",proto):
            d=FUNC.sub(n,proto)
            decls.add("extern "+d)
        else:decls.add(f"extern int {n}();")
    def func(match):
        a=int(match[1],16)&~1
        return f"target_{(a|int(functions[a]=='thumb')):08x}" if a in functions else match[0]
    header=re.sub(r"(?m)^extern[^\n]*\b(?:func_(?:ov\d+_)?|sub_)[0-9a-fA-F]{7,8}\b[^\n]*\n?","",header)
    header=FUNC.sub(func,header);body=FUNC.sub(func,body)
    def data(m):return f"target_{int(m[1],16):08x}"
    for line in header.splitlines():
        if line.startswith("extern ") and DATA.search(line):
            decl=DATA.sub(data,line).replace("extern void target_","extern u8 target_")
            decls.add(decl)
    header=re.sub(r"(?m)^extern[^\n]*\bg_[0-9a-fA-F]{6,8}\b[^\n]*\n?","",header)
    for m in DATA.finditer(body):
        n=data(m)
        if not any(re.search(r"\b"+n+r"\b",d) for d in decls):decls.add("extern u8 "+n+";")
    body=DATA.sub(data,body);header=DATA.sub(data,header)
    # angr can split nested members into independent structs and represent
    # the first byte of a subobject as a char. Retain its inferred pointer type.
    locals_=dict((m[2],m[1]) for m in re.finditer(r"(?m)^\s*((?:struct\s+)?st_[a-zA-Z0-9_]+\s*\*+)\s*(v\d+)\s*;",body))
    for name,typ in locals_.items():
        pat=r"(?m)^(\s*"+name+r"\s*=\s*)(&[^;\n]+)(;)"
        body=re.sub(pat,lambda m:m[1]+"("+typ+")("+m[2]+")"+m[3],body)
    fields={}
    for m in re.finditer(r"(?m)^\s*((?:unsigned |signed )?(?:char|short|int|long)|u(?:8|16|32)|s(?:8|16|32))\s+(field_\w+)\s*;",header):
        fields.setdefault(m[2],set()).add(m[1])
    for m in reversed(list(re.finditer(r"\b(\w+)->(field_\w+)\s*=\s*\*(?=target_[0-9a-f]{8}(?:_a\d+)?\()",body))):
        types=fields.get(m[2],set())
        if len(types)==1:body=body[:m.end()]+"("+next(iter(types))+" *)"+body[m.end():]
    return body,decls,[*STANDARD,header]

def recover(task):
    region,p,base,raw,funcs,protos,spec=task
    sym,mode,n,a=spec;addr=int(p.stem,16);mod=p.parent.name
    ident=f"{mod}_{addr:08x}_{region}_angr";row=(region,mod,sym,hex(addr),mode,n,ident)
    original=raw[a-base:a-base+n]
    text=p.read_text(encoding="utf8")
    already=set()
    for typed in (True,False):
        v=normalize(text,ident,sym,funcs,protos,typed)
        if not v:continue
        body,decls,headers=v;key=tuple(sorted(decls)),body
        if key in already:continue
        already.add(key)
        for compact in (False,True):
            out="mw_calls_typed_"+("size_" if compact else "")+ident+"_"+mode+".c"
            path=ROOT/"build/angr-compiled"/region/out;items={ident:(row,body,decls,original)}
            objs=compile_subset(path,headers,items,mode,["-O4,s" if compact else "-O4,p",*EXTRA])
            if ident not in objs:
                from cpp_types import compile_cpp
                full,starts=emit(headers,items)
                built=compile_cpp(path,full,mode)
                if not built or built[1]==full:continue
                fixed="\n".join(built[1].splitlines()[starts[0][0]-1:]).strip()
                items={ident:(row,fixed,decls,original)}
                objs=compile_subset(path,headers,items,mode,["-O4,s" if compact else "-O4,p",*EXTRA])
                if ident not in objs:continue
            candidate=items[ident][1]
            code=resolve_at(objs[ident],addr)
            if code==original:
                (ROOT/"src/angr"/region/out).write_text(emit(headers,items)[0]);return row
            if not code:continue
            score=reloc_distance(code,original,mode,addr)
            if score<=.42:
                folder=ROOT/"build/refine"/region/("m2c-angr-"+("typed" if typed else "plain")+("-size" if compact else ""))
                folder.mkdir(exist_ok=True,parents=True)
                seed=dict(row=row,body=candidate,decls=sorted(decls),score=score,compact=compact)
                (folder/f"{mod}-{addr:08x}.json").write_text(json.dumps({"structs":headers,"candidates":[seed]}))
    return None

def main():
    ap=argparse.ArgumentParser();ap.add_argument("region");ap.add_argument("--jobs",type=int,default=3)
    ap.add_argument("--only",nargs="+",help="compile listings for the selected modules")
    args=ap.parse_args();reg=args.region;claimed=other_claims("")
    mf=ROOT/"data/matches"/f"angr_{reg}_matches.tsv"
    rows=list(csv.reader(mf.open(),delimiter="\t"))[1:] if mf.is_file() else []
    ms={m.name:m for m in modules(reg)};tasks=[]
    common={a:mode for k in ("main","itcm","dtcm") for _,mode,_,a in ms[k].symbols}
    for mod,part in ms.items():
        if args.only and mod not in args.only:continue
        folder=ROOT/"build/angr"/reg/mod
        if not folder.is_dir():continue
        archive=ROOT/"build/ida-names"/reg/(("main" if mod in ("main","itcm","dtcm") else mod)+".json")
        doc=json.loads(archive.read_text()) if archive.is_file() else {}
        protos={int(k):v for k,v in doc.get("signatures",{}).items()}
        funcs=common|{a:mode for _,mode,_,a in part.symbols};info={r[3]:r for r in part.symbols}
        for p in folder.glob("*.c"):
            a=int(p.stem,16)
            if a in info and (reg,mod,a) not in claimed:tasks.append((reg,p,part.base,part.data,funcs,protos,info[a]))
    for n in ("build/angr-compiled","src/angr"):(ROOT/n/reg).mkdir(parents=True,exist_ok=True)
    print(len(tasks),"available functions",flush=True)
    with ThreadPoolExecutor(args.jobs) as pool:
        for nr in pool.map(recover,tasks):
            if nr and (reg,nr[1],int(nr[3],16)) not in other_claims(mf.name):
                rows.append(nr)
                with mf.with_suffix(".tmp").open("w",newline="") as f:
                    w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerows(rows)
                mf.with_suffix(".tmp").replace(mf);print(nr[1],nr[3],nr[5],flush=True)
if __name__=="__main__":main()

