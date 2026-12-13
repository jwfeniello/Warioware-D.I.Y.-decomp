"""Recover nonvirtual method calls on statically allocated game objects."""
import argparse
import csv
import json
import re
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor

from cpp_types import cpp_types, compile_cpp
from m2c_matches import COLUMNS, emit
from modules import ROOT, modules
from runtime_calls import bind_runtime
from sdk_matches import other_claims
from verify import address_functions, resolve_at
from word_objects import call_args

CALL=re.compile(r"(?m)^([ \t]*)(target_([0-9a-f]{8})(?:_a\d+)?)\s*\(")
EXPR_CALL=re.compile(r"\b()(target_([0-9a-f]{8})(?:_a\d+)?)\s*\(")
GLOBAL=re.compile(r"\btarget_([0-9a-f]{8})\b")
RANGE=re.compile(r"(\b\d+[uU]?\s*-\s*\d+[uU]?|\b\w+[uU]?)\s*<\s*([1-9]\d*)\)")
CAST=re.compile(r"\(\s*(?:(?:unsigned |signed )?(?:int|char|short|long)|u32|s32|byte|undefined\d*|uint|void)(?:\s*\*)*\s*\)")

def group_sites(body,decls,fields=False,returning=False):
    arrays=set()
    for d in decls:
        m=re.search(r"\btarget_([0-9a-f]{8})\s*\[",d)
        if m:arrays.add(m[1])
    groups=defaultdict(list)
    for m in (EXPR_CALL if returning else CALL).finditer(body):
        args,end=call_args(body,m.end())
        if not args or len(args)>8 or end==m.end() or not returning and not body[end:].startswith(";"):continue
        if returning:
            line=body[body.rfind("\n",0,m.start())+1:m.start()].strip()
            if not line and body[end:].startswith(";"):continue
        arg=CAST.sub("",args[0])
        literal=GLOBAL.fullmatch(re.sub(r"[\s()&]","",arg))
        if literal and (literal[1] in arrays or "&" in arg):
            if not fields:groups[literal[1],m[3],len(args)-1].append((m.start(2),end,args[1:],None))
        elif fields:
            compact=re.sub(r"[\s()]","",arg)
            if fields=="indexed":
                from indexed_calls import index_info
                if not index_info(args[0]):continue
            elif not re.fullmatch(r"(?:arg0|param_1|a1)(?:\+(?:0[xX][a-fA-F0-9]+|\d+)[uU]?)?",compact):continue
            # Casting the original expression keeps the byte, array or element
            # displacement already present in the decompiler's source.
            groups[m[3],m[3],len(args)-1].append((m.start(2),end,args[1:],args[0]))
    return groups

def source(seed,headers,groups,selected,ident,condition,fields,returning):
    row=seed["row"];body=seed["body"];changes=[];methods=defaultdict(list)
    for obj,fn,n in selected:
        name=f"method_{fn}"
        if any(fn==existing and n!=arity for existing,arity in methods[obj]):return
        methods[obj].append((fn,n))
        for start,end,args,receiver in groups[obj,fn,n]:
            call=f"((Object_{obj} *)({receiver}))->{name}" if fields else f"target_{obj}.{name}"
            changes.append((start,end,call+"("+", ".join("(s32)("+a+")" for a in args)+")"))
    edge=len(body)+1
    for start,end,new in sorted(changes,reverse=True):
        if end<=edge:body=body[:start]+new+body[end:];edge=start
    if condition:
        # Unsigned ranges of adjacent enum cases can be written using either bound.
        body=re.sub(r"(-\s*[0-9]+[uU])\s*<\s*([1-9]\d*)\)",lambda m:m[1]+" <= "+str(int(m[2])-1)+")",body)
    decls=set()
    for d in seed["decls"]:
        if not fields and any(re.search(r"\btarget_"+obj+r"\b",d) for obj in methods):continue
        if d.startswith("extern "):d='extern "C" '+d[7:]
        elif re.search(r"\btarget_[0-9a-f]{8}(?:_a\d+)?\(",d):d='extern "C" '+d
        decls.add(d.replace("();","(...);"))
    pre=[]
    for obj,functions in methods.items():
        typ="Object_"+obj
        pre.append("struct "+typ+" {")
        for fn,n in sorted(set(functions)):
            ret="void"
            if returning:
                ret="s32"
                decl=re.compile(r"^(?:extern )?([\w *]+?)\s*\btarget_"+fn+r"(?:_a\d+)?\(")
                for d in seed["decls"]:
                    match=decl.match(d)
                    if match:
                        ret=match[1].strip()
                        if ret!="void":break
            pre.append("    "+ret+" method_"+fn+"("+", ".join("s32" for _ in range(n))+");")
        pre.append("};")
        if fields:continue
        pre.append('extern "C" '+typ+" target_"+obj+";")
        # Preserve non-method uses of the original object's address.
        body=re.sub(r"(?<!&)\btarget_"+obj+r"\b(?!\s*\.)",f"(&target_{obj})",body)
    types=[d for d in headers if d.strip() not in ("typedef int bool;","#define true 1","#define false 0")]
    body="\n".join(pre)+'\nextern "C" '+body.replace(row[-1]+"(",ident+"(",1)
    return cpp_types(emit(types,{ident:(row,body,decls,b"")})[0])

