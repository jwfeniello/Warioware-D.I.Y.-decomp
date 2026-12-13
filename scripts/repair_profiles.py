"""Verify source-level repairs under alternate Metrowerks optimizer profiles."""
import csv
import json
import re
import threading
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from cache_types import compile_group
from compiled_candidates import DEFINITION, extracts, recipe
from modules import ROOT, modules
from runtime_calls import bind_runtime
from sdk_matches import other_claims
from verify import BACKEND_PROFILES, resolve_at

def collect():
    entries=json.loads((ROOT/"build/usa-medium-wide-aligned.json").read_text())
    known=other_claims("")
    targets={};used=set()
    for e in entries:
        key=e["mod"],e["addr"]
        if ("usa",*key) in known:continue
        targets.setdefault(key,[]).append(e)
    for source in [*ROOT.glob("build/*-best.c"),*ROOT.glob("build/medium-*.c")]:
        content=source.read_text()
        for match in DEFINITION.finditer(content):
            name=match[1];mod,addr=name.split("_",2)[:2];key=mod,int(addr,16)
            if key in targets:
                opts=recipe(Path(targets[key][0]["file"]).stem)
                yield key,source,name,opts,True
    for key,group in targets.items():
        for e in group:
            source=(ROOT/e["file"]).with_suffix(".c");opts=recipe(source.stem)
            yield key,source,e["name"],opts,False

def attempt(job):
    key,source,name,opts,manual=job
    m=parts[key[0]];sym,mode,size,a=symbols[key]
    expected=m.data[a-m.base:a-m.base+size]
    donor=extracts(source,name)
    if not donor:return
    head,body=donor
    ident=f"{m.name}_{a:08x}_usa_optimizer_match"
    body=body.replace(name+"(",ident+"(",1)
    fingerprint=(key,head,body,opts)
    with lock:
        if fingerprint in tried or key in claimed:return
        tried.add(fingerprint)
    folder=ROOT/"build/profile-repairs"/str(threading.get_ident())
    folder.mkdir(parents=True,exist_ok=True)
    profiles=["unusedstores","lifetimes","copyprop","common","invariants","strength"]
    for base in ([opts,"typed_size_","typed_o2p_","typed_o2s_"] if manual else [opts]):
        for profile in profiles:
            flags=re.sub(r"backend_\w+_$","",base)+"backend_"+profile+"_"
            filename=f"mw_calls_{flags}{ident}_arm.c"
            path=folder/filename;obj=compile_group(path,head,{ident:body}).get(ident)
            if not obj or resolve_at(bind_runtime(ident,obj),a)!=expected:continue
            with lock:
                if key in claimed:return
                if ("usa",*key) not in other_claims(""):
                    (ROOT/"src/guided_codegen/usa"/filename).write_text(path.read_text())
                    with (ROOT/"data/matches"/"guided_codegen_usa_matches.tsv").open("a",newline="") as f:
                        csv.writer(f,delimiter="\t",lineterminator="\n").writerow(("usa",m.name,sym,hex(a),mode,size,ident))
                    print("matched",m.name,hex(a),size,profile,flush=True)
                claimed.add(key)
            return

if __name__=="__main__":
    parts={m.name:m for m in modules("usa")}
    symbols={(m.name,s[3]):s for m in parts.values() for s in m.symbols}
    lock=threading.Lock();claimed=set();tried=set()
    jobs=list(collect());print(len(jobs),"candidate sources",flush=True)
    with ThreadPoolExecutor(3) as pool:
        for i,_ in enumerate(pool.map(attempt,jobs),1):
            if i%50==0:print(i,"/",len(jobs),flush=True)
