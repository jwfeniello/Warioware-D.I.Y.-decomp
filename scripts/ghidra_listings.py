"""Export Ghidra listings using the existing DS section boundaries and inferred call signatures."""
import argparse
import json
import os
import re
import subprocess
import struct
from concurrent.futures import ThreadPoolExecutor
from modules import ROOT,modules
from analysis_elf import make_elf
from ida_combined import split
from verify import match_rows

def export(region,names,jobs,stack=False,infer=False,dwarf=False,preserve=False,switches=False,records=False,interproc=False):
    ghidra=next((ROOT/"tools/ghidra").glob("*/support/analyzeHeadless.bat"))
    jdk=next((ROOT/"tools/java").glob("*/bin/java.exe")).parents[1]
    env=dict(os.environ,JAVA_HOME=str(jdk),PATH=str(jdk/"bin")+os.pathsep+os.environ["PATH"])
    parts={m.name:m for m in modules(region)}
    shared=[parts[n] for n in ("main","itcm","dtcm")]
    claimed={(r["module"],int(r["address"],16)) for r in match_rows() if r["region"]==region}
    contexts=ROOT/"build/m2c-context"/region
    shared_json=contexts/"shared.json"
    base=json.loads(shared_json.read_text()) if shared_json.exists() else {}
    stack_types={}
    if not base or stack or dwarf:
        for header in sorted((ROOT/"build/m2c-stackargs"/region).glob("*.h")):
            for line in header.read_text().splitlines():
                match=re.search(r"\b(func_(?:ov\d+_)?[0-9a-f]{8})\([^;]*\);$",line)
                if match:stack_types[match[1]]=line
        if not base:base.update(stack_types)
    if infer or dwarf:
        from ghidra_types import verified_signatures
        verified=verified_signatures(region)
    folder="ghidra-dwarf" if dwarf else "ghidra-infer" if infer else "ghidra-stack" if stack else "ghidra"
    out=ROOT/"build"/(folder+("-records" if records else "")+("-interproc" if interproc else "")+("-preserve" if preserve else "")+("-switches" if switches else ""))/region
    out.mkdir(parents=True,exist_ok=True)
    def one(name):
        part=parts[name]
        modules_here=shared if name=="main" else [*shared,part]
        job=out/name
        text=job.with_suffix(".c")
        if text.is_file():return
        elf=job.with_suffix(".elf")
        lines=[];overrides=[]
        types=dict(base)
        for m in modules_here:
            path=contexts/(m.name+".json")
            if path.is_file():types.update(json.loads(path.read_text()))
        if stack or infer or dwarf:
            if infer:types=dict(verified)
            else:types.update(stack_types)
            from runtime_calls import HELPERS
            for helper,t in (("_s32_div_f","s32"),("_u32_div_f","u32")):
                fn=f"func_{HELPERS[helper][region=='eur']:08x}"
                types[fn]=f"u64 {fn}({t}, {t});"
        if dwarf:
            from runtime_calls import runtime_signatures
            types.update(verified);types.update(runtime_signatures(region))
        if records:
            from ghidra_records import data,exchange
            types.update(data(region,interproc)[0])
            relevant={sym for m in modules_here for sym,_,_,_ in m.symbols}
            exchange(job,region,[types[s] for s in relevant if s in types],interproc)
        for m in modules_here:
            for sym,mode,size,address in m.symbols:
                selected=(name=="main" or name==m.name) and (m.name,address) not in claimed
                if selected and switches:
                    from stack_objects import dispatches
                    off=address-m.base
                    words=[v[0] for v in struct.iter_unpack("<I",m.data[off:off+size//4*4])] if mode=="arm" else []
                    tables=list(dispatches(words))
                    selected=bool(tables)
                    overrides.extend(f"{address:08x} {address+4*i:08x} {count}" for i,count in tables)
                proto=types.get(sym,"")
                match=re.fullmatch(r"(.+?)\s*\b"+re.escape(sym)+r"\((.*)\);",proto)
                ret=match[1].strip() if match else ""
                args=",".join(x.strip() for x in match[2].split(",")) if match else ""
                lines.append(f"{address:08x}\t{mode}\t{size}\t{sym}\t{int(selected)}\t{ret}\t{args}")
        job.with_suffix(".tsv").write_text("\n".join(lines)+"\n")
        if switches:job.with_suffix(".tsv.jumps").write_text("\n".join(overrides)+"\n")
        make_elf(elf,[s for m in modules_here for s in split(region,m)],0x02000800)
        staged=job.with_suffix(".pending.c")
        command=[str(ghidra),str(out),name+"-analysis","-import",str(elf),"-processor","ARM:LE:32:v5t","-noanalysis","-deleteProject",
                 "-scriptPath",str(ROOT/"scripts/ghidra"),"-postScript","ExportWarioFunctions.java",
                 str(job.with_suffix(".tsv")),str(staged),"infer" if infer else "stack" if stack or dwarf else "default","preserve" if preserve else "default","-max-cpu","2"]
        with job.with_suffix(".log").open("w") as log:
            result=subprocess.run(command,cwd=ROOT,env=env,stdout=log,stderr=subprocess.STDOUT)
        log=job.with_suffix(".log").read_text(errors="replace")
        if result.returncode or "WWDIY_EXPORTED" not in log or not staged.is_file():
            raise RuntimeError(f"Ghidra export failed for {name}: {log[-1100:]}")
        staged.replace(text)
        print(name,re.search(r"WWDIY_EXPORTED[^\n]*",log)[0],flush=True)
    with ThreadPoolExecutor(jobs) as pool:
        list(pool.map(one,names or [m.name for m in parts.values() if m.name not in ("itcm","dtcm")]))
if __name__=="__main__":
    parser=argparse.ArgumentParser()
    parser.add_argument("region",choices=("usa","eur"));parser.add_argument("modules",nargs="*")
    parser.add_argument("--jobs",type=int,default=1)
    parser.add_argument("--stack",action="store_true",help="use signatures recovered with stack-argument analysis")
    parser.add_argument("--infer",action="store_true",help="infer unverified calling conventions from the call graph")
    parser.add_argument("--dwarf",action="store_true",help="combine compiler-resolved SDK types with recovered stack signatures")
    parser.add_argument("--preserve",action="store_true")
    parser.add_argument("--switches",action="store_true")
    parser.add_argument("--records",action="store_true")
    parser.add_argument("--interproc",action="store_true")
    args=parser.parse_args();export(args.region,args.modules,args.jobs,args.stack,args.infer,args.dwarf,args.preserve,args.switches,args.records or args.interproc,args.interproc)
