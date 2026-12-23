"""Reconstruct CodeWarrior's implicit initializers for WarioWare event tables."""
import argparse
import csv
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from functools import lru_cache
import re
import struct
from elftools.elf.elffile import ELFFile
from member_initializers import pairs,merge_pages
from m2c_listings import FUNCTION
from modules import ROOT,modules
from runtime_calls import HELPERS
from sdk_matches import COLUMNS,other_claims
from verify import address_functions,compile_c,resolve_at

def initializer_name(path):
    m=re.search(r"((?:main|ov\d+)_[a-f0-9]{8}_(?:usa|eur)_(?:(?:flat|forms|qual|build)_)?globalinit)_arm$",path.stem)
    return m[1] if m else None

def constant_offsets(obj):
    symbols={}
    with obj.open("rb") as f:
        elf=ELFFile(f)
        for sym in elf.get_section_by_name(".symtab").iter_symbols():
            m=re.fullmatch(r"callback_([a-f0-9]{8})",sym.name)
            if m and isinstance(sym["st_shndx"],int):
                symbols[int(m[1],16)]=(elf.get_section(sym["st_shndx"]).name,sym["st_value"])
    return symbols

def compiled_initializer(obj):
    bases=defaultdict(set)
    for original,(section,off) in constant_offsets(obj).items():bases[section].add(original-off)
    found=[v for k,v in address_functions(obj).items() if k.startswith("__sinit_")]
    if len(found)!=1:return None
    data,relocs=found[0];fixed=[]
    for off,kind,symbol,addend in relocs:
        if symbol.startswith(".wwdata."):symbol="target_"+symbol[8:]
        elif symbol in bases and len(bases[symbol])==1:symbol=f"target_{next(iter(bases[symbol])):08x}"
        elif symbol.startswith("callback_"):symbol="target_"+symbol[9:]
        elif symbol=="__ptmf_null":symbol=f"target_{HELPERS[symbol]['_eur_' in obj.name]:08x}"
        if not re.fullmatch(r"target_[a-f0-9]{8}",symbol):return None
        fixed.append((off,kind,symbol,addend))
    return data,fixed

@lru_cache(maxsize=2)
def regional_modules(region):
    return {m.name:m for m in modules(region)}

def verify_table_data(obj,impl):
    mod,_,region,*_=impl.split("_")
    part=regional_modules(region)[mod]
    with obj.open("rb") as stream:
        elf=ELFFile(stream);symtab=elf.get_section_by_name(".symtab")
        pools={}
        for sym in symtab.iter_symbols():
            cb=re.fullmatch(r"callback_([a-f0-9]{8})",sym.name)
            if cb and isinstance(sym["st_shndx"],int):
                pools.setdefault(sym["st_shndx"],set()).add(int(cb[1],16)-sym["st_value"])
        for i,section in enumerate(elf.iter_sections()):
            if section.name.startswith(".wwdata."):pools[i]={int(section.name[8:],16)}
        for i,starts in pools.items():
            if len(starts)!=1:return False
            start=next(iter(starts))-part.base
            data=bytearray(elf.get_section(i).data())
            for reloc in elf.iter_sections():
                if reloc["sh_info"]!=i or reloc["sh_type"] not in ("SHT_REL","SHT_RELA"):continue
                for r in reloc.iter_relocations():
                    sym=symtab.get_symbol(r["r_info_sym"])
                    fn=re.search(r"method_([0-9a-f]{8})",sym.name)
                    if not fn or r["r_info_type"]!=2:return False
                    off=r["r_offset"];add=r.entry.get("r_addend",struct.unpack_from("<I",data,off)[0])
                    struct.pack_into("<I",data,off,int(fn[1],16)+add)
            if start<0 or part.data[start:start+len(data)]!=data:return False
    return True

