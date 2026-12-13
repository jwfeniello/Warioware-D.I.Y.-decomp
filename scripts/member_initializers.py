"""Recover static C++ pointer-to-member conversions from ARM initializer data flow."""
import argparse
import csv
import re
from collections import Counter,defaultdict
from pathlib import Path

from m2c_listings import FUNCTION
from modules import ROOT, modules
from verify import address_functions, compile_c, match_rows, resolve_at
from sdk_matches import COLUMNS

GPR=r"(?:r(?:1[0-5]|[0-9])|ip|lr|sp)"
LOAD=re.compile(rf"ldr ({GPR}), (\.L_\w+)")
MEM=re.compile(rf"(ldr|str) ({GPR}), \[({GPR})(?:, #(-?0x[\da-f]+|-?\d+))?\]")
ARITH=re.compile(rf"(add|sub) ({GPR}), ({GPR}), #(-?0x[\da-f]+|-?\d+)")
MOVE=re.compile(rf"mov ({GPR}), ({GPR}|#(?:0x[\da-f]+|\d+))")
def pairs(text):
    literals=dict(re.findall(r"^(\.L_\w+): \.word (?:data_(?:ov\d+_)?)([0-9a-f]{8})$",text,re.M))
    regs={}
    stores={}
    scratch={}
    for i,line in enumerate(text.splitlines()[2:]):
        ins=line.strip()
        if ins.startswith(("push ","pop ","arm_func_end ",".L_","sub sp, sp,","add sp, sp,")):
            continue
        load=LOAD.fullmatch(ins)
        mem=MEM.fullmatch(ins)
        arith=ARITH.fullmatch(ins)
        mov=MOVE.fullmatch(ins)
        if load and load[2] in literals:
            regs[load[1]]=("address",literals[load[2]],0,0,i)
        elif mov:
            value=regs.get(mov[2])
            if mov[2].startswith("#"):
                value=("integer","",0,int(mov[2][1:],0),i)
            regs[mov[1]]=value
        elif mem:
            op,reg,base,off=mem.groups()
            off=int(off or "0",0)
            origin=regs.get(base)
            if base=="sp":
                if op=="str":
                    scratch[off]=regs.get(reg)
                else:
                    regs[reg]=scratch.get(off)
            elif origin and origin[0]=="address":
                pos=origin[2]+off
                if op=="ldr":
                    regs[reg]=("value",origin[1],pos,0,i)
                elif regs.get(reg):
                    key=origin[1],pos
                    if key in stores:
                        return
                    stores[key]=(regs[reg],i)
                else:
                    return
            else:
                return
        elif arith:
            op,dst,src,off=arith.groups()
            old=regs.get(src)
            if not old:
                return
            delta=int(off,0)*(1 if op=="add" else -1)
            kind,base,disp,value,at=old
            regs[dst]=(kind,base,disp+delta if kind=="address" else disp,value if kind=="address" else value+delta,at)
        else:
            return
    records=[]
    used=set()
    for (base,off),(first,at) in stores.items():
        if (base,off) in used:
            continue
        if (base,off+4) not in stores:
            continue
        second,at2=stores[base,off+4]
        if first[0]=="value" and second[0]=="value" and first[1]==second[1] and first[2]+4==second[2] and first[3]==0 and second[3]%2==0:
            slot=next((k for k,v in scratch.items() if v==first and scratch.get(k+4)==second),None)
            records.append((base,off,first[1],first[2],second[3],first[4],at,slot))
            used.update([(base,off),(base,off+4)])
    if records and len(used)==len(stores):
        return records

def ordered(records,order):
    if order=="loads":
        records=sorted(records,key=lambda x:x[5])
    elif order=="stores":
        records=sorted(records,key=lambda x:x[6])
    elif order=="layout":
        group={k:i for i,k in enumerate(dict.fromkeys(r[0] for r in sorted(records,key=lambda x:x[6])))}
        records=sorted(records,key=lambda x:(group[x[0]],x[1]))
    elif order.startswith("stack"):
        base=ordered(records,order[6:])
        slots=iter(sorted((r for r in base if r[7] is not None),key=lambda r:-r[7]))
        records=[next(slots) if r[7] is not None else r for r in base]
    return records

def merge_pages(records):
    # CodeWarrior addresses a large static array using separate literal words
    # at 4 KiB intervals. Those symbols are interior addresses of one object.
    maps=[]
    for field in (0,2):
        addresses={int(r[field],16) for r in records}
        origins={}
        for addr in sorted(addresses):
            origins[addr]=origins.get(addr-0x1000,addr)
        maps.append(origins)
    changed=[]
    for dst,off,src,at,*meta in records:
        d,s=int(dst,16),int(src,16)
        d0,s0=maps[0][d],maps[1][s]
        changed.append((f"{d0:08x}",off+d-d0,f"{s0:08x}",at+s-s0,*meta))
    return changed

