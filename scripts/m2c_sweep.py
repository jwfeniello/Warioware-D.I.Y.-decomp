"""Try alternative CodeWarrior builds and C representations on remaining whole functions."""
import argparse
import csv
import re
from concurrent.futures import ThreadPoolExecutor
from modules import ROOT, modules
from m2c_matches import prepare, compile_subset, emit, COLUMNS
from verify import resolve_at

EXTRA=["-gccext,on","-char","signed","-inline","on,noauto"]
def byte_addresses(body):
    pointers=set(re.findall(r"\*+\s*((?:arg\d+|temp_\w+|var_\w+|sp[0-9A-F]+))\b",body.split("{",1)[0]))
    pointers.update(re.findall(r"^\s*[\w ]+?\*+\s*(\w+);",body,re.M))
    if not pointers:
        return body
    pattern=r"(?<![\w*])\b("+"|".join(map(re.escape,pointers))+r")\b(?=\s*[+-]\s*(?:0x|[1-9]|var_|temp_|arg))"
    return re.sub(pattern,r"((void *)\1)",body)

def variants(body):
    yield "natural",body
    byte=byte_addresses(body)
    if body!=byte:
        yield "byte",byte
    if "M2C_FIELD(" in body:
        yield "volatile",body.replace("M2C_FIELD(","VOL_FIELD(")
    # m2c can fold updates to a flag word that happens to start at zero.
    # Preserve the bit-set operation if the original compiler kept it.
    if "goto " not in body:
        for init in re.finditer(r"^    (var_\w+) = 0;",body,re.M):
            name=re.escape(init[1])
            tail=body[init.end():]
            changed=re.sub(r"^(\s+)("+name+r") = (1|2|4|8|0x[0-9A-F]+);",r"\1\2 |= \3;",tail,flags=re.M)
            if changed!=tail:
                yield "flags_"+init[1],body[:init.end()]+changed

def work(args):
    path,m,syms,known,region,versions,search=args
    structs,base=prepare(path,m,syms,known,region)
    structs=structs+["#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))"]
    out=ROOT/"src/sweep"/region
    out.mkdir(parents=True,exist_ok=True)
    tmp=ROOT/"build/sweep"/region
    tmp.mkdir(parents=True,exist_ok=True)
    rows=[]
    tag=path.parent.parent.name.replace("-","_")
    if search:
        tag+="_"+search
    if search in ("frames","access"):
        from stack_frames import allocations,frames
        asm=path.with_suffix(".s").read_text()
        prologues=allocations(asm)
    if search=="access":
        from m2c_listings import FUNCTION
        from typed_accesses import sources as access_variants
        assembly={match[1]:match[0] for match in FUNCTION.finditer(asm)}
    if search=="abi":
        base={n:item for n,item in base.items() if re.search(r"\b(NULL|SECOND_REG|MULTU_HI|MULT_HI|ROTATE_RIGHT|CLZ)\b",item[1])}
    if search in ("aggregate","objects","bulk","regobjects"):
        from aggregate_calls import DEFS,variants as aggregate_variants
        structs.extend(DEFS)
        if search=="objects":
            from word_objects import variants as object_variants
    if search=="control":
        from control_forms import variants as control_variants
    if search=="tableorder":
        from switch_tables import variants as switch_variants
        from m2c_listings import FUNCTION
        assembly={match[1]:match[0] for match in FUNCTION.finditer(path.with_suffix(".s").read_text()) if "; jump table" in match[0]}
    if search=="integers":
        from integer_forms import variants as integer_variants
    if search in ("bulk","regobjects"):
        from bulk_arguments import variants as bulk_variants
        from register_objects import variants as register_variants
        from m2c_listings import FUNCTION
        assembly={match[1]:match[0] for match in FUNCTION.finditer(path.with_suffix(".s").read_text())}
    for mode in ("arm","thumb"):
        group={n:item for n,item in base.items() if item[0][4]==mode}
        for ver in versions:
            options=[("","-O4,p"),("size_","-O4,s")]
            if search=="optlevels":
                from verify import mw_optimization
                options=[(name+"_",mw_optimization("_"+name+"_")) for name in ("o2p","o3p","o2s","o1p")]
            for opt,flag in options:
                if not group:
                    break
                variants_by_name={}
                original_name={}
                for n,(row,body,decl,data) in group.items():
                    if search=="optlevels":
                        sources=[("natural",body)]
                    elif search=="tables":
                        from global_loads import variants as global_tables
                        forms=global_tables(body,data,int(row[3],16),mode)
                        sources=[("array"+str(i),text) for i,text in enumerate(dict.fromkeys(forms))]
                    elif search=="flowtables":
                        from table_loops import variants as table_loops
                        sources=[("loop"+str(i),text) for i,text in enumerate(table_loops(body,data,int(row[3],16),mode))]
                    elif search=="tableorder":
                        sources=switch_variants(body,assembly.get(row[2],""))
                    elif search=="regobjects":
                        sources=register_variants(body,assembly.get(row[2],""),decl)
                    elif search=="bulk":
                        sources=bulk_variants(body,assembly.get(row[2],""))
                        decl={re.sub(r"(\btarget_[0-9a-f]{8}(?:_a\d+)?(?:_pair)?)\([^;]*\);$",r"\1();",d) for d in decl}
                    elif search=="integers":
                        sources=integer_variants(body)
                    elif search=="control":
                        sources=control_variants(body)
                    elif search=="objects":
                        sources=object_variants(body)
                        decl={re.sub(r"(\btarget_[0-9a-f]{8}(?:_pair)?)\([^;]*\);$",r"\1();",d) for d in decl}
                    elif search=="aggregate":
                        sources=aggregate_variants(body)
                    elif search=="access":
                        sources=access_variants(body,assembly.get(row[2],""),prologues.get(row[2],(0,False)))
                        decl={re.sub(r"(\btarget_[0-9a-f]{8}(?:_pair)?)\([^;]*\);$",r"\1();",d) for d in decl}
                    else:
                        sources=frames(body,prologues.get(row[2],(0,False))) if search=="frames" else variants(body)
                    for kind,source in sources:
                        suffix="_"+search if search in ("abi","access","objects","control","integers","bulk","regobjects","tables","flowtables") else ""
                        ident=n+suffix+"_sweep_"+ver+"_"+kind+("_"+opt[:-1] if search=="optlevels" else "_s" if opt else "")
                        new=row[:-1]+(ident,)
                        variants_by_name[ident]=(new,source.replace(n+"(",ident+"("),decl,data)
                        original_name[ident]=n
                if not variants_by_name:continue
                filename=f"mw_calls_typed_sweep_{ver}_{opt}{region}_{tag}_{path.stem.replace('-','_')}_{mode}.c"
                obj=compile_subset(tmp/filename,structs,variants_by_name,mode,[flag,*EXTRA])
                exact={}
                for ident in sorted(obj):
                    n=original_name[ident]
                    if n not in group:
                        continue
                    row,body,decl,data=variants_by_name[ident]
                    if resolve_at(obj[ident],int(row[3],16))==data:
                        exact[ident]=variants_by_name[ident]
                        rows.append(row)
                        del group[n]
                if exact:
                    (out/filename).write_text(emit(structs,exact)[0])
    return rows

