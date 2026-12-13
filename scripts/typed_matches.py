"""Compile typed Hex-Rays listings including data pointers, callbacks and literal pools."""
import csv
import json
import re
import sys
from bisect import bisect_right
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from find_structured_matches import TYPES
from modules import ROOT, modules
from m2c_matches import COLUMNS, compile_subset, emit
from verify import resolve_at, mw_optimization
from sdk_matches import references

TYPE_MAP=TYPES|{"BOOL":"int","_UNKNOWN":"u8","_OWORD":"u8","_BOOL8":"unsigned long long","_BOOL2":"u16","_BOOL4":"int"}
ACCESS={"LOBYTE":("u8",0),"HIBYTE":("u8",1),"LOWORD":("u16",0),"HIWORD":("u16",1),
        "LODWORD":("u32",0),"HIDWORD":("u32",1),"SBYTE1":("s8",1),"SBYTE2":("s8",2),
        "BYTE1":("u8",1),"BYTE2":("u8",2),"BYTE3":("u8",3),"SHIDWORD":("s32",1),"SLOBYTE":("s8",0),"SLOWORD":("s16",0)}
GLOBALS=re.compile(r"\b(byte|word|dword|qword|off|unk)_([0-9a-fA-F]{7,8})\b")
FUNC=re.compile(r"\b(?:func_(?:ov\d+_)?|sub_)([0-9a-fA-F]{7,8})\b")
DEFS=[f"#define {n}(v) ((({t} *)&(v))[{off}])" for n,(t,off) in ACCESS.items()]+[
    "#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))",
    "#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))",
    "#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))"]

def translate(source,addr,size,mod,modes,returns,pointer_style,bases=(),names=None,region=None):
    src=re.sub(r"//[^\n]*","",source).strip()
    if re.search(r"\b(?:__asm|JUMPOUT|BUG|__userpurge|__usercall)\b",src):
        return
    head,sep,body=src.partition("{")
    signature=re.search(r"\b(?:func_(?:ov\d+_)?[a-fA-F0-9]+|sub_[a-fA-F0-9]+|[\w]+)(?=\s*\()",head)
    if not sep or not signature or "@" in head:
        return
    head=head[:signature.start()]+"NAME"+head[signature.end():]
    src=head+"{"+body
    src=re.sub(r"\b("+"|".join(TYPE_MAP)+r")\b",lambda m:TYPE_MAP[m[1]],src)
    src=re.sub(r"(?<=[(, ])\w+: (?=[^\n])","",src)
    decls=set()
    def pointer(address):
        i=bisect_right(bases,address)-1
        if i>=0 and address-bases[i]<=0xffff:
            base=bases[i]
            symbol=f"target_{base:08x}"
            decls.add(f"extern u8 {symbol}[];")
            return symbol if base==address else f"({symbol} + 0x{address-base:x})"
        return f"0x{address:x}u"
    def function(m):
        a=int(m[1],16)
        val=a|int(modes.get(a)=="thumb")
        if src[m.end():].lstrip().startswith("("):
            symbol=f"target_{val:08x}"
            typ=returns.get(a,"int")
            decls.add(f"extern {typ} {symbol}();")
            return symbol
        return f"0x{val:08x}u"
    if names:
        relevant={n:names[n] for n in set(re.findall(r"\b[A-Za-z_]\w*\b",body)) & names.keys()
                  if names[n][1] in ("function","string") or names[n][0] in bases}
        # Locals can shadow data labels with ordinary C names.
        for n in tuple(relevant):
            if re.search(r"\b(?:int|long|short|char|void|_DWORD|_WORD|_BYTE)\s*\**\s*"+
                         re.escape(n)+r"\s*[,;)=]",source):
                relevant.pop(n)
        if relevant:
            token=re.compile(r"(?P<address>&\s*)?\b(?P<name>"+"|".join(map(re.escape,relevant))+r")\b")
            def named(m):
                a,kind,width,length=relevant[m["name"]]
                if kind=="function":
                    return ("&" if m["address"] else "")+f"sub_{a:08x}"
                if m["address"] or kind=="string":return "("+pointer(a)+")"
                typ={1:"u8",2:"u16",4:"u32",8:"u64"}.get(width,"u8")
                if length>width or src[m.end():].lstrip().startswith("["):
                    return f"(({typ} *){pointer(a)})"
                return f"(*({typ} *){pointer(a)})"
            src=token.sub(named,src)
    src=re.sub(r"\bnullptr\b","0",src)
    src=FUNC.sub(function,src)
    src=re.sub(r"\bMEMORY\[(0x[0-9a-fA-F]+)\](?=\s*\()",function,src)
    src=re.sub(r"\bMEMORY\[(0x[0-9a-fA-F]+)\]",r"(*(volatile u32 *)\1u)",src)
    # The address of an IDA global is always the data address, regardless of its inferred type.
    src=re.sub(r"&\s*(?:byte|word|dword|qword|off|unk)_([0-9a-fA-F]{7,8})\b",
               lambda m:f"((void *){pointer(int(m[1],16))})",src)
    def data(m):
        a=int(m[2],16)
        t={"byte":"u8","word":"u16","dword":"u32","off":"u32","unk":"u8","qword":"u64"}[m[1]]
        length={"u8":1,"u16":2,"u32":4,"u64":8}[t]
        index=src[m.end():].lstrip().startswith("[")
        if addr<=a and a+length<=addr+size:
            pos=a-mod.base
            v=int.from_bytes(mod.data[pos:pos+length],"little")
            literal=pointer(v) if v in bases else f"0x{v:x}u"
            return f"((u32 *){literal})" if index else (f"((u32){literal})" if v in bases else literal)
        address=pointer(a)
        if index:
            return f"(({t} *){address})"
        if m[1]=="off" and pointer_style%2:
            return f"((u32){address})"
        return f"(*({t} *){address})"
    src=GLOBALS.sub(data,src)
    if region and chr(34) in src:
        from literal_strings import string_literals
        src=string_literals(src,region,mod.name,bases,decls)
    return src,decls

