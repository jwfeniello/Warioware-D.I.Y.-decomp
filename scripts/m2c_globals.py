"""Supply m2c with data declarations supported by retail scalar and array accesses."""
import argparse
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import re
from m2c_listings import FUNCTION,decompile
from modules import ROOT,modules
from retail_access import accesses
from sdk_matches import other_claims
from global_pointers import pointer_uses,pointer_decl

SYMBOL=re.compile(r"\b(data_(?:ov\d+_)?([0-9a-f]{8}))\b")


def declaration(name,indexed,absolute):
    if indexed:
        widths={int(t[1:]) for t,stride in indexed}
        strides={s for _,s in indexed}
        if len(widths)!=1 or len(strides)!=1:return
        width=widths.pop()
        if width//8!=next(iter(strides)):return f"extern u8 {name}[];"
        signed=any(t.startswith("s") for t,_ in indexed)
        return f"extern {'s' if signed else 'u'}{width} {name}[];"
    if absolute in ({1},{2}):
        return f"extern u{next(iter(absolute))*8} {name};"


def main():
    parser=argparse.ArgumentParser()
    parser.add_argument("region",choices=("usa","eur"))
    parser.add_argument("--jobs",type=int,default=3)
    parser.add_argument("--pointers",action="store_true")
    args=parser.parse_args();reg=args.region
    src=ROOT/"build/m2c-stackargs"/reg;out=ROOT/"build"/("m2c-pointers" if args.pointers else "m2c-globals")/reg
    out.mkdir(parents=True,exist_ok=True)
    parts={m.name:m for m in modules(reg)}
    maps={k:{sym:(a,mode,n) for sym,mode,n,a in mod.symbols} for k,mod in parts.items()}
    known=other_claims("")
    idx=defaultdict(set);direct=defaultdict(set);indirect=defaultdict(set);units={}
    for path in sorted(src.glob("*.s")):
        module=path.stem.split("-")[0];part=parts[module]
        groups=[]
        for hit in FUNCTION.finditer(path.read_text()):
            args_=maps[module].get(hit[1])
            if not args_:continue
            a,mode,n=args_;names=dict(SYMBOL.findall(hit[0]))
            if not names:continue
            if (reg,module,a) not in known:groups.append((hit[0],names))
            off=a-part.base;binary=part.data[off:off+n]
            indexed=accesses(binary,a,mode,True)
            scalar=accesses(binary,a,mode)
            ptrs=pointer_uses(binary,a,mode) if args.pointers else {}
            for name,numeric in names.items():
                addr=int(numeric,16)
                if addr in indexed:idx[name].add(indexed[addr])
                if addr in scalar:direct[name].add(scalar[addr])
                if addr in ptrs:indirect[name].update(ptrs[addr])
        if groups:units[path]=groups
    decls={name:d for name in idx.keys()|direct.keys() if (d:=declaration(name,idx.get(name),direct.get(name)))}
    structs={};pointer_names=set()
    for name,uses in indirect.items():
        if name in idx:continue
        decl=pointer_decl(name,uses)
        if decl:
            definition,decls[name]=decl;pointer_names.add(name)
            if definition:structs[name]=definition
    tasks=[];total=0
    for path,groups in units.items():
        eligible=pointer_names if args.pointers else decls.keys()
        selected=[(body,ns) for body,ns in groups if eligible&ns.keys()]
        if not selected:continue
        dest=out/path.name
        refs=set().union(*(ns.keys() for _,ns in selected))&decls.keys()
        definitions=[structs[x] for x in sorted(refs&structs.keys())]
        context=path.with_suffix(".h").read_text()+"\n"+"\n".join(definitions+[decls[x] for x in sorted(refs)])+"\n"
        asm=".syntax unified\n.text\n"+"\n\n".join(body for body,_ in selected)+"\n"
        header=dest.with_suffix(".h")
        if not dest.exists() or dest.read_text()!=asm or not header.exists() or header.read_text()!=context:
            dest.write_text(asm);header.write_text(context);dest.with_suffix(".c").unlink(missing_ok=True)
        tasks.append(dest);total+=len(selected)
    print(len(decls),"typed globals,",total,"unmatched callers in",len(tasks),"units",flush=True)
    with ThreadPoolExecutor(args.jobs) as pool:
        for i,_ in enumerate(pool.map(decompile,tasks),1):
            if i%20==0 or i==len(tasks):print(i,"/",len(tasks),flush=True)


if __name__=="__main__":main()

