"""Identify and verify compiled DS library functions using DSD's symbol relocations."""
import argparse
import csv
import hashlib
import json
import re
import subprocess
import tempfile
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from functools import lru_cache
from pathlib import Path
from modules import ROOT, modules
from sdk_objects import SDKROOT, build, prepare
from verify import address_functions, resolve_at

COLUMNS=("region","module","symbol","address","mode","size","implementation")
REF=re.compile(r"from:(0x\w+) kind:(\w+) to:(0x\w+)")

@lru_cache(None)
def references(region,module):
    folder=ROOT/"config"/region/"arm9"
    if module.startswith("ov"):
        folder=folder/"overlays"/module
    elif module!="main":
        folder=folder/module
    return {int(src,16):(kind,int(dest,16)) for src,kind,dest in REF.findall((folder/"relocs.txt").read_text())}

def bind(obj,addr,refs):
    data,relocs=obj
    renamed=[]
    bindings={}
    for off,kind,name,addend in relocs:
        ref=refs.get(addr+off)
        if not ref or not name:
            return
        jump,target=ref
        if kind==2 and jump=="load":
            base=target-addend
        elif kind==1 and jump in ("arm_call","arm_call_thumb","arm_branch"):
            base=(target | (jump=="arm_call_thumb"))-addend-8
        elif kind==10 and jump in ("thumb_call","thumb_call_arm"):
            base=(target | (jump=="thumb_call"))-addend-4
        else:
            return
        if not 0<=base<=0xffffffff or bindings.setdefault(name,base)!=base:
            return
        renamed.append((off,kind,f"target_{base:08x}",addend))
    return (data,renamed),bindings

@lru_cache(None)
def c_definitions(path):
    return definitions_in_text(path.read_text(errors="replace"))

@lru_cache(maxsize=100)
def expanded_definitions(path,mode,version):
    args,env,unit=build(path,mode,version,compile_inputs=True)
    with tempfile.TemporaryDirectory(dir=SDKROOT) as folder:
        out=Path(folder)/"preprocessed.i"
        result=subprocess.run([*args,"-E","-o",out,unit],env=env,capture_output=True)
        if result.returncode or not out.is_file():return {}
        source=re.sub(r"(?m)^#line[^\n]*","",out.read_text(errors="replace"))
        return definitions_in_text(source)

def definitions_in_text(source):
    source=re.sub(r"/\*.*?\*/|//[^\n]*","",source,flags=re.S)
    definitions={}
    assembly_definitions=set()
    inline={}
    bodies={}
    asm=re.compile(r"\b(?:asm|__asm|__asm__)\b")
    inlined_asm={m[1] for m in re.finditer(r"(?m)^\s*#define\s+(\w+)[^\n]*\b(?:asm|__asm|__asm__)\b",source.replace("\\\n"," "))}
    for m in re.finditer(r"(?m)^[ \t]*([A-Za-z_][\w *\t]*?(?:\r?\n[ \t]*)?)\b(\w+)\s*\([^{};]*\)\s*\{",source):
        prefix,symbol=m.group(1,2)
        if not prefix.strip() or re.search(r"\b(if|while|switch|for)\b",prefix):
            continue
        depth=1
        for bracket in re.finditer("[{}]",source[m.end():]):
            depth+=1 if bracket[0]=="{" else -1
            if not depth:
                body=source[m.end():m.end()+bracket.start()]
                bodies[symbol]=body
                if re.search(r"\b(?:inline|__inline|__inline__)\b",prefix):
                    inline[symbol]=body
                    if asm.search(prefix) or asm.search(body):
                        inlined_asm.add(symbol)
                if asm.search(prefix) or asm.search(body):
                    assembly_definitions.add(symbol)
                else:
                    definitions[symbol]=source.count("\n",0,m.start())+1
                break
    if inlined_asm:
        def uses_asm(text):
            return any(name in inlined_asm for name in re.findall(r"\b(\w+)\s*\(",text))
        while True:
            extra={name for name,body in inline.items() if uses_asm(body)}-inlined_asm
            if not extra:break
            inlined_asm.update(extra)
        definitions={name:line for name,line in definitions.items() if not uses_asm(bodies[name])}
    # A portable fallback and an assembly definition can share a symbol.
    return {name:line for name,line in definitions.items() if name not in assembly_definitions}