def worker(args):
    mod,region,blocks,syms,returns,known,chunk_id,flavor,seeds,names,*extra=args
    records=extra[0] if extra else {}
    modes=syms|{a:mode for _,mode,_,a in mod.symbols}
    found=[]
    work=ROOT/"build"/flavor
    out=ROOT/"src"/flavor/region
    out.mkdir(parents=True,exist_ok=True)
    work.mkdir(parents=True,exist_ok=True)
    chosen=set()
    attempts=[(1,["-O4,p"]),(0,["-O4,p"]),(1,["-O4,s"])]
    if "bounded" in flavor and not flavor.endswith("_optlevels"):
        attempts.extend([(2,["-O4,p"]),(3,["-O4,p"]),(2,["-O4,s"])])
    if flavor.endswith("_optlevels"):
        styles=(0,1,2,3) if "bounded" in flavor else (0,1)
        attempts=[(style,[mw_optimization("_"+tag+"_")]) for tag in ("o2p","o3p","o1p") for style in styles]
    refs=references(region,mod.name)
    for style,flags in attempts:
        for mode in ("arm","thumb"):
            rows={}
            for n,arch,s,a,block in blocks:
                if mode!=arch or a in chosen or (region,mod.name,a) in known:
                    continue
                bases=()
                if style>=2:
                    bases=sorted({refs[x][1] for x in range(a,a+s,2) if x in refs and refs[x][0]=="load" and refs[x][1] not in modes})
                variant=translate(block,a,s,mod,modes,returns,style,bases,names,region)
                if variant is None:
                    continue
                body,decls=variant
                if records:
                    from ghidra_records import c_names
                    body=c_names(body)
                impl=f"{mod.name}_{a:08x}_{region}_{flavor}"
                offset=a-mod.base
                row=(region,mod.name,n,hex(a),arch,s,impl)
                rows[impl]=(row,body.replace("NAME(",impl+"("),decls,mod.data[offset:offset+s])
            if not rows:
                continue
            tag={"-O2,p":"o2p_","-O3,p":"o3p_","-O1,p":"o1p_","-O4,s":"size_"}.get(flags[0],"")
            path=work/f"mw_calls_{flavor}_{tag}{mod.name}_{region}_{chunk_id}_{style}_{mode}.c"
            headers=DEFS
            if records:
                from ghidra_records import selected_defs
                headers=DEFS+selected_defs(records,"\n".join(body+"\n"+"\n".join(ds) for _,body,ds,_ in rows.values()))
            objects=compile_subset(path,headers,rows,mode,flags+["-gccext,on","-char","signed","-inline","on,noauto"])
            exact={}
            near=[]
            for impl,obj in objects.items():
                row,body,decls,original=rows[impl]
                a=int(row[3],16)
                code=resolve_at(obj,a)
                if code==original:
                    exact[impl]=rows[impl]
                    chosen.add(a)
                    found.append(row)
                elif seeds and code and 24<=len(original)<=8192:
                    from refine_matches import distance
                    score=distance(code,original,mode)
                    if score<=.35:near.append(dict(row=row,score=score,body=body,decls=sorted(decls),compact=flags[0]=="-O4,s"))
            if near:
                folder=ROOT/"build/refine"/region/f"m2c-{flavor}-{style}-{tag or 'speed'}"
                folder.mkdir(parents=True,exist_ok=True)
                (folder/f"{mod.name}-{chunk_id:05}-{mode}.json").write_text(json.dumps({"structs":headers,"candidates":near}))
            if exact:
                if seeds or "dwarf" in flavor:
                    for impl,item in exact.items():
                        (out/f"mw_calls_{flavor}_{tag}{impl}_{mode}.c").write_text(emit(headers,{impl:item})[0])
                else:
                    (out/path.name).write_text(emit(headers,exact)[0])
    return found

