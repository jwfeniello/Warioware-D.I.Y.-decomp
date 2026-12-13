"""Restore virtual method dispatch in C++ and compare the entire caller."""
import argparse
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import csv
import json
import re
import time
from ghidra_callforms import VTABLE
from m2c_matches import COLUMNS,emit
from modules import ROOT,modules
from sdk_matches import other_claims
from verify import compile_c,address_functions,resolve_at
from compiler_feedback import opt_tag
from runtime_calls import bind_runtime
from word_objects import call_args

def canonical(expr):
    return re.sub(r"[\s()]","",re.sub(r"\((?:int|uint|(?:void|u8|s8|char|unsigned char|signed char)\s*\*)\)","",expr))

def calls(body,mode):
    interfaces={}
    for m in reversed(list(VTABLE.finditer(body))):
        operands,end=call_args(body,m.end())
        call=re.match(r"\s*\)\s*\(",body[end:])
        if not call or len(operands)!=1:continue
        slot=re.search(r"\s+\+\s+(0x[0-9a-f]+|\d+)\s*$",operands[0])
        off=int(slot[1],0) if slot else 0
        base=operands[0][:slot.start()] if slot else operands[0]
        if off%4 or off>0x200:continue
        load=re.fullmatch(r"\*\((?:int|uint|undefined4|s32|u32)\s*\*\)\s*(.+)",base,re.S)
        if load:receiver=load[1]
        elif base.startswith("**(") or re.fullmatch(r"\*\w+",base):receiver=base[1:]
        else:continue
        if re.search(r"\+\+|--|\b(?:func_|target_)\w+\(",receiver):continue
        args,last=call_args(body,end+call.end())
        if not args:continue
        if args==[""]:args=[]
        elif canonical(args[0])==canonical(receiver):args=args[1:]
        elif mode=="explicit":continue
        idx=off//4
        cls=f"DispatchSlot{idx}"
        interfaces[idx]=cls
        body=body[:m.start()]+f"(({cls} *)({receiver}))->method_{idx}("+", ".join(args)+")"+body[last:]
    if not interfaces:return
    decl=[]
    for idx,cls in sorted(interfaces.items()):
        entries=[f"virtual void method_{n}();" for n in range(idx)]
        entries.append(f"virtual int method_{idx}(...);")
        decl.append("struct "+cls+" {\n    "+"\n    ".join(entries)+"\n};")
    return body,decl

IDA_VCALL=re.compile(r"\(\*\(([\w *]+?)\s*\(\s*(?:__fastcall\s*)?\*\*\)\s*\(([^()]*)\)\s*\)\s*\(")
def ida_calls(body):
    types={}
    for m in reversed(list(IDA_VCALL.finditer(body))):
        terms,end=call_args(body,m.end())
        call=re.match(r"\s*\)\s*\(",body[end:])
        if not call or len(terms)!=1:continue
        off=re.search(r"\s+\+\s+(0x[0-9a-f]+|\d+)$",terms[0],re.I)
        if not off:continue
        n=int(off[1],0)
        if n%4 or n>0x200:continue
        args,last=call_args(body,end+call.end())
        if not args or not args[0] or "++" in args[0] or "--" in args[0]:continue
        base=terms[0][:off.start()];receiver=args[0];given=canonical(receiver)
        direct=re.fullmatch(r"\*\((?:u32|s32|int|unsigned int)\s*\*\)\s*(.*)",base)
        scaled=re.fullmatch(r"\*\(\((?:u32|s32|int|unsigned int)\s*\*\)(\w+) \+ (0x[0-9a-f]+|\d+)\)",base,re.I)
        same=direct and canonical(direct[1])==given
        if scaled:
            disp=int(scaled[2],0)*4
            check=re.sub(r"\((?:char|u8|s8|void)\s*\*\)\s*","",receiver)
            check=re.fullmatch(r"(\w+)\s*\+\s*(0x[0-9a-f]+|\d+)",check.strip(),re.I)
            same=check and check[1]==scaled[1] and int(check[2],0)==disp
        if not same:continue
        ret=m[1].strip()
        params=[v.strip() for v in m[2].split(",")][1:]
        signature=ret,tuple(params),n//4
        cls=types.setdefault(signature,"VirtualInterface"+str(len(types)))
        body=body[:m.start()]+f"(({cls} *)({receiver}))->invoke("+", ".join(args[1:])+")"+body[last:]
    if not types:return
    decl=[]
    for (ret,params,idx),cls in types.items():
        methods=[f"virtual void method_{i}();" for i in range(idx)]+[f"virtual {ret} invoke("+", ".join(params)+");"]
        decl.append("struct "+cls+" {\n    "+"\n    ".join(methods)+"\n};")
    return body,decl