def other_claims(exclude="sdk_matches.tsv"):
    known=set()
    for p in (ROOT / "data/matches").glob("*_matches.tsv"):
        if p.name==exclude:
            continue
        with p.open() as f:
            known.update((r["region"],r["module"],int(r["address"],16)) for r in csv.DictReader(f,delimiter="\t"))
    return known

def target_sets(exclude="sdk_matches.tsv"):
    known=other_claims(exclude)
    targets=defaultdict(list)
    for region in ("usa","eur"):
        for m in modules(region):
            for n,mode,size,addr in m.symbols:
                off=addr-m.base
                targets[mode,size].append((region,m.name,n,addr,m.data[off:off+size]))
    return known,targets

def named_callees():
    """Locate SDK callees through relocations in already verified callers."""
    result=defaultdict(set)
    bounds={region:{(m.name,a) for m in modules(region) for _,_,_,a in m.symbols}
            for region in ("usa","eur")}
    for tag in ("sdk","gamespy"):
        path=ROOT/"data"/f"{tag}_sources.json"
        if not path.exists():
            continue
        for ident,record in json.loads(path.read_text()).items():
            module,_,region,*_=ident.split("_")
            for name,address in record["bindings"].items():
                if not re.fullmatch(r"[A-Za-z_]\w*",name):
                    continue
                for part in dict.fromkeys((module,"main","itcm","dtcm")):
                    if (part,address&~1) in bounds[region]:
                        result[region,part,address&~1].add(name)
                        break
    return result

@lru_cache(maxsize=20)
def compiled_unit(path):
    return address_functions(path)

@lru_cache(maxsize=48)
def object_strings(path):
    from elftools.elf.elffile import ELFFile
    literals={}
    with path.open("rb") as stream:
        elf=ELFFile(stream)
        for sym in elf.get_section_by_name(".symtab").iter_symbols():
            idx=sym["st_shndx"]
            if not isinstance(idx,int) or not sym.name.startswith("@"):continue
            section=elf.get_section(idx)
            if section["sh_type"]!="SHT_PROGBITS" or section["sh_flags"]&4:continue
            start=sym["st_value"];data=section.data()
            end=data.find(b"\0",start,min(len(data),start+512))
            if end-start>=5 and all(32<=x<=126 or x in (9,10,13) for x in data[start:end]):
                literals[sym.name]=data[start:end+1]
    return literals

@lru_cache(maxsize=2)
def regions_for_strings(region):
    return {m.name:m for m in modules(region)}

def matching_literals(path,region,entry):
    mod,_,_,bindings=entry
    parts=regions_for_strings(region)
    visible=[parts[n] for n in dict.fromkeys((mod,"main","itcm","dtcm"))]
    used=[(value,bindings[name]) for name,value in object_strings(path).items() if name in bindings]
    if not used:return False
    for value,addr in used:
        if not any(m.base<=addr and addr+len(value)<=m.base+len(m.data)
                   and m.data[addr-m.base:addr-m.base+len(value)]==value for m in visible):return False
    return True

def identical_aliases(matches):
    """Preserve all candidate names when a single release TU emits identical implementations."""
    names={info["function"] for _,info in matches}
    units=defaultdict(dict)
    for row,info in matches:
        key=info["source"],info["mode"],info["version"]
        units[key][info["function"]]=row,info
    for (path,mode,version),entries in sorted(units.items()):
        if entries.keys()!=names:continue
        rel=(ROOT/path).relative_to(ROOT/"tools")
        symbols=compiled_unit(SDKROOT/version.replace("/","_")/mode/rel.with_suffix(".o"))
        group=sorted(entries)
        first=symbols[group[0]]
        # Equality includes every relocation's offset, type, original symbol and addend.
        if all(symbols[name]==first for name in group[1:]):
            row,info=entries[group[0]]
            return row,dict(info,equivalent_functions=group)

