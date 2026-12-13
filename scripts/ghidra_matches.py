"""Compile Ghidra's independent C listings and accept only complete relocated byte matches."""
import argparse
from bisect import bisect_left
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import csv
import json
import re
from m2c_matches import COLUMNS,compile_subset,emit
from m2c_sweep import EXTRA
from modules import ROOT,modules
from runtime_calls import HELPERS
from sdk_matches import other_claims,references
from verify import resolve_at
from word_objects import call_args

DEFS=["typedef unsigned int uint;", "typedef unsigned char byte;", "typedef unsigned char uchar;", "typedef unsigned short ushort;",
      "typedef unsigned long ulong;", "typedef signed char sbyte;", "typedef signed char schar;", "typedef int bool;",
      "typedef unsigned char undefined;", "typedef unsigned char undefined1;", "typedef unsigned short undefined2;",
      "typedef unsigned int undefined4;", "typedef unsigned long long undefined8;", "typedef unsigned long long ulonglong;",
      "typedef long long longlong;", "typedef int code();", "#define true 1", "#define false 0",
      "#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))",
      "#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)",
      "#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)",
      "#define LZCOUNT(x) __clz((u32)(x))", "#define SUB84(a,n) ((u32)((u64)(a)>>(8*(n))))",
      "#define CONCAT31(a,b) (((u32)(a)<<8)|(u8)(b))",
      "#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))",
      "#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))",
      "#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))",
      "#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))",
      "#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))",
      "#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))",
      "#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))"]
BLOCK=re.compile(r"(?ms)^// ([\da-fA-F]{8})\s*\n(.*?)(?=^// [\da-fA-F]{8}\s*\n|\Z)")
SYMBOL=re.compile(r"\b(?:func_(?:ov\d+_|0x)?|FUN_)([\da-fA-F]{8})\b")
GLOBAL=re.compile(r"\b(?:_?DAT_|UNK_)([\da-fA-F]{8})\b")
RAM=re.compile(r"\b([cbsuip]+)Ram([\da-fA-F]{8})\b")
MISSING=re.compile(r"\b(?:unaff_\w+|in_(?:r\d+|stack_\w+|LR|lr|register_\w+)|extraout_\w+|halt_baddata|BADSPACEBASE)\b")

def recover_inputs(body,ident):
    signature=re.search(r"\b"+ident+r"\(([^()]*)\)",body)
    if not signature:return body
    params=signature[1].split(",") if signature[1].strip() not in ("","void") else []
    if any(re.search(r"\b(?:double|longlong|ulonglong|undefined8)\b|\.\.\.",p) for p in params):return body
    decl=re.compile(r"(?m)^[ \t]*([\w ]+?[\s*]+)(in_r[0-3]|in_stack_[0-9a-f]{8}|[bcius]+Stack[0-9a-f]{8});[ \t]*$")
    slots={}
    aliases={}
    for m in decl.finditer(body):
        name=m[2];typ=m[1].strip()
        if name.startswith("in_r"):
            slot=int(name[4:]);byte=0
        else:
            offset=int(name[-8:],16)
            if offset>=80:continue
            slot=4+offset//4;byte=offset%4
        if slot<len(params):continue
        if byte or slot in slots:
            if "*" in typ or typ not in ("byte","char","sbyte","undefined1","short","ushort","undefined2"):continue
            if slot in slots and "*" in slots[slot]:continue
            slots[slot]="u32"
            aliases[name]=f"(({typ})((u32)slot_{slot} >> {byte*8}))"
        else:
            slots[slot]=typ;aliases[name]=f"slot_{slot}"
    if not slots:return body
    expanded=params+[slots.get(i,"u32")+f" slot_{i}" for i in range(len(params),max(slots)+1)]
    body=body[:signature.start(1)]+", ".join(expanded)+body[signature.end(1):]
    body=decl.sub(lambda m:"" if m[2] in aliases else m[0],body)
    return re.sub(r"\b(?:"+"|".join(map(re.escape,aliases))+r")\b",lambda m:aliases[m[0]],body)