def ida_groups(reg,mods,known,groups):
    from typed_matches import translate,DEFS
    from sdk_matches import references
    common={addr:mode for k in ("main","itcm","dtcm") for _,mode,_,addr in mods[k].symbols}
    for listing in ("ida-names","ida-dwarf","ida-bounded","ida-combined"):
        for mod,part in mods.items():
            file=ROOT/"build"/listing/reg/(("main" if mod in ("main","itcm","dtcm") else mod)+".c")
            if not file.is_file():continue
            info=json.loads(file.with_suffix(".json").read_text())
            names_file=file.with_suffix(".names.json")
            names=json.loads(names_file.read_text()) if listing=="ida-names" and names_file.is_file() else None
            returns={}
            for a,sig in info["signatures"].items():
                m=re.match(r"([\w *]+?)\b\w+\(",sig)
                if m:returns[int(a)]=m[1].strip()
            blocks={int(a,16):b for a,b in re.findall(r"^// ([0-9a-f]{8})\n(.*?)(?=^// [0-9a-f]{8}\n|\Z)",file.read_text(encoding="utf8"),re.M|re.S) if IDA_VCALL.search(b)}
            refs=references(reg,mod);modes=common|{addr:mode for _,mode,_,addr in part.symbols}
            for sym,mode,size,addr in part.symbols:
                if addr not in blocks or (reg,mod,addr) in known:continue
                bases=sorted({refs[x][1] for x in range(addr,addr+size,2) if x in refs and refs[x][0]=="load" and refs[x][1] not in modes})
                ident=f"{mod}_{addr:08x}_{reg}_idabase"
                for style in (2,3,0,1):
                    normalized=translate(blocks[addr],addr,size,part,modes,returns,style,bases if style>=2 else (),names,reg)
                    if not normalized:continue
                    body,decls=normalized
                    body=body.replace("NAME(",ident+"(")
                    for compact in (False,True):
                        groups[mod,addr].setdefault((body,compact),(dict(row=[reg,mod,sym,hex(addr),mode,size,ident],score=1,body=body,decls=decls,compact=compact,ida=True),DEFS))

