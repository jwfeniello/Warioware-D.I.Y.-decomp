"""Recover pointee types for ARM register parameters before decompiling their callers."""
import argparse
import re
from concurrent.futures import ThreadPoolExecutor
from global_pointers import pointer_decl,pointer_uses
from m2c_listings import FUNCTION,decompile
from modules import ROOT,modules
from sdk_matches import other_claims

PROTO=re.compile(r"^([\w *]+?)(func_(?:ov\d+_)?[0-9a-f]{8})(_a\d+)?\(([^()]*)\);$")


def main():
    ap=argparse.ArgumentParser()
    ap.add_argument("region",choices=("usa","eur"))
    ap.add_argument("--jobs",type=int,default=3)
    ap.add_argument("--only",nargs="+")
    ap.add_argument("--base",choices=("stackargs","consensus","callsite","context"),default="stackargs")
    ap.add_argument("--globals",action="store_true")
    ap.add_argument("--classes",action="store_true")
    ap.add_argument("--members",action="store_true",help="trace pointer-valued fields and signed uses through branches")
    ap.add_argument("--interproc",action="store_true",help="propagate observed pointer parameters and results across direct calls")
    ap.add_argument("--arrays",action="store_true",help="recover embedded arrays from bounded constant-stride access")
    args=ap.parse_args();reg=args.region;known=other_claims("")
    parts={m.name:m for m in modules(reg)}
    suffix="" if args.base=="stackargs" else "-"+args.base
    tag="m2c-records"+suffix+("-globals" if args.globals else "")+("-classes" if args.classes else "")+("-members" if args.members else "")
    if args.interproc:tag+="-interproc"
    if args.arrays:tag+="-arrays"
    src=ROOT/"build"/("m2c-"+args.base)/reg;out=ROOT/"build"/tag/reg
    out.mkdir(parents=True,exist_ok=True)
    specs={};known_symbols=set();receiver_uses={};forwarded={}
    if args.interproc:
        from call_record_types import inferred_signatures
        specs=inferred_signatures(parts,args.only)
        print(sum(-1 in sig for sig in specs.values()),"pointer-valued function returns",flush=True)
    for mod,part in parts.items():
        for sym,mode,n,a in part.symbols:
            if (reg,mod,a) in known:known_symbols.add(sym)
            if args.interproc:continue
            if args.only and mod not in (*args.only,"main","dtcm","itcm"):continue
            off=a-part.base;binary=part.data[off:off+n]
            inferred={}
            if args.members:
                from typed_members import infer,receiver
                observed=infer(binary,a,mode)
                for i in range(4):
                    result=receiver(f"{sym}_arg{i}",(i,),observed)
                    if result and result[0]!="void *":inferred[i]=result
                if inferred:specs[sym]=inferred
                if not args.classes:continue
            if args.classes:
                observations,forwarded[mod,sym]=pointer_uses(binary,a,mode,True,True)
                if -1 in observations:receiver_uses[sym]=observations[-1]
            else:observations=pointer_uses(binary,a,mode,True)
            for key,uses in observations.items():
                if key>=0 or not any(0<=off<=0x20000 for off,_,_,_ in uses):continue
                i=-key-1;label=f"{sym}_arg{i}"
                d=pointer_decl(label,uses)
                if not d:continue
                definition,decl=d
                param=decl.removeprefix("extern ").removesuffix(label+";").strip()
                if param!="void *":inferred.setdefault(i,(param,definition))
            if inferred:specs[sym]=inferred
    if args.classes:
        from class_parameters import class_parameters
        classes=class_parameters(reg,parts,receiver_uses,forwarded)
        for sym,definition in classes.items():specs.setdefault(sym,{})[0]=definition
        print(len(classes),"methods with inferred RTTI class receivers",flush=True)
    if args.arrays:
        from object_array_types import collect,layout
        changed_arrays=0;array_symbols=set()
        for sym,params in collect(src).items():
            for i,arrays in params.items():
                rec=layout(f"{sym}_arg{i}",specs.get(sym,{}).get(i),arrays)
                if rec:
                    specs.setdefault(sym,{})[i]=rec
                    array_symbols.add(sym)
                    changed_arrays+=1
        print(changed_arrays,"parameters with embedded array bounds",flush=True)
    tasks=[];count=0
    for path in sorted(src.glob("*.s")):
        if args.only and path.stem.split("-")[0] not in args.only:continue
        definitions={};new=[];changed=set()
        header=path.with_suffix(".h").read_text().splitlines()
        for line in header:
            m=PROTO.fullmatch(line)
            if not m or m[2] not in specs:new.append(line);continue
            params=[s.strip() for s in m[4].split(",")]
            result_type=m[1]
            for i,(typ,struct) in specs[m[2]].items():
                if i==-1:
                    if result_type.strip() in ("void","u64","s64","f64"):continue
                    result_type=typ+" "
                    changed.add(m[2]+(m[3] or ""))
                    if struct:definitions[typ]=struct
                    continue
                if i>=len(params) or params[i] in ("void","u64","s64","f64") or params[i]==typ:continue
                params[i]=typ;changed.add(m[2]+(m[3] or ""))
                if struct:definitions[typ]=struct
            new.append(f"{result_type}{m[2]}{m[3] or ''}("+", ".join(params)+");")
        if args.arrays:changed={sym for sym in changed if re.sub(r"_a\d+$","",sym) in array_symbols}
        blocks=[m[0] for m in FUNCTION.finditer(path.read_text()) if m[1] not in known_symbols and
                (m[1] in changed or any(fn in changed for fn in re.findall(r"\bfunc_\w+",m[0])))]
        if not blocks:continue
        globals_=[]
        if args.globals:
            for context in ("m2c-pointers","m2c-globals"):
                p=ROOT/"build"/context/reg/path.with_suffix(".h").name
                if not p.is_file():continue
                text=p.read_text()
                for st in re.findall(r"^struct Data_\w+ \{\n.*?^\};",text,re.M|re.S):
                    definitions.setdefault(st.split("{")[0].strip()+" *",st)
                for decl in re.findall(r"^extern [^;\n]+;",text,re.M):
                    syms=re.findall(r"\bdata_\w+",decl)
                    if syms and not any(re.search(r"\b"+re.escape(syms[0])+r"\b",g) for g in globals_):globals_.append(decl)
        # The base integer typedefs must precede the fields' declarations.
        at=next((i for i,l in enumerate(new) if PROTO.fullmatch(l)),len(new))
        hdr="\n".join(new[:at]+list(definitions.values())+globals_+new[at:])+"\n"
        asm=".syntax unified\n.text\n"+"\n\n".join(blocks)+"\n"
        dest=out/path.name;h=dest.with_suffix(".h")
        if not dest.exists() or dest.read_text()!=asm or not h.exists() or h.read_text()!=hdr:
            dest.write_text(asm);h.write_text(hdr);dest.with_suffix(".c").unlink(missing_ok=True)
        tasks.append(dest);count+=len(blocks)
    print(len(specs),"typed signatures,",count,"remaining functions in",len(tasks),"units",flush=True)
    with ThreadPoolExecutor(args.jobs) as pool:
        for i,_ in enumerate(pool.map(decompile,tasks),1):
            if i%20==0 or i==len(tasks):print(i,"/",len(tasks),flush=True)


if __name__=="__main__":main()