def divisions(body,region,return_at):
    for n,helper in (("s32","_s32_div_f"),("u32","_u32_div_f")):
        addr=HELPERS[helper][region=="eur"]
        if return_at.get(addr)=="u64":continue
        name=f"func_{addr:08x}"
        matches=re.compile(r"\b"+name+r"\(")
        for m in reversed(list(matches.finditer(body))):
            args,end=call_args(body,m.end())
            if len(args)!=2:continue
            tail=body[end:]
            expr=lambda op:f"(({n})({args[0]}) {op} ({n})({args[1]}))"
            # A comma expression consumes only r1, the remainder in the target ABI.
            comma=re.match(r",\s*(extraout_r1(?:_\d+)?)\b",tail)
            if comma:
                body=body[:m.start()]+expr("%")+tail[comma.end():]
            elif re.match(r";[ \t]*\n",tail) and re.fullmatch(r"\s*",body[body.rfind("\n",0,m.start())+1:m.start()]):
                # A standalone divmod call produces a named r1 value at this call site.
                first=tail.find("extraout_r1")
                if first<0:continue
                between=tail[:first]
                if re.search(r"\b(?:func_|FUN_)|[{}]|\bgoto\b",between):continue
                match=re.match(r"extraout_r1(?:_\d+)?\b",tail[first:])
                if match:
                    var="modulo"+match[0][len("extraout_r1"):]
                    body=body[:m.start()]+f"{n} {var} = "+expr("%")+re.sub(r"\b"+match[0]+r"\b",var,tail)
            elif not re.search(r"\bextraout_r1",tail.split(";",2)[0]):
                if not re.match(r"\s*;",tail) or body[:m.start()].rstrip().endswith("="):
                    body=body[:m.start()]+expr("/")+tail
    return re.sub(r"(?m)^[ \t]*(?:int|uint|undefined4) extraout_r1(?:_\d+)?;[ \t]*$","",body)

def normalize(source,fn,ident,region,mode_at,return_at,ref_targets,param_at=None,flow=False):
    if re.search(r"WARNING: (?:Bad instruction|Control flow encountered bad|Could not recover jumptable|Treating indirect jump as call)",source):
        return
    body=re.sub(r"/\*.*?\*/","",source,flags=re.S).strip()
    signature=re.search(r"\b"+re.escape(fn)+r"\s*\(",body)
    if not signature:return
    body=body[:signature.start()]+ident+"("+body[signature.end():]
    body=recover_inputs(body,ident)
    body=divisions(body,region,return_at)
    if flow:
        from ghidra_flow import simplify
        fixed=simplify(body)
        if fixed==body:return
        body=fixed
    if MISSING.search(body):return
    def subpiece(m):
        name,offset,width=m.groups()
        return f"(*(u{int(width)*8} *)((u8 *)&{name} + {offset}))"
    body=re.sub(r"\b(\w+)\._(\d+)_([1248])_",subpiece,body)
    decls=set()
    def function(m):
        a=int(m[1],16);name=f"target_{a|(mode_at.get(a)=='thumb'):08x}"
        prototype=""
        if param_at and a in param_at and body[m.end():m.end()+1]=="(":
            args,_=call_args(body,m.end()+1)
            params=param_at[a]
            n=len([x for x in args if x.strip()])
            required=len([p for p in params if p!="..."])
            if n==required or "..." in params and n>=required:
                prototype=", ".join(params) or "void"
                name+=f"_a{n}"
        decls.add(f"extern {return_at.get(a,'s32')} {name}({prototype});")
        return name
    body=SYMBOL.sub(function,body)
    def location(a,typ):
        base=max((b for b in ref_targets if b<=a and a-b<=0x1000),default=a)
        name=f"target_{base:08x}"
        decls.add(f"extern u8 {name}[];")
        ptr=name if a==base else f"({name}+0x{a-base:x})"
        if typ=="callback":
            return f"(*(s32 (**)()){ptr})"
        return f"(*({typ} *){ptr})"
    def data(m):
        return location(int(m[1],16),"u8" if "UNK" in m[0] else "u32")
    def ram(m):
        typ={"i":"s32","c":"s8","s":"s16","b":"u8","u":"u32",
             "pi":"s32 *","pu":"u32 *","pc":"s8 *"}.get(m[1],"u32")
        if m[1].startswith("p") and re.match(r"\s*\)*\s*\(",body[m.end():]):
            typ="callback"
        return location(int(m[2],16),typ)
    body=RAM.sub(ram,body)
    body=GLOBAL.sub(data,body)
    def address(m):
        a=int(m[0],16)
        if a not in ref_targets:return m[0]
        name=f"target_{a:08x}"
        if mode_at.get(a&~1):
            decls.add(f"extern {return_at.get(a&~1,'s32')} {name}();")
            return f"((u32){name})"
        decls.add(f"extern u8 {name}[];")
        return f"((u32){name})"
    body=re.sub(r"\b0x[0-9a-fA-F]{7,8}\b",address,body)
    if chr(34) in body:
        from literal_strings import string_literals
        body=string_literals(body,region,ident.split("_",1)[0],ref_targets,decls)
    return body,decls

