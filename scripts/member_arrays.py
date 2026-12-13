"""Recover separately typed callback tables and split literal bases in C++ initializers."""
import argparse
import csv
import hashlib
import re
import struct
from concurrent.futures import ThreadPoolExecutor
from itertools import islice
from member_initializers import pairs,merge_pages,render
from m2c_listings import FUNCTION
from modules import ROOT,modules
from sdk_matches import COLUMNS
from verify import address_functions,compile_c,match_rows,resolve_at

SYMBOL=re.compile(r"\btarget_[0-9a-f]{8}\b")

def score(code,want):
    if code is None:
        return -1
    if code==want:
        return 1.0
    w=memoryview(want).cast("I")
    v=memoryview(code).cast("I")
    # Every correctly located word matters, including common stores and shifts.
    eq=sum(a==b for a,b in zip(w,v))
    prefix=next((i for i,(a,b) in enumerate(zip(w,v)) if a!=b),min(len(v),len(w)))
    return (eq+0.08*prefix)/(max(len(w),len(v))*1.08)

def worker(task):
    region,module,sym,a,size,records,want,work,out=task
    ident=f"{module}_{a:08x}_{region}_member_arrays"
    path=work/f"mw_calls_{ident}_arm.cpp"
    tables=[records]
    joined=merge_pages(records)
    if joined!=records:
        tables.insert(0,joined)
    seen=set()
    beam=[]
    recovered=None
    def batch(items):
        nonlocal beam,recovered
        # Namespace types and uniquely label the external symbols of each trial
        # so the compiler can compile a translation unit containing several views.
        for i in range(0,len(items),28):
            active=[]
            code=[]
            for state in items[i:i+28]:
                table,order,kind,layouts=state
                txt=render(tables[table],ident,order,kind,dict(layouts))
                if not txt:
                    continue
                digest=hashlib.blake2s(txt.encode()).digest()
                if digest in seen:
                    continue
                seen.add(digest)
                j=len(active)
                name=ident+"_trial"+str(j)
                unique=SYMBOL.sub(lambda m:m[0]+f"_a{j+1}",txt.replace(ident+"(",name+"(",1))
                code.append(f"namespace trial_{j} {{\n"+unique+"}\n")
                active.append((name,txt,state))
            if not active:
                continue
            path.write_text("\n".join(code))
            obj=compile_c(path,"arm",path.with_suffix(".o"),quiet=True)
            funcs=address_functions(obj)
            for name,txt,state in active:
                if name not in funcs:
                    continue
                rank=score(resolve_at(funcs[name],a),want)
                if rank==1:
                    path.write_text(txt)
                    obj=compile_c(path,"arm",path.with_suffix(".o"),quiet=True)
                    fresh=address_functions(obj).get(ident)
                    if fresh and resolve_at(fresh,a)==want:
                        (out/path.name).write_text(txt)
                        recovered=(region,module,sym,hex(a),"arm",size,ident)
                        return
                beam.append((rank,state))
            beam.sort(key=lambda x:-x[0])
            beam=beam[:8]
    items=[(i,order,kind,()) for i in range(len(tables))
           for order in ("stack_layout","stack_loads","stack_stores","layout","loads","stores")
           for kind in ("cast","array","array_const","entry","struct","struct_const")]
    batch(items)
    for stage in range(4):
        if recovered or not beam:
            break
        last=beam[0][0]
        next_states=[]
        for _,(i,order,kind,layout) in beam[:4]:
            loc=dict(layout)
            dest={r[0] for r in tables[i]}
            src={r[2] for r in tables[i]}
            for name in sorted(dest|src):
                options=("cast","array","struct","entry") if name in dest else ("cast","array","array_const","struct","struct_const")
                for variant in options:
                    if loc.get(name,kind)==variant:
                        continue
                    updated=loc|{name:variant}
                    next_states.append((i,order,kind,tuple(sorted(updated.items()))))
        batch(next_states)
        if not recovered and (not beam or beam[0][0]<=last):
            break
    best=beam[0][0] if beam else 0
    if not recovered and beam:
        _,(i,order,kind,lo)=beam[0]
        (work/(ident+"_best.cpp")).write_text(render(tables[i],ident,order,kind,dict(lo)))
    return recovered,round(best,4),len(seen),module,size

def main():
    p=argparse.ArgumentParser()
    p.add_argument("region")
    p.add_argument("--module")
    p.add_argument("--jobs",type=int,default=3)
    args=p.parse_args()
    region=args.region
    mods={m.name:m for m in modules(region)}
    work=ROOT/"build/member-arrays"/region
    out=ROOT/"src/member_arrays"/region
    for d in (work,out):d.mkdir(parents=True,exist_ok=True)
    manifest=ROOT/"data/matches"/f"member_arrays_{region}_matches.tsv"
    claimed={(r["region"],r["module"],int(r["address"],16)) for r in match_rows()}
    tasks=[]
    for f in sorted((ROOT/"build/m2c"/region).glob("*.s")):
        mod=mods[f.stem.split("-")[0]]
        if args.module and args.module!=mod.name:
            continue
        symbols={n:(a,size) for n,_,size,a in mod.symbols}
        for fn in FUNCTION.finditer(f.read_text()):
            sym=fn[1]
            if not sym.startswith("__sinit_"):
                continue
            a,size=symbols[sym]
            if (region,mod.name,a) in claimed:continue
            records=pairs(fn[0])
            if records and any(r[4] for r in records):
                tasks.append((region,mod.name,sym,a,size,records,mod.data[a-mod.base:a-mod.base+size],work,out))
    tasks.sort(key=lambda t:(t[1]!="ov010",-t[4]))
    rows=[]
    if manifest.exists():
        with manifest.open() as f:rows=list(csv.reader(f,delimiter="\t"))[1:]
    with ThreadPoolExecutor(args.jobs) as pool:
        for row,rank,tried,mod,size in pool.map(worker,tasks):
            if row:
                rows.append(row)
                with manifest.with_suffix(".tmp").open("w",newline="") as f:
                    w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerows(rows)
                manifest.with_suffix(".tmp").replace(manifest)
            print(mod,size,"exact" if row else rank,tried,"C++ layouts",flush=True)
if __name__=="__main__":
    main()