def recover(task):
    reg,mod,addr,want,options,fields,returning,members=task;dest=ROOT/"src/global_methods"/reg
    work=ROOT/"build/global-methods"/reg
    suffix=("_indexed" if fields=="indexed" else "_members" if members else "")+("_result" if returning else "")+("_raw" if options[0][0].get("raw") else "")
    ident=f"{mod}_{addr:08x}_{reg}_"+("field_method" if fields else "global_method")+suffix;seen=set()
    for seed,headers,groups in options[:9]:
        row=tuple(seed["row"]);mode=row[4]
        choices=sorted(groups,key=lambda g:-len(groups[g]))
        subsets=[[g] for g in choices]
        if len(choices)>1:
            subsets.append(choices)
            subsets.extend([x for x in choices if x[0]==obj] for obj in dict.fromkeys(c[0] for c in choices))
        for selected in subsets:
            for condition in (False,True):
                if fields=="indexed":
                    from indexed_calls import source as indexed_source
                    text=indexed_source(seed,headers,groups,selected,ident,condition,returning)
                elif members:
                    from subobject_methods import source as member_source
                    text=member_source(seed,headers,groups,selected,ident,condition,returning)
                else:
                    text=source(seed,headers,groups,selected,ident,condition,fields,returning)
                if not text:continue
                compact=seed.get("compact",False)
                key=text,compact
                if key in seen:continue
                seen.add(key)
                path=work/("mw_calls_typed_"+("size_" if compact else "")+ident+"_"+mode+".cpp")
                c=compile_cpp(path,text,mode)
                if not c:continue
                obj,src=c;fn=address_functions(obj).get(ident)
                if fn and resolve_at(bind_runtime(ident,fn),addr)==want:
                    (dest/path.name).write_text(src);return row[:-1]+(ident,)
    return None

def raw_listings(reg,parts,known,only,minimum,fields,returning):
    from bisect import bisect_left
    from ghidra_matches import BLOCK,DEFS,normalize
    from sdk_matches import references
    common={a:mode for m in ("main","itcm","dtcm") for _,mode,_,a in parts[m].symbols}
    for listing in ("ghidra-dwarf-preserve","ghidra-dwarf","ghidra-stack"):
        for path in (ROOT/"build"/listing/reg).glob("*.c"):
            if path.stem not in parts or only and path.stem not in only:continue
            blocks={int(m[1],16):m[2] for m in BLOCK.finditer(path.read_text(encoding="utf8"))}
            returns={};params={}
            for line in path.with_suffix(".tsv").read_text().splitlines():
                a,_,_,_,_,ret,args=line.split("\t")
                if ret:
                    returns[int(a,16)]=ret
                    params[int(a,16)]=[x for x in args.split(",") if x not in ("","void")]
            for mod in (("main","itcm","dtcm") if path.stem=="main" else (path.stem,)):
                part=parts[mod]
                funcs=common|{a:mode for _,mode,_,a in part.symbols}
                loads=sorted((a,v[1]) for a,v in references(reg,mod).items() if v[0]=="load")
                for sym,mode,n,a in part.symbols:
                    if n<minimum or a not in blocks or (reg,mod,a) in known:continue
                    ident=f"{mod}_{a:08x}_{reg}_raw"
                    refs={v for _,v in loads[bisect_left(loads,(a,)):bisect_left(loads,(a+n,))]}
                    for proto in (params,None):
                        compiled=normalize(blocks[a],sym,ident,reg,funcs,returns,refs,proto)
                        if not compiled:continue
                        body,decls=compiled;g=group_sites(body,decls,fields,returning)
                        if g:
                            for compact in (False,True):
                                seed=dict(row=[reg,mod,sym,hex(a),mode,n,ident],body=body,decls=sorted(decls),score=1,compact=compact)
                                yield (mod,a),seed,DEFS,g

