"""Compile alternate call expressions recovered from independent listings of the same function."""
import argparse
import csv
import json
import re
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor

from m2c_matches import COLUMNS, compile_subset, emit
from m2c_sweep import EXTRA
from modules import ROOT, modules
from sdk_matches import other_claims
from verify import resolve_at
from word_objects import call_args

CALL = re.compile(r"\b(target_([0-9a-f]{8})(?:_a\d+)?)\s*\(")
PARAM = re.compile(r"\b(arg\d+|a[1-9]\d*|param_[1-9]\d*)\b")
IDENT = re.compile(r"\b[A-Za-z_]\w*\b")
TYPES = set("signed unsigned long short int char float double void const volatile NULL M2C_FIELD M2C_UNK s8 u8 s16 u16 s32 u32 s64 u64 f32 f64".split())
ALIASES = {"undefined":"u8","undefined1":"u8","undefined2":"u16","undefined4":"u32","undefined8":"u64","byte":"u8","ushort":"u16","uint":"u32","ulonglong":"u64","schar":"s8"}

def parameters(body):
    result={}
    for p in PARAM.findall(body.partition("{")[0]):
        i=int(re.search(r"\d+",p)[0])-(0 if p.startswith("arg") else 1)
        result[i]=p
    return result

def sites(body):
    table=defaultdict(list)
    for match in CALL.finditer(body.partition("{")[2]):
        start=body.index("{")+1+match.start()
        args,end=call_args(body,body.index("{")+1+match.end())
        if end>start:
            table[match[2]].append((start,end,match[1],args))
    return table

def declarations(seed):
    out={}
    for decl in seed["decls"]:
        names=re.findall(r"\btarget_[0-9a-f]{8}(?:_a\d+)?\b",decl)
        if len(names)==1:out[names[0]]=decl
    return out

def transplant(expr,params,decls,other):
    expr=re.sub(r"/\*.*?\*/","",expr)
    if re.search(r"\+\+|--|(?<![=!<>])=(?!=)|[;{}]",expr):return
    expr=IDENT.sub(lambda m:params.get(m[0],ALIASES.get(m[0],m[0])),expr)
    extra=set()
    for name in set(IDENT.findall(expr)):
        if name in TYPES or name in params.values():continue
        if not re.fullmatch(r"target_[0-9a-f]{8}(?:_a\d+)?",name) or name not in other:return
        # Data expressions rely on the declared width and array/pointer distinction.
        if name in decls and decls[name]!=other[name]:return
        extra.add(other[name])
    return expr,extra

def mutations(seed,donor):
    dest=seed["body"];ds=sites(dest);ss=sites(donor["body"])
    dp=parameters(dest);sp=parameters(donor["body"])
    params={p:dp[i] for i,p in sp.items() if i in dp}
    ddecl=declarations(seed);sdecl=declarations(donor)
    all_changes=[]
    for target,seq in ds.items():
        others=ss.get(target,[])
        if len(others)!=len(seq):continue
        for (first,last,func,args),(_,_,sfunc,sargs) in zip(seq,others):
            if len(args)!=len(sargs):continue
            edits=[];new=list(args);needed=set()
            for i,(a,b) in enumerate(zip(args,sargs)):
                val=transplant(b,params,ddecl,sdecl)
                if val and re.sub(r"\s+","",a)!=re.sub(r"\s+","",val[0]):
                    new[i]=val[0];needed.update(val[1])
                    single=list(args);single[i]=val[0]
                    edits.append((func+"("+", ".join(single)+")",val[1]))
            names=[(func,set())]
            if sfunc!=func and sfunc in sdecl and (sfunc not in ddecl or ddecl[sfunc]==sdecl[sfunc]):
                names.append((sfunc,{sdecl[sfunc]}))
                edits.append((sfunc+"("+", ".join(args)+")",{sdecl[sfunc]}))
            for fn,added in names:
                if new!=args:edits.append((fn+"("+", ".join(new)+")",needed|added))
            if not edits:continue
            full,extra=edits[-1]
            all_changes.append((first,last,full,extra))
            for repl,decl in reversed(edits):
                yield dest[:first]+repl+dest[last:],decl
    if len(all_changes)>1:
        # Sites in nested calls overlap. Select non-overlapping outer expressions.
        ordered=[];end=-1
        for change in sorted(all_changes,key=lambda ch:(ch[0],-ch[1])):
            if change[0]>=end:ordered.append(change);end=change[1]
        for changes in (ordered,*([x for x in ordered if x[2].startswith(callee+"(")] for callee in set(x[2].split("(")[0] for x in ordered))):
            if len(changes)<2:continue
            text=dest;extra=set()
            for a,b,r,d in reversed(changes):text=text[:a]+r+text[b:];extra.update(d)
            yield text,extra