def m2c_calls(body,how):
    interfaces={}
    for m in reversed(list(re.finditer(r"\bM2C_FIELD\(",body))):
        fields,end=call_args(body,m.end())
        if len(fields)!=3 or "(**)" not in fields[1]:continue
        args_start=re.match(r"\s*\(",body[end:])
        if not args_start:continue
        args,last=call_args(body,end+args_start.end())
        if not re.fullmatch(r"(?:0x[0-9a-fA-F]+|\d+)",fields[2]):continue
        slot=int(fields[2],0)
        if slot%4 or slot>0x200:continue
        base=fields[0]
        if base.startswith("*"):receiver=base[1:]
        elif base.startswith("M2C_FIELD("):
            inner,_=call_args(base,len("M2C_FIELD("))
            if len(inner)!=3 or not (inner[1].endswith("**") or inner[1] in ("u32 *","s32 *","M2C_UNK *")) or not re.fullmatch(r"(?:0x[0-9a-fA-F]+|\d+)",inner[2]):continue
            receiver=inner[0] if int(inner[2],0)==0 else f"((u8 *)({inner[0]}) + {inner[2]})"
        elif re.fullmatch(r"\w+(?:->field_[a-f0-9]+)+",base):receiver=f"&({base})"
        else:continue
        if re.search(r"\+\+|--|\b(?:func_|target_)\w+\(",receiver):continue
        if not args or args==[""]:args=[]
        elif canonical(args[0])==canonical(receiver):args=args[1:]
        elif how=="explicit":continue
        idx=slot//4
        cls=interfaces.setdefault(idx,f"MethodTable{idx}")
        body=body[:m.start()]+f"(({cls} *)({receiver}))->invoke("+", ".join(args)+")"+body[last:]
    if not interfaces:return
    types=[]
    for idx,cls in interfaces.items():
        fields=[f"virtual void reserved_{n}();" for n in range(idx)]+["virtual M2C_UNK invoke(...);"]
        types.append("struct "+cls+" {\n    "+"\n    ".join(fields)+"\n};")
    return body,types

def recover(task):
    from cpp_types import cpp_types,compile_cpp
    from refine_matches import distance
    group,wanted,region=task
    best=None
    for seed,types in group:
        orig=seed["row"];addr=int(orig[3],16);mode=orig[4]
        ident=f"{orig[1]}_{addr:08x}_{region}_"+("m2cvirtual" if seed.get("m2c") else "idavirtual" if seed.get("ida") else "cppvirtual");row=tuple(orig[:-1])+(ident,)
        work=ROOT/"build/virtual-cpp"/region;dest=ROOT/"src/virtual_cpp"/region
        work.mkdir(parents=True,exist_ok=True);dest.mkdir(parents=True,exist_ok=True)
        name="mw_calls_typed_"+opt_tag(seed)+ident+"_"+mode+".cpp"
        path=work/name
        types=[d for d in types if d.strip() not in ("typedef int bool;","#define true 1","#define false 0")]
        decls={'extern "C" '+d[7:].replace("();","(...);") if d.startswith("extern ") else d for d in seed["decls"]}
        seen=set()
        for how in ("explicit","implicit"):
            converted=m2c_calls(seed["body"],how) if seed.get("m2c") else ida_calls(seed["body"]) if seed.get("ida") else calls(seed["body"],how)
            if not converted:continue
            body,defs=converted
            if body in seen:continue
            seen.add(body)
            body='extern "C" '+body.replace(orig[-1]+"(",ident+"(",1)
            items={ident:(row,body,decls,wanted)};source=emit([*types,*defs],items)[0]
            built=compile_cpp(path,cpp_types(source),mode)
            if not built:continue
            obj,source=built
            fn=address_functions(obj).get(ident)
            result=resolve_at(bind_runtime(ident,fn),addr) if fn else None
            if result==wanted:
                (dest/name).write_text(source);return row
            if result and len(result)<=len(wanted)*1.4:
                score=distance(result,wanted,mode)
                if score<=.35 and (best is None or score<best[0]):
                    best=(score,name,source,row)
    if best:
        score,name,source,row=best
        archive=ROOT/"build/virtual-near"/region;archive.mkdir(parents=True,exist_ok=True)
        (archive/(name+".json")).write_text(json.dumps(dict(score=score,source=source,row=row)))