def main():
    p=argparse.ArgumentParser()
    p.add_argument("region",choices=["usa","eur"])
    styles=["m2c","m2c-context","m2c-register","m2c-consensus","m2c-sdkflow","m2c-stackargs","m2c-arity","m2c-arity-frames","m2c-callsite","m2c-repaired","m2c-verified","m2c-globals","m2c-pointers"]
    styles.extend("m2c-records"+base+suffix+classes+members for base in ("","-context","-consensus","-callsite") for suffix in ("","-globals") for classes in ("","-classes") for members in ("","-members"))
    styles.extend(style+"-interproc" for style in tuple(styles) if style.startswith("m2c-records"))
    styles.extend(style+"-arrays" for style in tuple(styles) if style.startswith("m2c-records"))
    from m2c_listings import RECORD_FORMS
    styles.extend(style+"-"+form for style in tuple(styles) if style.startswith("m2c-records") for form in RECORD_FORMS)
    p.add_argument("listing",choices=styles)
    p.add_argument("--versions",nargs="+",choices=["sp2p4","sp1p5","dsi12","cw12"],default=["sp2p4","sp1p5","dsi12","cw12"])
    p.add_argument("--jobs",type=int,default=5)
    group=p.add_mutually_exclusive_group()
    for key,help_text in {"frames":"recover address-taken stack objects","abi":"retry pointer nulls and fixed-width operations",
                          "access":"infer dereference widths","aggregate":"recover vtable recipients and struct copies",
                          "objects":"recover stack, field, and by-value argument aggregates",
                          "control":"recover switch order, indexed loops, and field initialization",
                          "integers":"recover integer promotion, compound stores and boolean conversions",
                          "bulk":"recover by-value arguments from ARM multi-register loads",
                          "tables":"recover types and byte offsets for indexed global loads",
                          "flowtables":"track table bases across branches and recover counted loops",
                          "regobjects":"track data flow of by-value call arguments across ARM registers and stack slots",
                          "optlevels":"try alternative Metrowerks optimization levels on unmatched C functions",
                          "tableorder":"recover switch case layout from ARM branch tables"}.items():
        group.add_argument("--"+key,dest="search",action="store_const",const=key,help=help_text)
    args=p.parse_args()
    region=args.region
    directory=ROOT/"build"/args.listing/region
    manifest=ROOT/"data/matches"/("sweep_"+args.listing.replace("-","_")+("_"+args.search if args.search else "")+"_"+region+"_matches.tsv")
    known=set()
    for path in (ROOT / "data/matches").glob("*_matches.tsv"):
        if path!=manifest:
            with path.open() as f:
                known.update((r["region"],r["module"],int(r["address"],16)) for r in csv.DictReader(f,delimiter="\t"))
    parts={m.name:m for m in modules(region)}
    syms={a:mode for key in ("main","itcm","dtcm") for _,mode,_,a in parts[key].symbols}
    tasks=[(s.with_suffix(".c"),parts[s.stem.split("-")[0]],syms,known,region,args.versions,args.search) for s in sorted(directory.glob("*.s"))]
    result=[]
    with ThreadPoolExecutor(args.jobs) as pool:
        for i,rows in enumerate(pool.map(work,tasks),1):
            result.extend(rows)
            if i%20==0:
                print(i,"/",len(tasks),len(result),"matches",sum(r[5] for r in result),"bytes",flush=True)
    # Other independent passes may have accepted a function during the sweep.
    for path in (ROOT / "data/matches").glob("*_matches.tsv"):
        if path!=manifest:
            with path.open() as f:
                known.update((r["region"],r["module"],int(r["address"],16)) for r in csv.DictReader(f,delimiter="\t"))
    result=[r for r in result if (r[0],r[1],int(r[3],16)) not in known]
    with manifest.open("w",newline="") as f:
        w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerows(result)
    print(len(result),"new matches",sum(r[5] for r in result),"bytes",flush=True)

if __name__=="__main__":
    main()
