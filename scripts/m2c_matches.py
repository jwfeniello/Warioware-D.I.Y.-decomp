"""Compile m2c output and retain whole functions whose relocated bytes match."""
import argparse
import bisect
import csv
import os
import re
import subprocess
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from modules import ROOT, modules
from verify import HEADER, address_functions, resolve_at, mw_version
from runtime_calls import bind_runtime

PREAMBLE = HEADER + """typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

"""
BODY = re.compile(r"^([\w *]+?)(\w+)\(([^\n;{}]*)\) \{\n(.*?)^\}",re.M|re.S)
SYMBOL = re.compile(r"\b(?:func|data)_(?:ov\d+_)?([0-9a-f]{8})(?P<arity>_a\d+)?\b|\.L_(?P<label>[0-9a-f]{8})")
COLUMNS = ("region","module","symbol","address","mode","size","implementation")
UNSUPPORTED = re.compile(r"\b(?:M2C_(?!FIELD\b|UNK)|BSWAP|GLUE_|ARM_RRX|ERROR)")

def typed_params(params):
    if not params:
        return "void"
    parts = params.split(",")
    for i, arg in enumerate(parts):
        if not re.search(r"\barg\d+\b",arg) and arg.strip()!="void":
            if re.fullmatch(r"[\w\s*]+",arg):
                parts[i]=arg+" unused"+str(i)
    return ",".join(parts)

def declarations(text):
    structs = re.findall(r"^struct \w+ \{\n.*?^\};",text,re.M|re.S)
    prototypes = {}
    for m in re.finditer(r"^([A-Za-z_][\w \t*]*?)(func_[\w.]+)\([^\n{};]*\);$",text,re.M):
        ret,name = m.groups()
        if "\n" in ret.strip():
            ret=ret.splitlines()[-1]
        prototypes[name]=ret.strip()+" "+name+"();"
    variables = {}
    for decl in re.findall(r"^extern [^;\n]+;",text,re.M):
        for m in SYMBOL.finditer(decl):
            variables[m[0]]=decl
    return structs,prototypes,variables

def prepare(listing,module,global_modes,known,region):
    text=listing.read_text(encoding="utf8",errors="replace")
    structs,prototypes,variables=declarations(text)
    records=listing.parent.parent.name.startswith("m2c-records")
    if records or listing.parent.parent.name in ("m2c-consensus","m2c-sdkflow","m2c-stackargs","m2c-callsite","m2c-repaired","m2c-globals","m2c-pointers"):
        context=listing.with_suffix(".h").read_text()
        if records or listing.parent.parent.name=="m2c-pointers":
            by_name={s.split("{",1)[0].strip():s for s in structs}
            for definition in declarations(context)[0]:
                by_name[definition.split("{",1)[0].strip()]=definition
            structs=list(by_name.values())
        for line in context.splitlines():
            if line.startswith("extern "):
                for data in SYMBOL.finditer(line):
                    if data[0].startswith("data_"):variables[data[0]]=line
            match=re.search(r"\b(func_\w+)\([^;]*\);$",line)
            if match:
                prototypes[match[1]]=line
    symbols={n:(mode,size,a) for n,mode,size,a in module.symbols}
    modes=global_modes | {a:mode for _,mode,_,a in module.symbols}
    def rename(match):
        addr=int(match[1] or match["label"],16)
        thumb=match[0].startswith("func_") and modes.get(addr)=="thumb"
        return f"target_{addr|thumb:08x}"+(match["arity"] or "")
    bodies={}
    for m in BODY.finditer(text):
        ret,n,params,body=m.groups()
        if n not in symbols:
            continue
        mode,size,addr=symbols[n]
        if (region,module.name,addr) in known or UNSUPPORTED.search(body):
            continue
        # Raw stack placeholders indicate a missing access width or layout.
        if "M2C_ERROR" in body or len(body)>180000:
            continue
        suffix=listing.parent.parent.name.replace("-","_")
        impl=f"{module.name}_{addr:08x}_{region}_{suffix}"
        signature=ret.strip()+" "+impl+"("+typed_params(params)+")"
        source=signature+" {\n"+body+"}"
        declarations_needed=set()
        for ref in set(m[0] for m in SYMBOL.finditer(body)):
            if ref in variables:
                declarations_needed.add(variables[ref])
            elif ref in prototypes:
                declarations_needed.add(prototypes[ref])
            elif ref.startswith("func_") or ref.startswith(".L_"):
                declarations_needed.add("extern s32 "+ref+"();")
            else:
                declarations_needed.add("extern M2C_UNK "+ref+";")
        off=addr-module.base
        row=(region,module.name,n,hex(addr),mode,size,impl)
        source=SYMBOL.sub(rename,source)
        decls={SYMBOL.sub(rename,d) for d in declarations_needed}
        if "SECOND_REG(" in source:
            pairs=re.findall(r"\bSECOND_REG\((target_[0-9a-f]{8})\(",source)
            if len(pairs)!=source.count("SECOND_REG("):
                continue
            for callee in set(pairs):
                source=source.replace("SECOND_REG("+callee+"(","SECOND_REG("+callee+"_pair(")
                decls.add("extern u64 "+callee+"_pair();")
        bodies[impl]=(row,source,decls,module.data[off:off+size])
    return structs,bodies

