"""Export additional C listings using angr's static ARM decompiler on the local game ELF."""
import argparse
import hashlib
import json
import logging
import re
from pathlib import Path
from modules import ROOT, modules
from sdk_matches import other_claims

def export(region, mod, addresses, minimum, maximum):
    import angr
    from angr.sim_type import parse_signature
    logging.getLogger("angr").setLevel(logging.ERROR)
    logging.getLogger("cle").setLevel(logging.ERROR)
    parts={m.name:m for m in modules(region)}
    part=parts[mod]
    arch_name="main" if mod in ("main","itcm","dtcm") else mod
    archive=ROOT/"build/ida-combined"/region
    project=angr.Project(str(archive/(arch_name+".elf")),auto_load_libs=False)
    known=other_claims("")
    dest=ROOT/"build/angr"/region/mod
    dest.mkdir(exist_ok=True,parents=True)
    todo=[(n,mode,size,a) for n,mode,size,a in part.symbols
          if (not addresses or a in addresses) and (addresses or (region,mod,a) not in known)
          and minimum<=size<=maximum and not (dest/f"{a:08x}.c").is_file()]
    if not todo:return
    ranges=[(a,a+size) for _,mode,size,a in part.symbols]
    starts=[a|int(mode=="thumb") for _,mode,size,a in part.symbols]
    cfg=project.analyses.CFGFast(regions=ranges,function_starts=starts,normalize=True,
        symbols=False,start_at_entry=False,function_prologues=False,
        force_complete_scan=False,force_smart_scan=False,show_progressbar=False)
    print(mod,"CFG ready",len(cfg.kb.functions),"functions",flush=True)
    tables=[archive/(arch_name+".json"),ROOT/"build/ida-names"/region/(arch_name+".json")]
    records={}
    for f in tables:
        if f.exists():records.update(json.loads(f.read_text()).get("signatures",{}))
    symbols={a|int(mode=="thumb"):n for m in [parts["main"],parts["itcm"],parts["dtcm"],part]
             for n,mode,size,a in m.symbols}
    count=0
    for a,func in cfg.kb.functions.items():
        n=symbols.get(a)
        if n:func.name=n
        sig=records.get(str(a&~1))
        if sig:
            sig=re.sub(r"\b(?:u32|s32|M2C_UNK)\b","int",sig)
            try:
                func.prototype=parse_signature(sig).with_arch(project.arch)
                func.calling_convention=project.factory.cc()
                count+=1
            except Exception:pass
    print(mod,count,"signatures",len(todo),"requested",flush=True)
    failures=[]
    for n,mode,size,a in sorted(todo,key=lambda row:row[2]):
        func=cfg.kb.functions.get(a|int(mode=="thumb"))
        if func is None:continue
        try:
            decomp=project.analyses.Decompiler(func,cfg=cfg.model)
            if not decomp.codegen:continue
            text=decomp.codegen.text
            temp=dest/f"{a:08x}.tmp";temp.write_text(text,encoding="utf8");temp.replace(dest/f"{a:08x}.c")
        except Exception as e:
            failures.append([hex(a),str(e)])
    (dest/"errors.json").write_text(json.dumps(failures,indent=2))
    print(mod,len(list(dest.glob("*.c"))),"listings",flush=True)

if __name__=="__main__":
    p=argparse.ArgumentParser();p.add_argument("region");p.add_argument("modules",nargs="+")
    p.add_argument("--address",nargs="+",type=lambda s:int(s,16));p.add_argument("--min-size",type=int,default=20)
    p.add_argument("--max-size",type=int,default=16384);args=p.parse_args()
    for m in args.modules:export(args.region,m,set(args.address or []),args.min_size,args.max_size)