def render(mod,records,ordering,layout,keep,sequence=None):
    delta={r[4] for r in records if r[4]}
    if delta and delta!={-112}:return None
    groups=defaultdict(dict);sources=defaultdict(dict);externs={}
    methods=defaultdict(set)
    for dst,off,src,k,adj,*_ in records:
        addr=int(src,16)+k;base=int(dst,16)
        if off%64 not in (24,32,40,48,56):return None
        groups[base][off]=addr
        typ="Owner" if adj else "Base"
        if not mod.base<=addr<=mod.base+len(mod.data)-8:
            externs[addr]=typ;continue
        sources[int(src,16)][k]=typ
    decls={};deftypes={}
    for base,table in sorted(sources.items()):
        if max(table)>0x5000:return None
        for k in range(0,max(table)+1,8):
            addr=base+k
            if addr in decls:continue
            typ=table.get(k,"Owner")
            target,adjust=struct.unpack_from("<II",mod.data,addr-mod.base)
            if k in table and (adjust or not 0x01000000<=target<0x03000000):return None
            if not adjust and 0x01000000<=target<0x03000000:
                methods[typ].add(target)
                decl=f"static const {typ}Method callback_{addr:08x} = &{typ}::method_{target:08x};"
            else:
                decl=f"static const unsigned callback_{addr:08x}[2] = {{0x{target:x}u, 0x{adjust:x}u}};"
            decls[addr]=decl;deftypes[addr]=typ
    def member_decls(typ):
        return " ".join(f"void method_{addr:08x}();" for addr in sorted(methods[typ]))
    lines=["struct FirstBase { char reserved[56]; };",
           "struct Base { int state; "+member_decls("Base")+" };",
           "struct Owner : FirstBase, Base { int state; "+member_decls("Owner")+" };",
           "typedef void (Base::*BaseMethod)();","typedef void (Owner::*OwnerMethod)();"]
    if keep:lines.append("#pragma force_active on")
    for addr in sequence or sorted(decls):lines.append(decls[addr])
    if keep:lines.append("#pragma force_active reset")
    for addr,typ in externs.items():lines.append(f'extern "C" {typ}Method target_{addr:08x};')
    tables=list(groups)
    if ordering=="memory":tables.sort()
    if ordering=="reverse":tables.sort(reverse=True)
    if ordering=="stack":
        tables.sort(key=lambda base:-max((r[7] or 0) for r in records if int(r[0],16)==base))
    used_types=set()
    if layout=="entries":
        return render_entries(mod,records,lines,decls,deftypes,externs,tables)
    for base in tables:
        fields=groups[base]
        span=(max(fields)//64+1)*64 if layout=="table" else 64
        slots=tuple(sorted({off%span for off in fields}))
        typename="Event_"+"_".join(str(i) for i in slots)
        if layout in ("distinct","table"):typename=f"Event_{base:08x}"
        segs=[];cursor=0
        for slot in slots:
            if slot>cursor:segs.append((cursor,slot-cursor,False))
            segs.append((slot,8,True));cursor=slot+8
        if cursor<span:segs.append((cursor,span-cursor,False))
        if typename not in used_types:
            used_types.add(typename)
            lines.append("struct "+typename+" {")
            for off,length,cb in segs:
                lines.append(f"    BaseMethod action_{off};" if cb else f"    unsigned fields_{off}[{length//4}];")
            lines.append("};")
        lines.extend([f'#pragma define_section TABLE_{base:08x} ".wwdata.{base:08x}" abs32 RW',
                      f"#pragma section TABLE_{base:08x} begin",
                      f'extern "C" {{ const {typename} target_{base:08x}[] = {{'])
        for i in range(max(fields)//span+1):
            entry=[]
            for j,length,cb in segs:
                off=i*span+j;pos=base+off-mod.base
                if pos<0 or pos+length>len(mod.data):return None
                if not cb:
                    vals=struct.unpack_from("<"+"I"*(length//4),mod.data,pos)
                    entry.append("{"+", ".join(f"0x{v:x}u" for v in vals)+"}")
                elif off in fields:
                    addr=fields[off];name=("target_" if addr in externs else "callback_")+f"{addr:08x}"
                    entry.append(f"static_cast<BaseMethod>({name})" if (externs|deftypes)[addr]=="Owner" else name)
                else:
                    # An unconverted direct member may already be initialized in the data.
                    target,adj=struct.unpack_from("<II",mod.data,pos)
                    if target or adj:return None
                    entry.append("0")
            lines.append("    {"+", ".join(entry)+"},")
        lines.extend(["}; }",f"#pragma section TABLE_{base:08x} end"])
    return "\n".join(lines)+"\n",sorted(decls)

def render_entries(mod,records,lines,decls,deftypes,externs,tables):
    by_table=defaultdict(dict)
    for base,off,src,k,*_ in records:by_table[int(base,16)][off]=int(src,16)+k
    types=set()
    for base in tables:
        fields=by_table[base]
        lines.append(f'#pragma define_section DATA_{base:x} ".wwdata.{base:08x}" abs32 RW')
        for record in range(max(fields)//64+1):
            start=record*64;slots=[i for i in (24,32,40,48,56) if start+i in fields]
            name="Event"+"".join("_"+str(n) for n in slots)
            layout=[];values=[];cursor=0
            for i in [*slots,64]:
                if i>cursor:
                    layout.append(f"unsigned data_{cursor}[{(i-cursor)//4}];")
                    pos=base+start+cursor-mod.base
                    if pos<0 or pos+i-cursor>len(mod.data):return None
                    words=struct.unpack_from("<"+"I"*((i-cursor)//4),mod.data,pos)
                    values.append("{"+", ".join(hex(n)+"u" for n in words)+"}")
                if i==64:break
                layout.append(f"BaseMethod action_{i};")
                addr=fields[start+i];identifier=("target_" if addr in externs else "callback_")+f"{addr:08x}"
                values.append(f"static_cast<BaseMethod>({identifier})" if (externs|deftypes)[addr]=="Owner" else identifier)
                cursor=i+8
            if name not in types:lines.append(f"struct {name} {{ "+" ".join(layout)+" };");types.add(name)
            lines.extend([f"#pragma section DATA_{base:x} begin",
                          'extern "C" { const '+name+f" target_{base+start:08x} = {{"+", ".join(values)+"}; }",
                          f"#pragma section DATA_{base:x} end"])
    return "\n".join(lines)+"\n",sorted(decls)

def expression_form(text,form):
    if isinstance(form,int):return next(v for i,v in enumerate(qualified_tables(text)) if i==form)
    if form=="direct":return text
    point="typedef void (Owner::*OwnerMethod)();"
    if form in ("by_value","by_reference","temporary"):
        param="const OwnerMethod &method" if form=="by_reference" else "OwnerMethod method"
        body="BaseMethod result=static_cast<BaseMethod>(method); return result;" if form=="temporary" else "return static_cast<BaseMethod>(method);"
        text=re.sub(r"static_cast<BaseMethod>\((callback_\w+)\)",r"convert(\1)",text)
        return text.replace(point,point+f"\nstatic inline BaseMethod convert({param}) {{ {body} }}")
    if form=="aggregate":
        text=re.sub(r"(BaseMethod) (action_\d+);",r"Action \2;",text)
        text=re.sub(r"(static_cast<BaseMethod>\(callback_\w+\))",r"{\1}",text)
        return text.replace(point,point+"\nstruct Action { BaseMethod method; };")
    if form=="constructor":
        text=re.sub(r"BaseMethod (action_\d+);",r"Action \1;",text)
        text=re.sub(r"static_cast<BaseMethod>\((callback_\w+)\)",r"Action(\1)",text)
        return text.replace(point,point+"\nstruct Action { BaseMethod method; Action(OwnerMethod m):method(static_cast<BaseMethod>(m)){} Action(BaseMethod m):method(m){} };")
    return text

def qualified_tables(source):
    """Try the writable/const distinction independently for each event table."""
    pattern=re.compile(r'extern "C" \{ const Event_([0-9a-f]+) target_')
    names=pattern.findall(source)
    masks=range(1<<len(names)) if len(names)<=6 else [0,*[1<<i for i in range(len(names))],(1<<len(names))-1]
    for mask in masks:
        editable={n for i,n in enumerate(names) if mask & (1<<i)}
        yield pattern.sub(lambda m:m[0].replace(" const "," ") if m[1] in editable else m[0],source)

def recover(task):
    region,mod,sym,a,size,raw,flat,forms,qual,toolchains=task
    impl=f"{mod.name}_{a:08x}_{region}_"+("build_" if toolchains else "qual_" if qual else "forms_" if forms else "flat_" if flat else "")+"globalinit"
    dest=ROOT/"src/static_tables"/region;work=ROOT/"build/static-tables"/region
    dest.mkdir(parents=True,exist_ok=True);work.mkdir(parents=True,exist_ok=True)
    want=mod.data[a-mod.base:a-mod.base+size];best=(-1,0);seen=set()
    for records in [merge_pages(raw),raw]:
        for order in ("stores","stack","memory","reverse"):
            for layout in (("entries","table") if forms else ("table",) if flat or qual or toolchains else ("shared","distinct")):
                for keep in ((True,) if forms or qual or toolchains else (True,False)):
                    ans=render(mod,records,order,layout,keep)
                    if not ans:continue
                    source,sorted_symbols=ans
                    variants=[("",f) for f in ("direct","by_value","by_reference","temporary","aggregate","constructor")] if forms else [(t,"direct") for t in ("","size_","sp1p5_")]
                    if toolchains:
                        variants=[(version+opt,"direct") for version in ("","cw12_","dsi12_","sp1p5_") for opt in ("","o2p_","o3p_","size_")]
                        variants.extend(("backend_"+setting+"_","direct") for setting in ("arm9","arm7","lifetimes","copyprop","common","unusedstores","strength","nointer"))
                    if qual:variants=[("",i) for i,_ in enumerate(qualified_tables(source))]
                    for tag,form in variants:
                        path=work/f"mw_calls_static_{tag}{impl}_arm.cpp"
                        initial=expression_form(source,form)
                        for attempt in range(2):
                            key=(tag,initial)
                            if key in seen:break
                            seen.add(key);path.write_text(initial)
                            try:obj=compile_c(path,"arm",path.with_suffix(".o"),True)
                            except Exception:break
                            outcome=compiled_initializer(obj);code=resolve_at(outcome,a) if outcome else None
                            if code==want and verify_table_data(obj,impl):
                                (dest/path.name).write_text(initial)
                                return (region,mod.name,sym,hex(a),"arm",size,impl),best
                            if code:
                                eq=sum(code[i:i+4]==want[i:i+4] for i in range(0,min(len(code),size),4))
                                best=max(best,(eq*4,size))
                            if attempt:break
                            offsets=constant_offsets(obj)
                            if set(offsets)!=set(sorted_symbols) or len({s for s,o in offsets.values()})!=1:break
                            emitted=sorted(sorted_symbols,key=lambda k:offsets[k][1])
                            if emitted==sorted_symbols:break
                            perm=dict(zip(emitted,sorted_symbols))
                            sequence=[perm[n] for n in sorted_symbols]
                            initial=expression_form(render(mod,records,order,layout,keep,sequence)[0],form)
    return None,best

def main():
    p=argparse.ArgumentParser();p.add_argument("region",choices=("usa","eur"));p.add_argument("--jobs",type=int,default=3)
    p.add_argument("--only",nargs="+");p.add_argument("--flat",action="store_true");p.add_argument("--forms",action="store_true");p.add_argument("--qualifiers",action="store_true");p.add_argument("--toolchains",action="store_true");args=p.parse_args();region=args.region
    manifest=ROOT/"data/matches"/("static_tables_"+("build_" if args.toolchains else "qual_" if args.qualifiers else "forms_" if args.forms else "flat_" if args.flat else "")+region+"_matches.tsv");known=other_claims("");tasks=[]
    mods={m.name:m for m in modules(region)}
    for file in sorted((ROOT/"build/m2c"/region).glob("*.s")):
        mod=mods[file.stem.split("-")[0]]
        if args.only and mod.name not in args.only:continue
        syms={n:(a,size) for n,mode,size,a in mod.symbols}
        for m in FUNCTION.finditer(file.read_text()):
            if not m[1].startswith("__sinit") or m[1] not in syms:continue
            a,size=syms[m[1]]
            if (region,mod.name,a) in known:continue
            rec=pairs(m[0])
            if rec:tasks.append((region,mod,m[1],a,size,rec,args.flat,args.forms,args.qualifiers,args.toolchains))
    rows=[]
    if manifest.is_file():
        with manifest.open() as f:rows=list(csv.reader(f,delimiter="\t"))[1:]
    tasks.sort(key=lambda t:len(t[5]))
    with ThreadPoolExecutor(args.jobs) as pool:
        for task,(row,best) in zip(tasks,pool.map(recover,tasks)):
            if row and (region,row[1],int(row[3],16)) not in other_claims(manifest.name):
                rows.append(row)
                with manifest.with_suffix(".tmp").open("w",newline="") as f:
                    w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerows(rows)
                manifest.with_suffix(".tmp").replace(manifest)
            print(task[2],task[4],"exact" if row else best,flush=True)
if __name__=="__main__":main()
