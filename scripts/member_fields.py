"""Refine C++ member conversions at the first differing window of a compiled initializer."""
import argparse
import csv
import hashlib
import re
from collections import defaultdict
from pathlib import Path
from member_arrays import SYMBOL,score
from modules import ROOT,modules
from verify import address_functions,compile_c,resolve_at,match_rows
from sdk_matches import COLUMNS

def replacements(line,i):
    stripped=line.strip()
    lhs,sep,rhs=stripped[:-1].partition(" = ")
    m=re.fullmatch(r"static_cast<(\w+)>\((.+)\)",rhs)
    if not sep or not m:
        return
    dstt,source=m.groups()
    srct="OwnerMethod" if dstt=="BaseMethod" else "BaseMethod"
    yield "local_source",f"{{ {srct} method = {source}; {lhs} = static_cast<{dstt}>(method); }}"
    yield "local_result",f"{{ {dstt} method = static_cast<{dstt}>({source}); {lhs} = method; }}"
    yield "ref_destination",f"{{ {dstt} &destination = {lhs}; destination = {rhs}; }}"
    yield "both_refs",f"{{ const {srct} &method = {source}; {dstt} &destination = {lhs}; destination = static_cast<{dstt}>(method); }}"
    yield "read_first",f"{{ {srct} method = {source}; {dstt} &destination = {lhs}; destination = static_cast<{dstt}>(method); }}"
    yield "inline",f"assign_member({lhs}, {source});"
    yield "inline_source_first",f"assign_member_from({source}, {lhs});"
    yield "inline_ref",f"assign_member_ref({lhs}, {source});"
    yield "inline_ret",f"{lhs} = converted_member({source});"
    yield "volatile_source",f"{lhs} = static_cast<{dstt}>(*static_cast<const volatile {srct} *>(&({source})));"
    yield "volatile_destination",f"*static_cast<volatile {dstt} *>(&({lhs})) = {rhs};"
    yield "volatile_both",f"*static_cast<volatile {dstt} *>(&({lhs})) = static_cast<{dstt}>(*static_cast<const volatile {srct} *>(&({source})));"
    yield "volatile_fptr",f"{lhs} = static_cast<{dstt}>(*reinterpret_cast<const volatile {srct} *>(&({source})));"

def main(region,module,address):
    mod=next(m for m in modules(region) if m.name==module)
    symbol,mode,size,_=next(item for item in mod.symbols if item[3]==address)
    wanted=mod.data[address-mod.base:address-mod.base+size]
    root=ROOT/"build/member-arrays"/region
    original=f"{module}_{address:08x}_{region}_member_arrays"
    cached=root/(original+"_best.cpp")
    if not cached.exists():
        return
    source=cached.read_text()
    ident=original+"_fields"
    before,tail=source.replace(original+"(",ident+"(").split('extern "C" void '+ident+"() {")
    lines=tail.strip().splitlines()[:-1]
    src_type="OwnerMethod" if any("static_cast<BaseMethod>(" in l for l in lines) else "BaseMethod"
    dst_type="BaseMethod" if src_type=="OwnerMethod" else "OwnerMethod"
    before+=f"""
static inline void assign_member({dst_type} &to, {src_type} from) {{ to=static_cast<{dst_type}>(from); }}
static inline void assign_member_from({src_type} from, {dst_type} &to) {{ to=static_cast<{dst_type}>(from); }}
static inline void assign_member_ref({dst_type} &to, const {src_type} &from) {{ to=static_cast<{dst_type}>(from); }}
static inline {dst_type} converted_member({src_type} from) {{ return static_cast<{dst_type}>(from); }}
"""
    def render(edit):
        return before+'extern "C" void '+ident+'() {\n'+"\n".join("    "+l.strip() for l in edit)+"\n}\n"
    work=ROOT/"build/member-fields"/region
    dest=ROOT/"src/member_arrays"/region
    for p in (work,dest):p.mkdir(parents=True,exist_ok=True)
    path=work/f"mw_calls_{ident}_arm.cpp"
    known={}
    result=None
    def evaluate(options):
        nonlocal result
        pending=[]
        for forms in options:
            key=hashlib.sha256("\n".join(forms).encode()).digest()
            if key not in known:
                known[key]=None
                pending.append((key,forms))
        for i in range(0,len(pending),36):
            group=pending[i:i+36];chunks=[]
            for j,(_,forms) in enumerate(group):
                name=ident+"_v"+str(j)
                txt=render(forms).replace(ident+"(",name+"(",1)
                chunks.append(f"namespace member_{j} {{\n"+SYMBOL.sub(lambda m:m[0]+f"_a{j+1}",txt)+"}")
            path.write_text("\n".join(chunks))
            objs=address_functions(compile_c(path,mode,path.with_suffix(".o"),quiet=True))
            for j,(key,forms) in enumerate(group):
                obj=objs.get(ident+"_v"+str(j))
                if not obj:continue
                b=resolve_at(obj,address)
                rank=score(b,wanted)
                first=next((k for k in range(0,min(len(b),len(wanted)),4) if b[k:k+4]!=wanted[k:k+4]),min(len(b),len(wanted)))
                known[key]=(rank,first,forms)
                if b==wanted:
                    txt=render(forms);path.write_text(txt)
                    final=address_functions(compile_c(path,mode,path.with_suffix(".o"),quiet=True)).get(ident)
                    if final and resolve_at(final,address)==wanted:
                        (dest/path.name).write_text(txt)
                        result=(region,module,symbol,hex(address),mode,size,ident)
                        return
    evaluate([lines])
    best=max(x for x in known.values() if x is not None)
    def changes(baseline,first):
        # Each converted pointer owns an eight-byte stack temporary. A window of
        # source statements around the first code difference localizes rewrites.
        at=round(first/max(1,size)*len(lines))
        start=max(0,at-7);stop=min(len(lines),at+7)
        sites=[(i,dict(replacements(lines[i],i))) for i in range(start,stop)]
        for i,forms in sites:
            for v in set(forms.values()):
                yield baseline[:i]+[v]+baseline[i+1:]
        for style in set(k for _,opts in sites for k in opts):
            for lo,hi in ((start,stop),(at,stop),(max(0,at-2),stop),(max(0,at-1),stop),(max(0,stop-4),stop),(max(0,stop-3),stop),(max(0,stop-2),stop)):
                new=baseline[:]
                for i,forms in sites:
                    if lo<=i<hi and style in forms:
                        new[i]=forms[style]
                yield new
    for stage in range(4):
        seeds=sorted((v for v in known.values() if v is not None),key=lambda v:(-v[0],-v[1]))[:4]
        for _,first,forms in seeds:
            evaluate(changes(forms,first))
            if result:break
        if result:break
        new=max((x for x in known.values() if x is not None),key=lambda v:(v[0],v[1]))
        print(module,stage,len(known),"best",new[:2],flush=True)
        if new[:2]<=best[:2]:break
        best=new
    if result:
        manifest=ROOT/"data/matches"/f"member_field_{module}_{region}_matches.tsv"
        if not any(r["region"]==region and r["module"]==module and int(r["address"],16)==address for r in match_rows()):
            with manifest.open("w",newline="") as f:
                w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerow(result)
        print("Exact match",result,flush=True)

if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("region");p.add_argument("module");p.add_argument("address",type=lambda s:int(s,16))
    args=p.parse_args();main(args.region,args.module,args.address)