def emit(structs,items):
    decls=sorted({decl for _,_,decls,_ in items.values() for decl in decls})
    if any(s.startswith("struct Data_") for s in structs):
        refs="\n".join(decls+[body for _,body,_,_ in items.values()]+[s for s in structs if not s.startswith("struct Data_")])
        needed=set(re.findall(r"\bstruct (Data_\w+)\b",refs))
        definitions={s.split()[1]:s for s in structs if s.startswith("struct Data_")}
        pending=list(needed)
        while pending:
            deps=set(re.findall(r"\bstruct (Data_\w+)\b",definitions.get(pending.pop(),"")))-needed
            pending.extend(deps);needed.update(deps)
        structs=[s for s in structs if not s.startswith("struct Data_") or s.split()[1] in needed]
    source=PREAMBLE+"\n".join(structs)+"\n"+"\n".join(decls)+"\n\n"
    starts=[]
    line=source.count("\n")+1
    chunks=[source]
    for name,(_,body,_,_) in items.items():
        starts.append((line,name))
        chunks.append(body+"\n\n")
        line+=body.count("\n")+2
    return "".join(chunks),starts

def compile_subset(path,structs,items,mode,flags):
    cw=ROOT/"tools/cw/mwccarm"
    while items:
        source,starts=emit(structs,items)
        path.write_text(source)
        cmd=[cw/mw_version(path.name)/"mwccarm.exe","-proc","arm946e","-lang","c99","-enum","int",
             "-interworking",*flags,*(["-thumb"] if mode=="thumb" else []),"-c",path,"-o",path.with_suffix(".o")]
        result=subprocess.run(cmd,capture_output=True,env=dict(os.environ,LM_LICENSE_FILE=str(cw/"license.dat")))
        log=(result.stdout+result.stderr).decode(errors="replace")
        bad=set()
        for msg in log.split("###"):
            if "Error:" not in msg and "not initialized before being used" not in msg:
                continue
            ice=re.search(r"compiling '([^']+)'",msg)
            if ice:
                bad.add(ice[1])
            for number in re.findall(r"^#\s+(\d+):",msg,re.M):
                where=bisect.bisect_right(starts,(int(number),"\uffff"))-1
                if where>=0:
                    bad.add(starts[where][1])
        if result.returncode and not bad.intersection(items):
            # Conflicting declarations in inferred headers can affect unrelated functions.
            if len(items)>1:
                keys=list(items)
                mid=len(keys)//2
                a=compile_subset(path,structs,{k:items[k] for k in keys[:mid]},mode,flags)
                b=compile_subset(path,structs,{k:items[k] for k in keys[mid:]},mode,flags)
                return a|b
            return {}
        if not result.returncode:
            objects=address_functions(path.with_suffix(".o"))
            return {n:bind_runtime(n,objects[n]) for n in items.keys() & objects.keys() if n not in bad}
        items={n:v for n,v in items.items() if n not in bad}
    return {}