def discover(library=None,profile=None,provider=None,refresh=False,includes=False):
    tag=library.lower() if library else "sdk"
    manifest=ROOT/"data/matches"/f"{tag}_matches.tsv"
    known,targets=target_sets(manifest.name)
    named_functions=named_callees()
    catalog_path=ROOT/"data"/f"{tag}_sources.json"
    previous=json.loads(catalog_path.read_text()) if catalog_path.exists() else {}
    modules_by_key={(region,m.name):m for region in ("usa","eur") for m in modules(region)} if refresh else {}
    candidates=defaultdict(list)
    retained=[]
    if profile and manifest.exists():
        with manifest.open() as f:
            for r in csv.DictReader(f,delimiter="\t"):
                key=r["region"],r["module"],int(r["address"],16)
                if key not in known:
                    info=previous[r["implementation"]]
                    if not info.get("preprocessed") and info["function"] not in c_definitions(ROOT/info["source"]):
                        continue
                    if refresh and info["version"]==profile and (not provider or info["source"].split("/")[1]==provider):
                        source=ROOT/info["source"]
                        path=SDKROOT/profile.replace("/","_")/info["mode"]/source.relative_to(ROOT/"tools").with_suffix(".o")
                        obj=compiled_unit(path)[info["function"]]
                        m=modules_by_key[key[:2]]
                        bound=bind(obj,key[2],references(*key[:2]))
                        off=key[2]-m.base
                        if not bound or resolve_at(bound[0],key[2])!=m.data[off:off+int(r["size"])]:
                            raise ValueError(f"Changed function no longer matches {key}: {info['function']}")
                        info["bindings"]=bound[1]
                    retained.append(tuple(int(r[k]) if k=="size" else r[k] for k in COLUMNS))
                    known.add(key)
    directory=profile.replace("/","_") if profile else "*"
    for objpath in SDKROOT.glob(f"{directory}/*/{provider or library or '*'}/**/*.o"):
        ver,mode,lib,*parts=objpath.relative_to(SDKROOT).parts
        if library is None and lib=="GameSpy":
            continue
        source=ROOT/"tools"/lib/Path(*parts).with_suffix(".c")
        if not source.is_file():
            continue
        definitions=c_definitions(source)
        for sym,obj in address_functions(objpath).items():
            code,rs=obj
            if (sym not in definitions and not includes) or len(code)<16 or len(code)-4*len(rs)<12:
                continue
            # Compare the largest contiguous stretch independent of link addresses first.
            spans=[]
            start=0
            for off,*_ in sorted(rs):
                spans.append((start,off))
                start=off+4
            spans.append((start,len(code)))
            a,b=max(spans,key=lambda v:v[1]-v[0])
            fixed=code[a:b]
            hits=defaultdict(list)
            for region,mod,n,addr,original in targets[mode,len(code)]:
                if original[a:b]!=fixed:
                    continue
                bound=bind(obj,addr,references(region,mod)) if rs else (obj,{})
                if bound and resolve_at(bound[0],addr)==original:
                    hits[region].append((mod,n,addr,bound[1]))
            for region,matches in hits.items():
                if len(matches)!=1:
                    named=[entry for entry in matches if sym in named_functions[region,entry[0],entry[2]]]
                    if len(named)==1:matches=named
                    else:matches=[entry for entry in (named or matches) if matching_literals(objpath,region,entry)]
                    if len(matches)!=1:
                        continue
                mod,n,addr,bindings=matches[0]
                key=(region,mod,addr)
                if key in known:
                    continue
                info=dict(source=source.relative_to(ROOT).as_posix(),function=sym,version=ver.replace("_","/"),
                          mode=mode,bindings=bindings)
                if sym not in definitions:
                    if sym not in expanded_definitions(source,mode,info["version"]):continue
                    info["preprocessed"]=True
                row=(region,mod,n,hex(addr),mode,len(code),f"{mod}_{addr:08x}_{region}_{tag}")
                candidates[key].append((row,info))
    rows=retained
    catalog={r[-1]:previous[r[-1]] for r in retained}
    known=other_claims(manifest.name)
    for key,matches in sorted(candidates.items()):
        if key in known:
            continue
        old=previous.get(matches[0][0][-1])
        preserved=next((entry for entry in matches if entry[1]==old),None)
        if preserved:
            row,info=preserved
        else:
            named=[entry for entry in matches
                   if not re.fullmatch(r"(?:func|sub|FUN)_[0-9a-fA-F]+",entry[1]["function"])]
            identified=[entry for entry in named if entry[1]["function"] in named_functions[key]]
            if identified:
                named=identified
            if len({info["function"] for _,info in named})>1:
                same=identical_aliases(named)
                if same is None:
                    continue
                row,info=same
            else:
                row,info=min(named or matches,key=lambda entry:(entry[1]["source"],entry[1]["version"],entry[1]["function"]))
        rows.append(row)
        catalog[row[-1]]=info
    rows.sort(key=lambda r:(r[0],r[1],int(r[3],16)))
    with manifest.with_suffix(".tmp").open("w",newline="") as f:
        writer=csv.writer(f,delimiter="\t")
        writer.writerow(COLUMNS)
        writer.writerows(rows)
    catalog_path.with_suffix(".tmp").write_text(json.dumps(catalog,indent=2)+"\n")
    catalog_path.with_suffix(".tmp").replace(catalog_path)
    manifest.with_suffix(".tmp").replace(manifest)
    for region in ("usa","eur"):
        sub=[r for r in rows if r[0]==region]
        print(region,len(sub),"unique C library functions",sum(r[5] for r in sub),"bytes")

