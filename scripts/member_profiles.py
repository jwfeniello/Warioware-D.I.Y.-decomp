"""Try the installed shipping ARM compilers on recovered C++ initializer sources."""
import argparse
import csv
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from modules import ROOT, modules
from sdk_matches import COLUMNS
from verify import address_functions,compile_c,match_rows,resolve_at
from refine_matches import distance

def main(region,jobs):
    directory=ROOT/"build/member-initializers"/region
    work=ROOT/"build/member-profiles"/region
    work.mkdir(parents=True,exist_ok=True)
    out=ROOT/"src/member_initializers"/region
    out.mkdir(parents=True,exist_ok=True)
    manifest=ROOT/"data/matches"/f"member_profiles_{region}_matches.tsv"
    mods={m.name:m for m in modules(region)}
    claimed={(r["region"],r["module"],int(r["address"],16)) for r in match_rows()}
    groups=defaultdict(list)
    for path in directory.glob("*.cpp"):
        _,_,mod,addr,reg,*_=path.stem.split("_")
        if (reg,mod,int(addr,16)) not in claimed:
            groups[mod,int(addr,16)].append(path)
    def try_group(arg):
        (module,address),files=arg
        mod=mods[module]
        symbol,mode,size,_=next(x for x in mod.symbols if x[3]==address)
        want=mod.data[address-mod.base:address-mod.base+size]
        scored=[]
        for path in files:
            obj=path.with_suffix(".o")
            if obj.is_file():
                ident,(data,refs)=next(iter(address_functions(obj).items()))
                code=resolve_at((data,refs),address)
                if code:
                    scored.append((distance(code,want,mode),path))
        ranked=sorted(scored)
        seen=set()
        sources=[]
        for score,path in ranked:
            text=path.read_text()
            if text in seen:
                continue
            seen.add(text)
            sources.append((path,text))
        ident=f"{module}_{address:08x}_{region}_member_profile"
        old=f"{module}_{address:08x}_{region}_member_init"
        for version in ("sp2p4","sp1p5","dsi12","cw12"):
            for form in ("","size_"):
                if version=="sp2p4" and not form:
                    continue
                for origin,source in sources[:18]:
                    path=work/f"mw_calls_{version}_{form}{ident}_arm.cpp"
                    source=source.replace(old+"(",ident+"(",1)
                    path.write_text(source)
                    try:
                        obj=compile_c(path,mode,path.with_suffix(".o"),quiet=True)
                    except Exception:
                        continue
                    entry=address_functions(obj).get(ident)
                    if entry and resolve_at(entry,address)==want:
                        (out/path.name).write_text(source)
                        return (region,module,symbol,hex(address),mode,size,ident)
    rows=[]
    if manifest.is_file():
        with manifest.open() as f:
            rows=list(csv.reader(f,delimiter="\t"))[1:]
    tasks=sorted(groups.items(),key=lambda x:-len(x[1]))
    with ThreadPoolExecutor(jobs) as pool:
        for i,result in enumerate(pool.map(try_group,tasks),1):
            if result:
                rows.append(result)
            print(i,"/",len(tasks),len(rows),"matches",sum(int(x[5]) for x in rows),"bytes",flush=True)
    others={(r["region"],r["module"],int(r["address"],16)) for r in match_rows() if not r["implementation"].endswith("_member_profile")}
    with manifest.with_suffix(".tmp").open("w",newline="") as f:
        w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerows(r for r in rows if (r[0],r[1],int(r[3],16)) not in others)
    manifest.with_suffix(".tmp").replace(manifest)
if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("region")
    p.add_argument("--jobs",type=int,default=3)
    a=p.parse_args()
    main(a.region,a.jobs)