def run(task):
    region,part,chunk,mode_at,ret,loads,num,flavor,seeds,params,form,*extra=task
    records=extra[0] if extra else {}
    dest=ROOT/"src"/flavor/region;work=ROOT/"build"/(flavor+"-objects")/region
    dest.mkdir(parents=True,exist_ok=True);work.mkdir(parents=True,exist_ok=True)
    result=[]
    for mode in ("arm","thumb"):
        items={}
        for sym,arch,size,a,code in chunk:
            if arch!=mode:continue
            ident=f"{part.name}_{a:08x}_{region}_{flavor}"
            start=bisect_left(loads,(a,));end=bisect_left(loads,(a+size,))
            addresses={target for _,target in loads[start:end]}
            t=normalize(code,sym,ident,region,mode_at,ret,addresses,params,"_flow" in flavor)
            if t is None:continue
            body,decls=t
            if records:
                from ghidra_records import c_names
                body=c_names(body)
            if form:
                from ghidra_callforms import FORMS
                changed=FORMS[form](body)
                if changed==body:continue
                body=changed
            row=(region,part.name,sym,hex(a),mode,size,ident)
            items[ident]=(row,body,decls,part.data[a-part.base:a-part.base+size])
        for tag,flag in [("","-O4,p"),("size_","-O4,s"),("o2p_","-O2,p")]:
            if not items:break
            path=work/f"mw_calls_typed_ghidra_{tag}{region}_{part.name}_{num}_{mode}.c"
            headers=DEFS
            if records:
                from ghidra_records import selected_defs
                headers=DEFS+selected_defs(records,"\n".join(body+"\n"+"\n".join(ds) for _,body,ds,_ in items.values()))
            objs=compile_subset(path,headers,items,mode,[flag,*EXTRA])
            exact={}
            near=[]
            for n,obj in objs.items():
                row,body,decls,wanted=items[n]
                data=resolve_at(obj,int(row[3],16))
                if data==wanted:
                    exact[n]=items.pop(n);result.append(row)
                elif seeds and data and 24<=len(wanted)<=16384:
                    from refine_matches import distance,reloc_distance
                    score=reloc_distance(data,wanted,mode,int(row[3],16)) if "relocated" in flavor else distance(data,wanted,mode)
                    if score<=.35:
                        near.append(dict(row=row,score=score,body=body,decls=sorted(decls),compact=tag=="size_",optimization=tag))
            if near:
                folder=ROOT/"build/refine"/region/("m2c-"+flavor+("-"+tag.rstrip("_") if tag else ""))
                folder.mkdir(parents=True,exist_ok=True)
                (folder/f"{part.name}-{num:08x}-{mode}.json").write_text(json.dumps({"structs":headers,"candidates":near}))
            for n,item in exact.items():
                filename=f"mw_calls_typed_ghidra_{tag}{n}_{mode}.c"
                (dest/filename).write_text(emit(headers,{n:item})[0])
    return result