def render(records,fn,order,form,layouts=None):
    records=ordered(records,order)
    adjust={r[4] for r in records if r[4]}
    if len(adjust)!=1:
        return
    delta=next(iter(adjust))
    if abs(delta)>1<<18 or any(r[1]%4 or r[3]%4 for r in records):
        return
    code=["struct FirstBase { char padding[%d]; };"%(abs(delta)//2),
          "struct CallbackBase { int state; };",
          "struct CallbackOwner : FirstBase, CallbackBase { int state; };",
          "typedef void (CallbackOwner::*OwnerMethod)();",
          "typedef void (CallbackBase::*BaseMethod)();"]
    srct,dstt=("OwnerMethod","BaseMethod") if delta<0 else ("BaseMethod","OwnerMethod")
    src_types=defaultdict(set)
    for dst,off,src,at,adj,*_ in records:
        src_types[src].add(srct if adj else dstt)
    names={r[0] for r in records}|set(src_types)
    symbols=defaultdict(dict)
    for dst,off,src,at,adj,*_ in records:
        symbols[dst][off]=dstt
        symbols[src][at]=srct if adj else dstt
    refs={}
    for name in sorted(names):
        layout=layouts.get(name,form) if layouts else form
        fields=symbols[name]
        types=set(fields.values())
        const="const " if layout.endswith("_const") and name in src_types else ""
        if layout.startswith("array") and len(types)==1 and all(off%8==0 for off in fields):
            typ=next(iter(types))
            code.append(f'extern "C" {const}{typ} target_{name}[];')
            refs.update({(name,off):f"target_{name}[{off//8}]" for off in fields})
        elif layout.startswith(("array","struct","entry")):
            if layout.startswith("entry") and name not in src_types and all(off%64==24 for off in fields):
                code.append(f'struct Entry_{name} {{ char reserved[24]; {dstt} callback; char tail[32]; }};')
                code.append(f'extern "C" Entry_{name} target_{name}[];')
                refs.update({(name,off):f"target_{name}[{off//64}].callback" for off in fields})
                continue
            layout=[]
            cursor=0
            for off,typ in sorted(fields.items()):
                if off<cursor or off%4:
                    return
                if off>cursor:
                    layout.append(f"char reserved_{cursor:x}[{off-cursor}];")
                layout.append(f"{typ} method_{off:x};")
                refs[name,off]=f"target_{name}.method_{off:x}"
                cursor=off+8
            code.append(f'struct Table_{name} {{ '+" ".join(layout)+" };")
            code.append(f'extern "C" {const}Table_{name} target_{name};')
        else:
            code.append(f'extern "C" unsigned char target_{name}[];')
    if form=="inline":
        code.extend([f"static inline {dstt} convert_method({srct} method) {{ return static_cast<{dstt}>(method); }}"])
    code.append(f'extern "C" void {fn}() {{')
    for dst,off,src,at,adj,*_ in records:
        ty=srct if adj else dstt
        lhs=refs.get((dst,off),f"*reinterpret_cast<{dstt} *>(target_{dst} + {off:#x})")
        rhs=refs.get((src,at),f"*reinterpret_cast<const {ty} *>(target_{src} + {at:#x})")
        if adj:
            rhs=f"convert_method({rhs})" if form=="inline" else f"static_cast<{dstt}>({rhs})"
        code.append(f"    {lhs} = {rhs};")
    return "\n".join(code+["}",""])

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument("region")
    args=parser.parse_args()
    region=args.region
    mods={m.name:m for m in modules(region)}
    known={(r["region"],r["module"],int(r["address"],16)) for r in match_rows()}
    manifest=ROOT/"data/matches"/f"member_init_{region}_matches.tsv"
    rows=[]
    if manifest.is_file():
        with manifest.open() as f:
            rows=list(csv.reader(f,delimiter="\t"))[1:]
    root=ROOT/"build/member-initializers"/region
    out=ROOT/"src/member_initializers"/region
    for directory in (root,out):
        directory.mkdir(exist_ok=True,parents=True)
    for listing in sorted((ROOT/"build/m2c"/region).glob("*.s")):
        mod=mods[listing.stem.split("-")[0]]
        symbols={n:(a,mode,size) for n,mode,size,a in mod.symbols}
        for m in FUNCTION.finditer(listing.read_text()):
            n=m[1]
            addr,mode,size=symbols[n]
            if not n.startswith("__sinit_") or (region,mod.name,addr) in known:
                continue
            records=pairs(m[0])
            if not records:
                continue
            ident=f"{mod.name}_{addr:08x}_{region}_member_init"
            bestscore=0
            wanted=mod.data[addr-mod.base:addr-mod.base+size]
            forms=set()
            for order in ("stack_layout","stack_loads","stack_stores","layout","loads","stores"):
                for form in ("array","array_const","struct","entry","struct_const","cast","inline"):
                    source=render(records,ident,order,form)
                    if not source or source in forms:
                        continue
                    forms.add(source)
                    path=root/f"mw_calls_{ident}_{order}_{form}_arm.cpp"
                    path.write_text(source)
                    obj=compile_c(path,mode,path.with_suffix(".o"),quiet=True)
                    func=address_functions(obj)[ident]
                    real=resolve_at(func,addr)
                    if real==wanted:
                        (out/path.name).write_text(source)
                        rows.append((region,mod.name,n,hex(addr),mode,size,ident))
                        break
                    from refine_matches import distance
                    sc=1-distance(real,wanted,mode)
                    if sc>=bestscore:
                        bestscore=sc
                        best=(order,form,len(real) if real else 0)
                else:
                    continue
                break
            print(n,size,len(records),"member conversions",("exact" if rows and rows[-1][-1]==ident else (round(bestscore,4),best if forms else "unsupported")),flush=True)
    with manifest.with_suffix(".tmp").open("w",newline="") as f:
        w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerows(rows)
    manifest.with_suffix(".tmp").replace(manifest)

if __name__=="__main__":
    main()