def compile_matched():
    path=ROOT/"data/sdk_sources.json"
    if not path.exists():
        return {}
    records=json.loads(path.read_text())
    extra=ROOT/"data/gamespy_sources.json"
    if extra.is_file():
        records.update(json.loads(extra.read_text()))
    prepare()
    units=defaultdict(list)
    for impl,info in records.items():
        units[info["source"],info["mode"],info["version"]].append((impl,info))
    def unit(item):
        (source,mode,version),items=item
        checked_source=ROOT/source
        if version=="aletheia-layout":
            checked_source=ROOT/"sdk_layouts/aletheia"/checked_source.relative_to(ROOT/"tools/aletheia")
        if version.endswith("+ds-source"):
            checked_source=ROOT/"sdk_layouts/ds-source"/checked_source.relative_to(ROOT/"tools")
        definitions=c_definitions(checked_source)
        for _,info in items:
            valid=expanded_definitions(ROOT/source,mode,version) if info.get("preprocessed") else definitions
            if info["function"] not in valid:
                raise ValueError(f"No unambiguous C definition for {info['function']} in {checked_source}")
        obj=build(ROOT/source,mode,version,force=True)
        if not obj:
            raise RuntimeError("Cannot compile "+source)
        objects=address_functions(obj)
        result={}
        for impl,info in items:
            data,refs=objects[info["function"]]
            refs=[(off,k,f"target_{info['bindings'][sym]:08x}",addend) for off,k,sym,addend in refs]
            result[impl]=(data,refs)
        return result
    result={}
    with ThreadPoolExecutor(4) as pool:
        for group in pool.map(unit,units.items()):
            result.update(group)
    return result

if __name__=="__main__":
    parser=argparse.ArgumentParser()
    parser.add_argument("--library",choices=["GameSpy"])
    parser.add_argument("--add-profile",help="add newly compiled functions from one profile to the existing source catalog")
    parser.add_argument("--provider",help="restrict incremental discovery to one source project")
    parser.add_argument("--refresh",action="store_true",help="recheck existing profile objects and refresh compiler-generated symbol names")
    parser.add_argument("--includes",action="store_true",help="check definitions from the actual preprocessed C translation unit")
    args=parser.parse_args()
    if args.provider and (not args.add_profile or args.library):
        parser.error("--provider requires --add-profile in the main SDK catalog")
    if args.refresh and not args.add_profile:
        parser.error("--refresh requires --add-profile")
    discover(args.library,args.add_profile,args.provider,args.refresh,args.includes)