def main():
    ap=argparse.ArgumentParser();ap.add_argument("region");ap.add_argument("--jobs",type=int,default=3)
    ap.add_argument("--min-size",type=int,default=48);ap.add_argument("--only",nargs="+")
    ap.add_argument("--fields",action="store_true")
    ap.add_argument("--members",action="store_true")
    ap.add_argument("--indexed",action="store_true")
    ap.add_argument("--call",nargs="+",help="restrict receiver recovery to known method addresses (hex)")
    ap.add_argument("--returning",action="store_true")
    ap.add_argument("--raw",action="store_true")
    ap.add_argument("--threshold",type=float,default=.36);args=ap.parse_args()
    if args.members:args.fields=True
    if args.indexed:args.fields="indexed"
    wanted={f"{int(v,16):08x}" for v in args.call} if args.call else None
    reg=args.region;tag=("indexed_methods" if args.indexed else "subobject_methods" if args.members else "field_methods" if args.fields else "global_methods")+("_result" if args.returning else "")+("_raw" if args.raw else "")
    mf=ROOT/"data/matches"/f"{tag}_{reg}_matches.tsv";k=other_claims("")
    rows=list(csv.reader(mf.open(),delimiter="\t"))[1:] if mf.is_file() else []
    for path in ("build/global-methods","src/global_methods"):(ROOT/path/reg).mkdir(parents=True,exist_ok=True)
    groups=defaultdict(dict);parts={m.name:m for m in modules(reg)}
    for p in ([] if args.raw else (ROOT/"build/refine"/reg).glob("m2c*/*.json")):
        if args.only and not any(p.name.startswith(n+"-") for n in args.only):continue
        doc=json.loads(p.read_text())
        for s in doc["candidates"]:
            row=s["row"];key=row[1],int(row[3],16)
            if (reg,*key) in k or row[5]<args.min_size or s["score"]>args.threshold:continue
            canon=s["body"].replace(row[-1]+"(","original(",1),bool(s.get("compact"))
            old=groups[key].get(canon)
            if old and old[0]["score"]<=s["score"]:continue
            g=group_sites(s["body"],s["decls"],args.fields,args.returning)
            if wanted:g={key:sites for key,sites in g.items() if key[1] in wanted}
            if g:groups[key][canon]=(s,doc["structs"],g)
    if args.raw:
        for key,s,headers,g in raw_listings(reg,parts,k,args.only,args.min_size,args.fields,args.returning):
            if wanted:g={group:sites for group,sites in g.items() if group[1] in wanted}
            if not g:continue
            # Keep this search's files independent of the near-source workers.
            s["raw"]=True
            canon=s["body"],s["compact"]
            groups[key].setdefault(canon,(s,headers,g))
    tasks=[]
    for (mod,addr),options in groups.items():
        if not options:continue
        opts=sorted(options.values(),key=lambda x:x[0]["score"]);n=opts[0][0]["row"][5];off=addr-parts[mod].base
        tasks.append((reg,mod,addr,parts[mod].data[off:off+n],opts,args.fields,args.returning,args.members))
    tasks.sort(key=lambda t:(0 if t[1] in ("ov017","ov019") and len(t[3])>=2100 else 1,t[4][0][0]["score"]))
    print(len(tasks),"functions with candidate method receivers",flush=True)
    with ThreadPoolExecutor(args.jobs) as pool:
        for row in pool.map(recover,tasks):
            if row and (reg,row[1],int(row[3],16)) not in other_claims(mf.name):
                rows.append(row)
                with mf.with_suffix(".tmp").open("w",newline="") as f:
                    w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerows(rows)
                mf.with_suffix(".tmp").replace(mf);print(row[1],row[3],row[5],flush=True)
if __name__=="__main__":main()

