"""Re-decompile with ds-decomp function boundaries, literal pools and caller prototypes."""
import argparse
import json
import os
import re
import subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from ida_combined import TYPES
from modules import ROOT,modules
from verify import match_rows

POOL=re.compile(r"^\.L_([a-f0-9]{8}):\s*\.(word|short|hword|byte)\s+([^;\n]+)",re.M)

def main(region,which,dwarf=False,jobs=3,names=False,virtual=False,records=False):
    parts=list(modules(region))
    known={(r["module"],int(r["address"],16)) for r in match_rows() if r["region"]==region}
    archived=ROOT/"build/ida-combined"/region
    out=ROOT/("build/ida-records" if records else "build/ida-class" if virtual else "build/ida-names" if names else "build/ida-dwarf" if dwarf else "build/ida-bounded")/region
    out.mkdir(parents=True,exist_ok=True)
    types=re.compile(r"\b("+"|".join(TYPES)+r")\b")
    prototypes={}
    for h in (ROOT/"build/m2c-sdkflow"/region).glob("*.h"):
        for line in h.read_text().splitlines():
            m=re.search(r"\b(func_\w+)\([^;]*\);$",line)
            if m:
                prototypes[m[1]]=types.sub(lambda x:TYPES[x[1]],line)
    if dwarf:
        from ghidra_types import verified_signatures
        from runtime_calls import runtime_signatures
        for h in (ROOT/"build/m2c-stackargs"/region).glob("*.h"):
            for line in h.read_text().splitlines():
                name=re.search(r"\b(func_\w+)\([^;]*\);$",line)
                if name:prototypes[name[1]]=types.sub(lambda x:TYPES[x[1]],line)
        for name,proto in (verified_signatures(region)|runtime_signatures(region)).items():
            prototypes[name]=types.sub(lambda x:TYPES[x[1]],proto)
    inferred={}
    if records:
        from ghidra_records import data,selected_defs
        recovered,definitions=data(region)
        prototypes.update({n:types.sub(lambda x:TYPES[x[1]],v) for n,v in recovered.items()})
    if virtual:
        from virtual_prototypes import infer
        inferred=infer(region)
        prototypes.update({n:types.sub(lambda x:TYPES[x[1]],e["signature"]) for n,e in inferred.items()})
    def one(m):
        base=out/m.name
        if base.with_suffix(".c").exists():
            return
        targets=parts[:3] if m.name=="main" else [m]
        rows=[(a,n,s,mode,sub.name) for sub in targets for n,mode,s,a in sub.symbols
              if a>=0x02000800 or a<0x02000000]
        job=json.loads((archived/(m.name+".json")).read_text())
        for sub in ([*parts[:3],m] if m.name!="main" else targets):
            for name,mode,size,addr in sub.symbols:
                if name in prototypes:
                    job["signatures"][str(addr)]=prototypes[name]
        job["bounds"]=sorted((a,a+s) for a,n,s,mode,mod in rows)
        job["export"]=sorted(a for a,n,s,mode,mod in rows if (mod,a) not in known)
        if virtual:
            from sdk_matches import references
            from bisect import bisect_left
            visible={a for sub in [*parts[:3],m] for n,_,_,a in sub.symbols if n in inferred}
            interesting=set()
            for sub in targets:
                sites=sorted(i for i,(op,destaddr,*_) in references(region,sub.name).items() if destaddr in visible and ("call" in op or "branch" in op))
                for n,_,size,a in sub.symbols:
                    ix=bisect_left(sites,a)
                    if n in inferred or ix<len(sites) and sites[ix]<a+size:interesting.add(a)
            job["export"]=sorted(set(job["export"]) & interesting)
            if not job["export"]:return
        pools={}
        for sub in targets:
            for p in (ROOT/"build/m2c"/region).glob(sub.name+"-*.s"):
                for addr,kind,values in POOL.findall(p.read_text()):
                    unit={"word":4,"hword":2,"short":2,"byte":1}[kind]
                    pools[int(addr,16)]=(len(values.split(","))*unit,unit)
        job["export_names"]=names
        if records:
            heads=selected_defs(definitions,"\n".join(job["signatures"].values()))
            header="\n".join(heads)
            base.with_suffix(".records.h").write_text(header)
            job["record_declarations"]=types.sub(lambda x:TYPES[x[1]],header)
        job["pools"]=[(a,s,w) for a,(s,w) in sorted(pools.items())]
        base.with_suffix(".json").write_text(json.dumps(job))
        exe=r"C:\Program Files\IDA Professional 9.5\idat.exe"
        subprocess.run([exe,"-A","-c","-L"+str(base.with_suffix(".log")),"-o"+str(base.with_suffix(".i64")),
                        "-S"+str(ROOT/"scripts/ida_typed_export.py"),str(archived/(m.name+".elf"))],
                       env=dict(os.environ,WWDIY_EXPORT=str(base)),check=True)
        if not base.with_suffix(".c").exists():
            raise RuntimeError("IDA export failed for "+m.name)
        print(m.name,len(job["export"]),"requested functions",flush=True)
    modules_to_run=[parts[0],*parts[3:]]
    if which:
        modules_to_run=[m for m in modules_to_run if m.name in which]
    with ThreadPoolExecutor(jobs) as pool:
        list(pool.map(one,modules_to_run))

if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("region",choices=["usa","eur"])
    p.add_argument("--only",nargs="+")
    p.add_argument("--dwarf",action="store_true")
    p.add_argument("--jobs",type=int,default=3)
    p.add_argument("--names",action="store_true")
    p.add_argument("--virtual",action="store_true")
    p.add_argument("--records",action="store_true")
    args=p.parse_args()
    main(args.region,args.only,args.dwarf or args.names or args.virtual or args.records,args.jobs,args.names or args.virtual or args.records,args.virtual,args.records)

