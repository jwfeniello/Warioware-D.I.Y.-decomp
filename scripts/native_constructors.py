"""Compile recovered game constructors and destructors as native ARM C++ member functions."""
import argparse
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import csv
import json
import re
from class_members import ARRAY,RUNTIMES,owner_body
from cpp_types import compile_cpp,cpp_types
from m2c_matches import COLUMNS,emit
from modules import ROOT,modules
from runtime_calls import bind_runtime
from sdk_matches import other_claims
from verify import address_functions,resolve_at


def sources(s,headers,label,kind,region):
    body=s["body"];head,sep,stmts=body.partition("{")
    if not sep:return
    name=s["row"][-1]
    signature=re.search(r"\b"+re.escape(name)+r"\s*\((.*?)\)\s*$",head,re.S)
    if not signature:return
    params=signature[1].split(",")
    m=re.fullmatch(r"\s*(.+?)\s*\b(arg0|a0|a1|param_1)\s*",params[0])
    if not m:return
    typ,root=m[1].strip(),m[2];args=",".join(params[1:]).strip()
    if kind=="destruct" and args:return
    returns=re.findall(r"\breturn\s+([^;]+);",stmts)
    if not returns or any(v.strip()!=root for v in returns):return
    stmts=re.sub(r"\breturn\s+"+root+r"\s*;","return;",stmts)
    if kind=="construct":method=label
    else:method="~"+label
    decls=set()
    for d in s["decls"]:
        if d.startswith("extern "):d='extern "C" '+d[7:]
        elif re.search(r"\btarget_[0-9a-f]{8}(?:_a\d+)?\(",d):d='extern "C" '+d
        decls.add(d.replace("();","(...);"))
    hs=[t for t in headers if t.strip() not in ("typedef int bool;","typedef _Bool bool;","#define true 1","#define false 0")]
    def render(pre,code):
        text=pre+f"\nstruct {label} {{ {method}({args}); }};\n{label}::{method}({args}) {{\n    {typ} {root}=({typ})this;\n"+code
        return cpp_types(emit(hs,{label:(s["row"],text,decls,b"")})[0])
    yield render("",stmts)
    ctor,cleanup=RUNTIMES[region]
    info={};edits=[]
    for m in ARRAY.finditer(stmts):
        pad,_,helper,expr,count,size,_,make,_,destroy=m.groups()
        if helper!=ctor or not destroy:continue
        node=f"Node_{make}_{destroy}";size=int(size,0)
        if node in info and info[node][0]!=size:continue
        info[node]=size,make,destroy
        edits.append((m.start(),m.end(),f"{pad}new ((void *)({expr})) SceneArray<{node}, {count}>;"))
    if info:
        defs=["inline void *operator new(unsigned long,void *p) {return p;}",
              "template<class T,unsigned N> struct SceneArray {T objects[N];};"]
        defs.extend(f"struct {t} {{ unsigned char storage[{size}]; {t}(); ~{t}(); }};" for t,(size,_,_) in info.items())
        modified=stmts
        for i,j,text in reversed(edits):modified=modified[:i]+text+modified[j:]
        yield render("\n".join(defs),modified)
        for t,(size,make,destroy) in info.items():
            call=re.compile(r"(?m)^([ \t]*)target_"+make+r"(?:_a1)?\(([^;\n]+)\);$")
            modified=call.sub(lambda m:f"{m[1]}new ((void *)({m[2]})) {t};",modified)
        yield render("\n".join(defs),modified)
    if kind=="construct" and not args and any(l.strip()=="{" for l in body.splitlines()):
        original=re.sub(r"\(void \*\)\(\(int\)arg0 \+ (0x[a-f0-9]+)\)",r"arg0 + \1",body)
        original=original.replace("(int)arg0 + ","arg0 + ")
        whole=owner_body(original,region)
        if whole:yield cpp_types(whole.replace("SceneOwner",label))


def main():
    ap=argparse.ArgumentParser();ap.add_argument("region");ap.add_argument("--jobs",type=int,default=2)
    args=ap.parse_args();reg=args.region;ms={m.name:m for m in modules(reg)};known=other_claims("")
    tables=json.loads((ROOT/"build"/f"classes-{reg}.json").read_text())
    all_vtables={m:{t["address"] for t in data["tables"]} for m,data in tables.items()}
    destruct={m:{t["methods"][0] for t in data["tables"] if t["methods"]} for m,data in tables.items()}
    ctor,cleanup=RUNTIMES[reg];candidates=defaultdict(dict)
    for p in (ROOT/"build/refine"/reg).glob("m2c*/*.json"):
        d=json.loads(p.read_text())
        for s in d["candidates"]:
            r=s["row"];mod=r[1];a=int(r[3],16)
            if (reg,mod,a) in known or r[5]<64:continue
            b=s["body"]
            if not re.search(r"\breturn\s+(?:arg0|a0|a1|param_1)\s*;",b):continue
            present={int(v,16) for v in re.findall(r"\btarget_([0-9a-f]{8})",b)}
            if "target_"+cleanup in b or a in destruct[mod]:kind="destruct"
            elif "target_"+ctor in b or present & (all_vtables[mod]|all_vtables["main"]):kind="construct"
            else:continue
            key=mod,a,kind
            canonical=b.replace(r[-1]+"(","current(",1),s.get("compact",False)
            old=candidates[key].get(canonical)
            if not old or s["score"]<old[0]["score"]:candidates[key][canonical]=(s,d["structs"])
    work=ROOT/"build/native-constructors"/reg;dest=ROOT/"src/native_constructors"/reg
    for p in (work,dest):p.mkdir(exist_ok=True,parents=True)
    mf=ROOT/"data/matches"/f"native_constructors_{reg}_matches.tsv";rows=list(csv.reader(mf.open(),delimiter="\t"))[1:] if mf.is_file() else []
    print(len(candidates),"candidate constructors and destructors",flush=True)
    def recover(item):
        (mod,a,kind),opts=item;label=f"{mod}_{a:08x}_{reg}_scene";seen=set()
        for s,h in sorted(opts.values(),key=lambda x:x[0]["score"])[:10]:
            row=tuple(s["row"]);mode=row[4];part=ms[mod];orig=part.data[a-part.base:a-part.base+row[5]]
            path=work/("mw_calls_typed_"+("size_" if s.get("compact") else "")+label+"_"+mode+".cpp")
            for text in sources(s,h,label,kind,reg):
                key=text,s.get("compact",False)
                if key in seen:continue
                seen.add(key)
                compiled=compile_cpp(path,text,mode)
                if not compiled:continue
                obj,src=compiled
                for name,fn in address_functions(obj).items():
                    if not name.startswith("_ZN"+str(len(label))+label+("C" if kind=="construct" else "D")):continue
                    if resolve_at(bind_runtime(name,fn),a)==orig:
                        (dest/path.name).write_text(src)
                        return row[:-1]+(name,)
    tasks=sorted(candidates.items(),key=lambda t:min(s["score"] for s,h in t[1].values()))
    with ThreadPoolExecutor(args.jobs) as pool:
        for r in pool.map(recover,tasks):
            if r and (reg,r[1],int(r[3],16)) not in other_claims(mf.name):
                rows.append(r)
                with mf.with_suffix(".tmp").open("w",newline="") as f:
                    w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerows(rows)
                mf.with_suffix(".tmp").replace(mf);print(r[1],r[3],r[5],flush=True)
if __name__=="__main__":main()