def recover(task):
    reg,mod,addr,options,want,limit=task
    work=ROOT/"build/call-expressions"/reg;out=ROOT/"src/call_expressions"/reg
    key=f"{mod}_{addr:08x}_{reg}_calls"
    for seed,header in options[:4]:
        row=tuple(seed["row"]);mode=row[4];compact=seed.get("compact",False)
        path=work/("mw_calls_typed_"+("size_" if compact else "")+key+"_"+mode+".c")
        flags=["-O4,s" if compact else "-O4,p",*EXTRA]
        seq={};seen=set()
        for donor,_ in options:
            if donor["body"]==seed["body"]:continue
            for body,extra in mutations(seed,donor):
                if body in seen:continue
                seen.add(body)
                symbol=key+"_v"+str(len(seq))
                seq[symbol]=(row,body.replace(row[-1]+"(",symbol+"(",1),set(seed["decls"])|extra,want)
                if len(seq)>=limit:break
            if len(seq)>=limit:break
        keys=list(seq)
        for i in range(0,len(keys),24):
            group={k:seq[k] for k in keys[i:i+24]}
            for sym,obj in compile_subset(path,header,group,mode,flags).items():
                if resolve_at(obj,addr)!=want:continue
                row=row[:-1]+(key,);_,body,decls,_=group[sym]
                exact={key:(row,body.replace(sym+"(",key+"(",1),decls,want)}
                obj=compile_subset(path,header,exact,mode,flags).get(key)
                if obj and resolve_at(obj,addr)==want:
                    (out/path.name).write_text(emit(header,exact)[0]);return row

def main():
    p=argparse.ArgumentParser();p.add_argument("region");p.add_argument("--jobs",type=int,default=3);p.add_argument("--threshold",type=float,default=.26);p.add_argument("--limit",type=int,default=96);args=p.parse_args()
    reg=args.region;manifest=ROOT/"data/matches"/f"call_expressions_{reg}_matches.tsv";known=other_claims("")
    rows=list(csv.reader(manifest.open(),delimiter="\t"))[1:] if manifest.is_file() else []
    parts={m.name:m for m in modules(reg)};groups=defaultdict(dict)
    for f in (ROOT/"build/refine"/reg).glob("m2c*/*.json"):
        doc=json.loads(f.read_text())
        for seed in doc["candidates"]:
            row=seed["row"];key=row[1],int(row[3],16);body=seed["body"]
            if (reg,*key) in known or not CALL.search(body):continue
            canonical=body.replace(row[-1]+"(","NAME(",1)
            k=(canonical,bool(seed.get("compact")))
            group=groups[key]
            if k not in group or seed["score"]<group[k][0]["score"]:group[k]=(seed,doc["structs"])
    tasks=[]
    for (mod,addr),gr in groups.items():
        opts=sorted(gr.values(),key=lambda x:x[0]["score"])
        if len(gr)<2 or opts[0][0]["score"]>args.threshold:continue
        off=addr-parts[mod].base;n=opts[0][0]["row"][5]
        tasks.append((reg,mod,addr,opts,parts[mod].data[off:off+n],args.limit))
    for path in ("build/call-expressions","src/call_expressions"):(ROOT/path/reg).mkdir(exist_ok=True,parents=True)
    tasks.sort(key=lambda t:t[3][0][0]["score"])
    print(len(tasks),"functions with alternate call source",flush=True)
    with ThreadPoolExecutor(args.jobs) as pool:
        for row in pool.map(recover,tasks):
            if row and (reg,row[1],int(row[3],16)) not in other_claims(manifest.name):
                rows.append(row)
                with manifest.with_suffix(".tmp").open("w",newline="") as f:
                    w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerows(rows)
                manifest.with_suffix(".tmp").replace(manifest)
                print(row[1],row[3],row[5],flush=True)

if __name__=="__main__":main()