def work(arg):
    listing,module,global_modes,known,region=arg
    structs,bodies=prepare(listing,module,global_modes,known,region)
    matched=[]
    near=[]
    variant=listing.parent.parent.name.replace("-","_")
    out=ROOT/"src"/variant/region
    out.mkdir(parents=True,exist_ok=True)
    for mode in ("arm","thumb"):
        group={n:v for n,v in bodies.items() if v[0][4]==mode}
        for tag,flag in (("","-O4,p"),("size_","-O4,s")):
            if not group:
                break
            filename=f"mw_calls_{variant}_{tag}{region}_{listing.stem.replace('-','_')}_{mode}.c"
            path=listing.with_name(filename)
            objs=compile_subset(path,structs,group,mode,[flag])
            exact={}
            for n,obj in objs.items():
                row,body,decl,original=group[n]
                code=resolve_at(obj,int(row[3],16))
                if code==original:
                    exact[n]=group[n]
                    matched.append(row)
                elif code and len(code)==len(original) and len(code)>=64:
                    words=sum(code[i:i+4]!=original[i:i+4] for i in range(0,len(code),4))
                    if words <= 6:
                        near.append((words,*row))
            if exact:
                (out/filename).write_text(emit(structs,exact)[0])
                for n in exact:
                    del group[n]
    return matched,near

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument("region",choices=("usa","eur"))
    parser.add_argument("--jobs",type=int,default=4)
    parser.add_argument("--context",action="store_true")
    parser.add_argument("--registers",action="store_true")
    args=parser.parse_args()
    region=args.region
    directory=ROOT/"build"/("m2c-register" if args.registers else "m2c-context" if args.context else "m2c")/region
    variant=directory.parent.name.replace("-","_")
    out=ROOT/"data/matches"/f"{variant}_{region}_matches.tsv"
    known=set()
    for path in (ROOT / "data/matches").glob("*_matches.tsv"):
        if path==out:
            continue
        with path.open() as f:
            known.update((r["region"],r["module"],int(r["address"],16)) for r in csv.DictReader(f,delimiter="\t"))
    parts={p.name:p for p in modules(region)}
    global_modes={a:mode for key in ["main","itcm","dtcm"] for _,mode,_,a in parts[key].symbols}
    listings=sorted(directory.glob("*.s"))
    worklist=[]
    for s in listings:
        path=s.with_suffix(".c")
        if not path.exists():
            raise RuntimeError("Missing listing "+str(path))
        worklist.append((path,parts[path.stem.split("-")[0]],global_modes,known,region))
    near_path=directory/"near.tsv"
    staged=out.with_suffix(".tmp")
    total=count=0
    with ThreadPoolExecutor(args.jobs) as pool, staged.open("w",newline="") as f, near_path.open("w",newline="") as nf:
        writer=csv.writer(f,delimiter="\t")
        writer.writerow(COLUMNS)
        near_writer=csv.writer(nf,delimiter="\t")
        near_writer.writerow(("different_words",*COLUMNS))
        for i,(rows,near) in enumerate(pool.map(work,worklist),1):
            writer.writerows(rows)
            near_writer.writerows(near)
            total+=sum(r[5] for r in rows)
            count+=len(rows)
            if i%20==0:
                print(region,i,"/",len(worklist),count,"matches",total,"bytes",flush=True)
    staged.replace(out)
    print(region,count,"new matched functions",total,"verified bytes",flush=True)

if __name__=="__main__":
    main()
