"""Compare same-name SDK functions with the original's ARM operations and data layout."""
import argparse
import difflib
import json
import re
import struct
from collections import defaultdict
from pathlib import Path
import capstone
from modules import ROOT,modules
from sdk_objects import SDKROOT
from sdk_matches import references,bind
from verify import address_functions,match_rows,resolve_at

def named_targets(region):
    mods={m.name:m for m in modules(region)}
    sizes={(m.name,a):(mode,size) for m in mods.values() for _,mode,size,a in m.symbols}
    claimed={(r["module"],int(r["address"],16)) for r in match_rows() if r["region"]==region}
    out=defaultdict(set)
    for tag in ("sdk","gamespy"):
        p=ROOT/"data"/(tag+"_sources.json")
        if not p.exists():continue
        for k,v in json.loads(p.read_text()).items():
            if "_"+region+"_" not in k:continue
            mod=k.split("_")[0]
            for sym,a in v["bindings"].items():
                if not re.fullmatch(r"[A-Za-z_]\w*",sym):continue
                for m in dict.fromkeys((mod,"main","itcm","dtcm")):
                    key=m,a&~1
                    if key in sizes:
                        if key not in claimed:
                            out[key].add(sym)
                        break
    return mods,sizes,out

def words(data,addr,literals):
    md=capstone.Cs(capstone.CS_ARCH_ARM,capstone.CS_MODE_ARM)
    result=[]
    for i in range(0,len(data),4):
        if i in literals:
            result.append("literal")
            continue
        x=next(md.disasm(data[i:i+4],addr+i,count=1),None)
        if not x:
            result.append("data")
        elif x.mnemonic.startswith("b") and x.op_str.startswith("#"):
            result.append(x.mnemonic)
        elif "[pc," in x.op_str:
            result.append(x.mnemonic+" "+x.op_str.split(", [pc,")[0]+" [pool]")
        else:
            result.append(x.mnemonic+" "+x.op_str)
    return result

def main():
    p=argparse.ArgumentParser()
    p.add_argument("region")
    p.add_argument("--library",default="GameSpy")
    p.add_argument("--diff")
    p.add_argument("--fingerprints",action="store_true",help="inspect the best saved object at each candidate address")
    p.add_argument("--bindings",action="store_true",help="check each compiler relocation against the original reference")
    args=p.parse_args()
    if args.fingerprints:
        candidates=json.loads((ROOT/"build"/f"fingerprints-{args.library}-{args.region}.json").read_text())
        mods={m.name:m for m in modules(args.region)}
        for row in candidates:
            if args.diff and row["name"] not in args.diff.split(","):
                continue
            address=int(row["address"],0)
            mod=mods[row["module"]]
            data=mod.data[address-mod.base:address-mod.base+row["size"]]
            obj,relocs=address_functions(ROOT/row["file"])[row["name"]]
            refs=references(args.region,mod.name)
            orig=words(data,address,{i for i in range(0,len(data),4) if refs.get(address+i,(None,))[0]=="load"})
            source=words(obj,address,{i for i,t,_,_ in relocs if t==2})
            print(row["name"],row["address"],row["file"])
            if args.bindings:
                bound=bind((obj,relocs),address,refs)
                if bound:
                    compiled=resolve_at(bound[0],address)
                    print("fully bound; exact bytes:",compiled==data)
                    if compiled and len(compiled)==len(data):
                        for i in range(0,len(data),4):
                            if compiled[i:i+4]!=data[i:i+4]:
                                print(hex(i),compiled[i:i+4].hex(),"=>",data[i:i+4].hex())
                else:
                    for i,t,s,add in relocs:
                        print(hex(i),t,s,add,refs.get(address+i),data[i:i+4].hex())
            for op,i,j,k,l in difflib.SequenceMatcher(None,source,orig,autojunk=False).get_opcodes():
                if op!="equal":
                    print(hex(4*i),hex(4*k),source[i:j][:6],"=>",orig[k:l][:6])
        return
    mods,sizes,targets=named_targets(args.region)
    byname=defaultdict(list)
    for k,names in targets.items():
        mode,size=sizes[k]
        if mode!="arm" or size<100:continue
        for n in names:
            byname[n].append(k)
    best={}
    originals={}
    seen=set()
    for file in sorted(SDKROOT.glob(f"*/arm/{args.library}/**/*.o")):
        objs=address_functions(file)
        for name in objs.keys()&byname.keys():
            if args.diff is not None and name!=args.diff:continue
            b,rel=objs[name]
            for module,a in byname[name]:
                k=name,module,a
                sig=k,b
                if sig in seen:continue
                seen.add(sig)
                size=sizes[module,a][1]
                if abs(size-len(b))>max(100,round(size*0.22)):continue
                if k not in originals:
                    mod=mods[module];raw=mod.data[a-mod.base:a-mod.base+size]
                    r=references(args.region,module)
                    lit={i for i in range(0,size,4) if r.get(a+i,(None,))[0]=="load"}
                    originals[k]=words(raw,a,lit)
                orig=originals[k]
                cooked=words(b,a,{o for o,t,_,_ in rel if t==2})
                matcher=difflib.SequenceMatcher(None,cooked,orig,autojunk=False)
                score=matcher.ratio()
                if k not in best or score>best[k][0]:
                    best[k]=(score,file,len(b),cooked)
    report=[]
    for (name,module,a),(sc,file,size,src) in sorted(best.items(),key=lambda item:-item[1][0]):
        r=dict(name=name,module=module,address=hex(a),size=sizes[module,a][1],compiled=size,score=round(sc,5),file=file.relative_to(ROOT).as_posix())
        report.append(r)
        if args.diff:
            rhs=originals[name,module,a]
            print(r)
            for op,i,j,k,l in difflib.SequenceMatcher(None,src,rhs,autojunk=False).get_opcodes():
                if op!="equal":
                    print(hex(i*4),hex(k*4),src[i:j][:5],"=>",rhs[k:l][:5])
    if not args.diff:
        dest=ROOT/"build"/f"near-{args.library}-{args.region}.json"
        dest.write_text(json.dumps(report,indent=2))
        print(len(report),"named candidates")
        for row in report[:25]:print(row["name"],row["size"],row["score"],row["compiled"])
if __name__=="__main__":
    main()
