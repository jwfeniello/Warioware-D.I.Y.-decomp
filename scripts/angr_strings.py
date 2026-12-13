"""Bind string literals in recovered C to the matching retail strings."""
import csv
import json
import re
from compiled_candidates import extracts, recipe
from cache_types import compile_group
from sdk_matches import COLUMNS, other_claims
from modules import ROOT, modules
from verify import address_functions, resolve_at
from runtime_calls import bind_runtime

def run():
    known=other_claims("")
    for region in ("usa","eur"):
        parts={p.name:p for p in modules(region)}
        folder=ROOT/"build/angr-compiled"/region
        for obj in folder.glob("*.o"):
            m=re.search(r"(main|ov[0-9]+|itcm)_([0-9a-f]{8})_",obj.stem)
            if not m:continue
            mod,addr=m[1],int(m[2],16)
            if (region,mod,addr) in known:continue
            part=parts[mod]
            for name,(code,refs) in address_functions(obj).items():
                anonymous=[off for off,typ,sym,_ in refs if typ==2 and sym.startswith("@")]
                if not anonymous or m[2] not in name:continue
                size=len(code)
                if not any(n==size and a==addr for _,_,n,a in part.symbols):continue
                start=addr-part.base
                wanted=part.data[start:start+size]
                donor=extracts(obj.with_suffix(".c"),name)
                if not donor:continue
                head,body=donor
                for offset in anonymous:
                    value=int.from_bytes(wanted[offset:offset+4],"little")
                    for source in (part,parts["main"]):
                        i=value-source.base
                        if not 0<=i<len(source.data):continue
                        end=source.data.find(b"\0",i,i+300)
                        if end<=i:continue
                        raw=source.data[i:end]
                        if not all(32<=c<=126 for c in raw):continue
                        literal=json.dumps(raw.decode("ascii"))
                        if literal not in body:continue
                        sym=f"target_{value:08x}"
                        body=body.replace(literal,sym)
                        if sym not in head:head+=f"\nextern const char {sym}[];\n"
                        break
                ident=f"{mod}_{addr:08x}_{region}_strings"
                body=body.replace(name+"(",ident+"(",1)
                path=ROOT/"build"/f"mw_calls_{recipe(obj.stem)}{ident}_arm.c"
                entry=compile_group(path,head,{ident:body}).get(ident)
                if not entry or resolve_at(bind_runtime(ident,entry),addr)!=wanted:continue
                out=ROOT/"src"/"source_corrections"/region
                out.mkdir(exist_ok=True,parents=True)
                (out/path.name).write_text(head+"\n"+body+"\n")
                manifest=ROOT/"data/matches"/f"source_corrections_{region}_matches.tsv"
                new=not manifest.exists()
                with manifest.open("a",newline="") as f:
                    wr=csv.writer(f,delimiter="\t",lineterminator="\n")
                    if new:wr.writerow(COLUMNS)
                    symbol=next(s for s,_,_,a in part.symbols if a==addr)
                    wr.writerow((region,mod,symbol,hex(addr),"arm",size,ident))
                known.add((region,mod,addr))
                print("match",region,mod,hex(addr),size,flush=True)
                break
if __name__=="__main__":run()