def main(region,bounded=False,optlevels=False,dwarf=False,seeds=False,names=False,virtual=False,records=False):
    known=set()
    flavor="typed_bounded" if bounded else "typed"
    if records:flavor="typed_bounded_records"
    elif virtual:flavor="typed_bounded_class"
    elif names:flavor="typed_bounded_names"
    elif dwarf:flavor="typed_bounded_dwarf"
    elif seeds:flavor+="_seeds"
    if optlevels:
        flavor+="_optlevels"
    manifest=ROOT/"data/matches"/f"{flavor}_{region}_matches.tsv"
    for p in (ROOT / "data/matches").glob("*_matches.tsv"):
        if p!=manifest:
            with p.open() as f:
                known.update((r["region"],r["module"],int(r["address"],16)) for r in csv.DictReader(f,delimiter="\t"))
    previous=[]
    if manifest.is_file() and (seeds or dwarf):
        with manifest.open() as f:previous=list(csv.reader(f,delimiter="\t"))[1:]
        known.update((r[0],r[1],int(r[3],16)) for r in previous)
    directory=ROOT/"build"/("ida-records" if records else "ida-class" if virtual else "ida-names" if names else "ida-dwarf" if dwarf else "ida-bounded" if bounded else "ida-combined")/region
    parts=list(modules(region))
    syms={a:mode for m in parts[:3] for _,mode,_,a in m.symbols}
    tasks=[]
    for m in parts:
        path=directory/(("main" if m in parts[:3] else m.name)+".c")
        if (dwarf or names) and not path.is_file():continue
        table=json.loads(path.with_suffix(".names.json").read_text()) if names else None
        definitions={}
        if records:
            from ghidra_records import STRUCT
            definitions={x[1]:x[0] for x in STRUCT.finditer(path.with_suffix(".records.h").read_text())}
        text=path.read_text(encoding="utf8")
        blocks={int(a,16):b for a,b in re.findall(r"^// ([0-9a-f]{8})\n(.*?)(?=^// [0-9a-f]{8}\n|\Z)",text,re.S|re.M)}
        job=json.loads(path.with_suffix(".json").read_text())
        returns={}
        for a,d in job["signatures"].items():
            match=re.match(r"([\w *]+?)\b\w+\(",d)
            if match:
                returns[int(a)]=match[1].strip()
        items=[(n,mode,s,a,blocks[a]) for n,mode,s,a in m.symbols if a in blocks and (region,m.name,a) not in known]
        for i in range(0,len(items),60):
            tasks.append((m,region,items[i:i+60],syms,returns,known,i,flavor,seeds,table,definitions))
    with ThreadPoolExecutor(5) as pool:
        results=[row for chunk in pool.map(worker,tasks) for row in chunk]
    for path in (ROOT / "data/matches").glob("*_matches.tsv"):
        if path!=manifest:
            with path.open() as f:
                known.update((r["region"],r["module"],int(r["address"],16)) for r in csv.DictReader(f,delimiter="\t"))
    results=[r for r in results if (r[0],r[1],int(r[3],16)) not in known]
    from sdk_matches import other_claims
    others=other_claims(manifest.name)
    results=[r for r in [*previous,*results] if (r[0],r[1],int(r[3],16)) not in others]
    with manifest.with_suffix(".tmp").open("w",newline="") as f:
        writer=csv.writer(f,delimiter="\t")
        writer.writerow(COLUMNS)
        writer.writerows(results)
    manifest.with_suffix(".tmp").replace(manifest)
    print(region,len(results),"typed functions",sum(int(r[5]) for r in results),"exact bytes",flush=True)

if __name__=="__main__":
    options=sys.argv[2:]
    main(sys.argv[1],"--bounded" in options,"--optlevels" in options,"--dwarf" in options or "--records" in options,"--seeds" in options,any(x in options for x in ("--names","--virtual","--records")),"--virtual" in options,"--records" in options)