def main():
    p=argparse.ArgumentParser();p.add_argument("region",choices=("usa","eur"));p.add_argument("--jobs",type=int,default=4)
    p.add_argument("--stack",action="store_true");p.add_argument("--syntax",action="store_true")
    p.add_argument("--infer",action="store_true")
    p.add_argument("--dwarf",action="store_true")
    p.add_argument("--seeds",action="store_true")
    p.add_argument("--relocated",action="store_true")
    p.add_argument("--preserve",action="store_true")
    p.add_argument("--records",action="store_true")
    p.add_argument("--interproc",action="store_true")
    p.add_argument("--flow",action="store_true",help="merge repeated predicates and eliminate dead register copies")
    p.add_argument("--switches",action="store_true")
    p.add_argument("--min-size",type=int,default=0)
    p.add_argument("--prototypes",action="store_true",help="compile calls with recovered parameter widths")
    from ghidra_callforms import FORMS
    p.add_argument("--form",choices=FORMS)
    args=p.parse_args();region=args.region;flavor="ghidra_dwarf" if args.dwarf else "ghidra_infer" if args.infer else "ghidra_stack" if args.stack else "ghidra"
    if args.interproc:args.records=True
    if args.records:flavor+="_records"
    if args.interproc:flavor+="_interproc"
    if args.preserve:flavor+="_preserve"
    if args.switches:flavor+="_switches"
    listing=flavor.replace("_","-")
    if args.flow:flavor+="_flow"
    if args.prototypes:flavor+="_proto"
    if args.form:flavor+="_"+args.form
    if args.syntax:flavor+="_syntax"
    if args.relocated:flavor+="_relocated"
    manifest=ROOT/"data/matches"/f"{flavor}_{region}_matches.tsv"
    parts={m.name:m for m in modules(region)}
    common={a:mode for n in ("main","itcm","dtcm") for _,mode,_,a in parts[n].symbols}
    known=other_claims(manifest.name)
    rows=[]
    if manifest.exists():
        with manifest.open() as f:rows=list(csv.reader(f,delimiter="\t"))[1:]
    claimed={(r[0],r[1],int(r[3],16)) for r in rows}|known
    tasks=[]
    for file in sorted((ROOT/"build"/listing/region).glob("*.c")):
        if file.stem not in parts:continue
        records={}
        if args.records:
            from ghidra_records import STRUCT
            records={m[1]:m[0] for m in STRUCT.finditer(file.with_suffix(".records.h").read_text())}
        code={int(m[1],16):m[2] for m in BLOCK.finditer(file.read_text(encoding="utf8"))}
        ret={};params={}
        for line in file.with_suffix(".tsv").read_text().splitlines():
            adr,_,_,_,_,typ,arguments=line.split("\t")
            if typ:ret[int(adr,16)]=typ
            if args.prototypes and typ:
                params[int(adr,16)]=[x for x in arguments.split(",") if x not in ("","void")]
        if args.infer:
            from ghidra_types import abi
            for line in file.with_suffix(".tsv.returns").read_text().splitlines():
                adr,typ=line.split("\t")
                ret.setdefault(int(adr,16),abi(typ))
        for mod in (("main","itcm","dtcm") if file.stem=="main" else (file.stem,)):
            part=parts[mod];modes=common|{a:mode for _,mode,_,a in part.symbols}
            items=[(*row,code[row[3]]) for row in part.symbols if row[2]>=args.min_size and row[3] in code and (region,mod,row[3]) not in claimed]
            loads=sorted((addr,entry[1]) for addr,entry in references(region,mod).items() if entry[0]=="load")
            for i in range(0,len(items),45):
                tasks.append((region,part,items[i:i+45],modes,ret,loads,items[i][3],flavor,args.seeds,params,args.form,records))
    with ThreadPoolExecutor(args.jobs) as pool:
        for result in pool.map(run,tasks):
            rows.extend(result)
    known=other_claims(manifest.name)
    rows=[r for r in rows if (r[0],r[1],int(r[3],16)) not in known]
    with manifest.with_suffix(".tmp").open("w",newline="") as f:
        w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerows(rows)
    manifest.with_suffix(".tmp").replace(manifest)
    print(region,len(rows),"Ghidra matches",sum(int(r[5]) for r in rows),"bytes")
if __name__=="__main__":
    main()
