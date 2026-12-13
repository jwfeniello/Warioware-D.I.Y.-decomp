"""Recover C++ dynamic_cast expressions from the game's real class type information."""
import argparse
import csv
import json
import re
from concurrent.futures import ThreadPoolExecutor
from collections import defaultdict
from cpp_types import cpp_types,compile_cpp
from modules import ROOT,modules
from m2c_matches import COLUMNS,emit
from sdk_matches import other_claims
from runtime_calls import HELPERS,bind_runtime
from verify import address_functions,resolve_at
from word_objects import call_args
from aggregate_calls import receiver_variants

def variants(seed,headers,reg,mod,classes,ident):
    body=seed["body"];orig=seed["row"][-1]
    helper=HELPERS["__dynamic_cast"][reg=="eur"];typemap={}
    scoped={t["address"]:t for k in dict.fromkeys(("main",mod)) for t in classes[k]["types"]}
    pattern=re.compile(r"\btarget_"+f"{helper:08x}"+r"(?:_a\d+)?\(")
    edits=[]
    for m in pattern.finditer(body):
        args,end=call_args(body,m.end())
        if len(args) not in (3,4):continue
        ptrs=[re.findall(r"\btarget_([0-9a-f]{8})\b",v) for v in args[1:3]]
        if not all(len(p)==1 and int(p[0],16) in scoped for p in ptrs):continue
        left,right=[int(p[0],16) for p in ptrs]
        for a in (left,right):
            natural=scoped[a]["name"]
            typemap[a]=natural if re.fullmatch(r"[A-Z]\w+",natural) and natural not in [n for b,n in typemap.items() if b!=a] else f"GameType_{a:08x}"
        expr=f"dynamic_cast<{typemap[right]} *>(({typemap[left]} *)({args[0]}))"
        edits.append((m.start(),end,expr))
    if not edits:return
    pre=[]
    for a,alias in sorted(typemap.items()):
        tag=f"Rtti_{a:08x}"
        pre.append(f"class {tag} {{ public: virtual ~{tag}(); }};\ntypedef {tag} {alias};")
    for start,end,expr in reversed(edits):body=body[:start]+expr+body[end:]
    variants=[body]
    # A pointer dynamic_cast already handles a null source.
    check=re.compile(r"(?m)^([ \t]*)if \(\s*(\w+) != (?:NULL|0)\s*\) \{\n[ \t]+(\2\s*=\s*[^\n;]*dynamic_cast<[^\n;]+;)\n\1\}")
    reduced=check.sub(r"\1\3",body)
    if reduced!=body:variants.append(reduced)
    for b in list(variants):
        changed=next(receiver_variants(b),None)
        if changed:variants.append(changed[1])
    decls=set()
    for d in seed["decls"]:
        if d.startswith("extern "):d='extern "C" '+d[7:]
        elif re.search(r"\btarget_[0-9a-f]{8}(?:_a\d+)?\(",d):d='extern "C" '+d
        decls.add(d.replace("();","(...);"))
    types=[d for d in headers if d.strip() not in ("typedef int bool;","#define true 1","#define false 0")]
    for b in dict.fromkeys(variants):
        text="\n".join(pre)+'\nextern "C" '+b.replace(orig+"(",ident+"(",1)
        yield cpp_types(emit(types,{ident:(seed["row"],text,decls,b"")})[0])

def main():
    p=argparse.ArgumentParser();p.add_argument("region");p.add_argument("--jobs",type=int,default=3);args=p.parse_args()
    reg=args.region;classes=json.loads((ROOT/"build"/f"classes-{reg}.json").read_text())
    mods={m.name:m for m in modules(reg)};known=other_claims("");groups=defaultdict(dict)
    helper=f"target_{HELPERS['__dynamic_cast'][reg=='eur']:08x}"
    for file in (ROOT/"build/refine"/reg).glob("m2c*/*.json"):
        unit=json.loads(file.read_text())
        for s in unit["candidates"]:
            b=s["body"]
            if helper not in b:continue
            r=s["row"];key=r[1],int(r[3],16)
            if (reg,*key) in known:continue
            canon=b.replace(r[-1]+"(","native(",1),s.get("compact",False)
            groups[key].setdefault(canon,(s,unit["structs"]))
    work=ROOT/"build/native-casts"/reg;dest=ROOT/"src/native_casts"/reg
    for f in (work,dest):f.mkdir(exist_ok=True,parents=True)
    def recover(item):
        (mod,a),choices=item;p=mods[mod];ident=f"{mod}_{a:08x}_{reg}_native_cast"
        for s,h in sorted(choices.values(),key=lambda t:t[0]["score"])[:12]:
            row=tuple(s["row"]);mode=row[4];want=p.data[a-p.base:a-p.base+row[5]]
            path=work/("mw_calls_typed_"+("size_" if s.get("compact") else "")+ident+"_"+mode+".cpp")
            for text in variants(s,h,reg,mod,classes,ident):
                built=compile_cpp(path,text,mode)
                if not built:continue
                o,source=built;fn=address_functions(o).get(ident)
                if fn and resolve_at(bind_runtime(ident,fn),a)==want:
                    (dest/path.name).write_text(source);return row[:-1]+(ident,)
    mf=ROOT/"data/matches"/f"native_casts_{reg}_matches.tsv";rows=list(csv.reader(mf.open(),delimiter="\t"))[1:] if mf.is_file() else []
    print(len(groups),"functions with runtime casts",flush=True)
    with ThreadPoolExecutor(args.jobs) as pool:
        for row in pool.map(recover,groups.items()):
            if row and (reg,row[1],int(row[3],16)) not in other_claims(mf.name):
                rows.append(row)
                with mf.with_suffix(".tmp").open("w",newline="") as f:
                    w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerows(rows)
                mf.with_suffix(".tmp").replace(mf);print(row[1],row[3],row[5],flush=True)
if __name__=="__main__":main()