def main():
    p=argparse.ArgumentParser();p.add_argument("region");p.add_argument("--jobs",type=int,default=4);p.add_argument("--all",action="store_true");p.add_argument("--ida",action="store_true");p.add_argument("--m2c",action="store_true");a=p.parse_args()
    reg=a.region;man=ROOT/"data/matches"/(("m2cvirtual_" if a.m2c else "idavirtual_" if a.ida else "cppvirtual_")+reg+"_matches.tsv");known=other_claims("")
    mods={m.name:m for m in modules(reg)};groups=defaultdict(dict)
    if a.ida:ida_groups(reg,mods,known,groups)
    listing="m2c*/*.json" if a.m2c else "m2c-ghidra*/*.json"
    for file in ([] if a.ida else (ROOT/"build/refine"/reg).glob(listing)):
        unit=json.loads(file.read_text())
        for s in unit["candidates"]:
            r=s["row"];k=r[1],int(r[3],16);body=s["body"]
            if (reg,*k) in known:continue
            if a.m2c:
                if "(**)" not in body or "M2C_FIELD(" not in body:continue
                s["m2c"]=True
            elif not VTABLE.search(body):continue
            key=body.replace(r[-1]+"(","recovered(",1),opt_tag(s)
            if key not in groups[k]:groups[k][key]=(s,unit["structs"])
    if a.all:
        from bisect import bisect_left
        from ghidra_matches import BLOCK,DEFS,normalize
        from sdk_matches import references
        common={addr:mode for k in ("main","itcm","dtcm") for _,mode,_,addr in mods[k].symbols}
        for listing in ("ghidra-dwarf","ghidra-stack","ghidra","ghidra-infer"):
            for file in (ROOT/"build"/listing/reg).glob("*.c"):
                if file.stem not in mods:continue
                funcs={int(m[1],16):m[2] for m in BLOCK.finditer(file.read_text(encoding="utf8")) if VTABLE.search(m[2])}
                returns={};params={}
                for line in file.with_suffix(".tsv").read_text().splitlines():
                    adr,_,_,_,_,typ,arguments=line.split("\t")
                    if typ:
                        returns[int(adr,16)]=typ
                        params[int(adr,16)]=[x for x in arguments.split(",") if x not in ("","void")]
                for mod in (("main","itcm","dtcm") if file.stem=="main" else (file.stem,)):
                    m=mods[mod];modes=common|{addr:mode for _,mode,_,addr in m.symbols}
                    loads=sorted((addr,v[1]) for addr,v in references(reg,mod).items() if v[0]=="load")
                    for sym,mode,size,addr in m.symbols:
                        if addr not in funcs or (reg,mod,addr) in known:continue
                        regionrefs={v for _,v in loads[bisect_left(loads,(addr,)):bisect_left(loads,(addr+size,))]}
                        ident=f"{mod}_{addr:08x}_{reg}_base"
                        for proto in (params,None):
                            normalized=normalize(funcs[addr],sym,ident,reg,modes,returns,regionrefs,proto)
                            if not normalized:continue
                            body,decls=normalized
                            for compact in (False,True):
                                key=body.replace(ident+"(","recovered(",1),compact
                                groups[mod,addr].setdefault(key,(dict(row=[reg,mod,sym,hex(addr),mode,size,ident],
                                    score=1,body=body,decls=decls,compact=compact),DEFS))
    jobs=[]
    for (mod,addr),options in groups.items():
        group=sorted(options.values(),key=lambda t:t[0]["score"]);off=addr-mods[mod].base
        jobs.append((group,mods[mod].data[off:off+group[0][0]["row"][5]],reg))
    jobs.sort(key=lambda v:v[0][0][0]["score"])
    rows=[]
    if man.is_file():
        with man.open() as f:rows=list(csv.reader(f,delimiter="\t"))[1:]
    print(len(jobs),"virtual call candidates",flush=True)
    with ThreadPoolExecutor(a.jobs) as pool:
        for row in pool.map(recover,jobs):
            if row and (reg,row[1],int(row[3],16)) not in other_claims(man.name):
                rows.append(row)
                with man.with_suffix(".tmp").open("w",newline="") as f:
                    w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerows(rows)
                for attempt in range(30):
                    try:
                        man.with_suffix(".tmp").replace(man)
                        break
                    except PermissionError:
                        if attempt==29:raise
                        time.sleep(.03*(attempt+1))
                print(row[1],row[3],row[5],flush=True)
if __name__=="__main__":main()
