"""Compare installed CodeWarrior releases on identical, already verified gameplay source."""
import argparse
from collections import Counter,defaultdict
from concurrent.futures import ThreadPoolExecutor
import json
import re
import os
from pathlib import Path
import subprocess
from modules import ROOT,modules
from runtime_calls import bind_runtime
from verify import address_functions,backend_flags,match_rows,mw_optimization,mw_version,resolve_at


def main():
    ap=argparse.ArgumentParser();ap.add_argument("--jobs",type=int,default=2);ap.add_argument("--limit",type=int,default=36)
    ap.add_argument("--optimization",action="store_true",help="compare optimization levels using the same recovered gameplay source")
    args=ap.parse_args();reg="usa";cw=ROOT/"tools/cw/mwccarm";work=ROOT/"build/compiler-attribution";work.mkdir(exist_ok=True)
    if args.optimization:
        work=ROOT/"build/optimization-attribution";work.mkdir(exist_ok=True)
    catalog={r["implementation"]:r for r in match_rows() if r["region"]==reg and int(r["size"])>=128}
    parts={m.name:m for m in modules(reg)}
    available=[]
    folders=["source_corrections","global_methods","object_expressions","angr","destructor_pairs","inline_objects","line_matches","ghidra_dwarf_proto","local_forms"]
    if args.optimization:folders+=["backend","linear_gameplay","hybrid","ghidra_dwarf_records_proto_relocated","virtual_cpp"]
    for folder in folders:
        for path in (ROOT/"src"/folder/reg).glob("mw_*"):
            if path.suffix not in (".c",".cpp"):continue
            text=path.read_text(errors="replace")
            candidates={m.group() for m in re.finditer(r"\b(?:ov\d+|main|itcm)_[0-9a-f]{8}_usa_\w+(?=\s*\()",text)} & catalog.keys()
            if len(candidates)!=1:continue
            ident=candidates.pop();row=catalog[ident];a=int(row["address"],16);p=parts[row["module"]]
            available.append((int(row["size"]),row["module"],ident,path,row["mode"],a,p.data[a-p.base:a-p.base+int(row["size"])]))
    counts=Counter();selected=[]
    for item in sorted(available,key=lambda v:-v[0]):
        size,mod,ident,path,*_=item
        if counts[mod]>=3 or any(t[2]==ident for t in selected):continue
        counts[mod]+=1;selected.append(item)
        if len(selected)>=args.limit:break
    versions=[p.parent.relative_to(cw).as_posix() for p in sorted(cw.rglob("mwccarm.exe"))]
    if args.optimization:versions=["-O4,p","-O4,s","-O2,p","-O3,p","-O2,s","-O1,p"]
    env=dict(os.environ,LM_LICENSE_FILE=str(cw/"license.dat"))
    def run(task):
        v,(n,mod,ident,source,mode,a,orig)=task
        out=work/(v.lstrip("-").replace(",","").replace("/","_")+"_"+ident+".o")
        cc=mw_version(source.name) if args.optimization else v
        flag=v if args.optimization else mw_optimization(source.name)
        cmd=[cw/cc/"mwccarm.exe","-proc","arm946e","-lang","c++" if source.suffix==".cpp" else "c99","-enum","int","-interworking",flag]
        if "_typed_" in source.name:cmd+=["-gccext,on","-char","signed","-inline","on,noauto"]
        cmd+=backend_flags(source.name)
        if mode=="thumb":cmd.append("-thumb")
        proc=subprocess.run([*cmd,"-c",source,"-o",out],env=env,capture_output=True)
        if proc.returncode:return ident,v,"compile_error"
        obj=address_functions(out).get(ident)
        if not obj:return ident,v,"no_symbol"
        return ident,v,"exact" if resolve_at(bind_runtime(ident,obj),a)==orig else "different"
    results=defaultdict(dict)
    print(len(selected),"functions",sum(t[0] for t in selected),"bytes across",len(counts),"modules;",len(versions),"optimization settings" if args.optimization else "compiler versions",flush=True)
    with ThreadPoolExecutor(args.jobs) as pool:
        for name,v,status in pool.map(run,((v,t) for t in selected for v in versions)):results[name][v]=status
    original={t[2]:mw_optimization(t[3].name) if args.optimization else mw_version(t[3].name) for t in selected}
    eligible={k:v for k,v in results.items() if v[original[k]]=="exact"}
    report={"functions":[{"name":t[2],"source":t[3].relative_to(ROOT).as_posix(),"module":t[1],"bytes":t[0],"reproduced_baseline":t[2] in eligible,"outcomes":results[t[2]]} for t in selected]}
    (work/"report.json").write_text(json.dumps(report,indent=2))
    print("Verified control functions",len(eligible),flush=True)
    for v in versions:print(v,dict(Counter(x[v] for x in eligible.values())),flush=True)
if __name__=="__main__":main()

