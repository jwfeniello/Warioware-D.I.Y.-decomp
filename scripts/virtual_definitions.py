"""Test C++ member definitions at virtual-method addresses recovered from retail vtables."""
import argparse
import csv
import json
import re
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from cpp_types import compile_cpp,cpp_types
from m2c_matches import COLUMNS,emit
from modules import ROOT,modules
from runtime_calls import bind_runtime
from sdk_matches import other_claims
from verify import address_functions,resolve_at
from compiler_feedback import opt_tag


def source(s,headers,ident,inherit=False):
    body=s["body"];old=s["row"][-1]
    signature,sep,stmts=body.partition("{")
    if not sep:return
    sig=re.fullmatch(r"\s*([\w *]+?)\s*\b"+old+r"\(([^()]*)\)\s*",signature,re.S)
    if not sig:return
    ret=sig[1].strip();args=[a.strip() for a in sig[2].split(",")]
    params=[re.fullmatch(r"([\w *]+?)\s*\b([A-Za-z_]\w*)",a) for a in args]
    if not all(params):return
    typ,root=params[0].groups()
    if root not in ("arg0","a1","param_1") or not stmts.count(root):return
    cls="GameObject_"+ident
    decls=set()
    for d in s["decls"]:
        if d.startswith("extern "):d='extern "C" '+d[7:]
        elif re.search(r"\btarget_[0-9a-f]{8}(?:_a\d+)?\(",d):d='extern "C" '+d
        decls.add(d.replace("();","(...);"))
    headers=[t for t in headers if t.strip() not in ("typedef int bool;","typedef _Bool bool;","#define true 1","#define false 0")]
    peer=", ".join(args[1:]) or "void"
    names=", ".join(p[2] for p in params[1:])
    entry=f'extern "C" {ret} {ident}('+", ".join(args)+")"
    pre=f"struct {cls} {{ {ret} update({peer}); }};\n"
    method=f"inline {ret} {cls}::update({peer}) {{\n    {typ} {root}=({typ})this;\n"+stmts
    if inherit:
        parent=re.fullmatch(r"(?:struct\s+)?(Data_\w+)\s*\*",typ.strip())
        if not parent:return
        pre=f"struct {cls} : {parent[1]} {{ {ret} update({peer}); }};\n"
        stmts=re.sub(r"\b"+root+r"\b","this",stmts)
        method=f"inline {ret} {cls}::update({peer}) {{\n"+stmts
    restoring=entry+" {\n    "+("return " if ret!="void" else "")+f"(({cls} *){root})->update({names});\n}}"
    text=pre+method+"\n"+restoring
    return cpp_types(emit(headers,{ident:(s["row"],text,decls,b"")})[0])


def main():
    ap=argparse.ArgumentParser();ap.add_argument("region");ap.add_argument("--jobs",type=int,default=2)
    ap.add_argument("--threshold",type=float,default=.35)
    ap.add_argument("--records",action="store_true",help="recover methods on typed gameplay objects")
    args=ap.parse_args();reg=args.region;ms={m.name:m for m in modules(reg)}
    tables=json.loads((ROOT/"build"/f"classes-{reg}.json").read_text())
    virtual={m:{a&~1 for t in data["tables"] for a in t["methods"][1:]} for m,data in tables.items()}
    family="record_definitions" if args.records else "virtual_definitions"
    mf=ROOT/"data/matches"/f"{family}_{reg}_matches.tsv";known=other_claims("")
    rows=list(csv.reader(mf.open(),delimiter="\t"))[1:] if mf.exists() else []
    candidates=defaultdict(dict);work=ROOT/"build/virtual-definitions"/reg;dest=ROOT/"src/virtual_definitions"/reg
    for p in (work,dest):p.mkdir(parents=True,exist_ok=True)
    for file in (ROOT/"build/refine"/reg).glob("*/*.json"):
        doc=json.loads(file.read_text())
        for s in doc["candidates"]:
            r=s["row"];m=r[1];a=int(r[3],16)
            eligible="(struct Data_" in s["body"].partition("{")[0] if args.records else a in virtual.get(m,())
            if (reg,m,a) in known or not eligible or s["score"]>args.threshold:continue
            key=s["body"].replace(r[-1]+"(","routine(",1),opt_tag(s)
            v=candidates[m,a];old=v.get(key)
            if old is None or old[0]["score"]>s["score"]:v[key]=(s,doc["structs"])
    print(len(candidates),"unmatched methods with source candidates",flush=True)
    def recover(item):
        (m,a),choices=item;ident=f"{m}_{a:08x}_{reg}_"+("record_member" if args.records else "virtual_member");mod=ms[m]
        for s,hs in sorted(choices.values(),key=lambda e:e[0]["score"])[:7]:
            row=tuple(s["row"]);mode=row[4];off=a-mod.base;want=mod.data[off:off+row[5]]
            text=source(s,hs,ident,args.records)
            if not text:continue
            file=work/("mw_calls_typed_"+opt_tag(s)+ident+"_"+mode+".cpp")
            result=compile_cpp(file,text,mode)
            if not result:continue
            fn=address_functions(result[0]).get(ident)
            if fn and resolve_at(bind_runtime(ident,fn),a)==want:
                (dest/file.name).write_text(result[1]);return row[:-1]+(ident,)
    with ThreadPoolExecutor(args.jobs) as pool:
        tasks=sorted(candidates.items(),key=lambda e:min(s["score"] for s,h in e[1].values()))
        for r in pool.map(recover,tasks):
            if r and (reg,r[1],int(r[3],16)) not in other_claims(mf.name):
                rows.append(r)
                with mf.with_suffix(".tmp").open("w",newline="") as out:
                    w=csv.writer(out,delimiter="\t");w.writerow(COLUMNS);w.writerows(rows)
                mf.with_suffix(".tmp").replace(mf);print(r[1],r[3],r[5],flush=True)


if __name__=="__main__":main()

