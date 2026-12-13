"""Reuse verified C implementations at other symbol boundaries across both releases."""
import csv
import json
from collections import defaultdict
from pathlib import Path
from modules import ROOT, modules
from sdk_matches import bind, references, COLUMNS
from verify import compile_catalog, resolve_at

def aliases(plain,relocated):
    path=ROOT/"data/transfer_sources.json"
    result={}
    if path.exists():
        for name,info in json.loads(path.read_text()).items():
            original=info["source"]
            data,refs=relocated[original] if original in relocated else (plain[original],[])
            result[name]=(data,[(off,kind,f"target_{info['bindings'][sym]:08x}",addend)
                                for off,kind,sym,addend in refs])
    return result

def canonical_records():
    rows=[]
    for path in (ROOT / "data/matches").glob("*_matches.tsv"):
        if path.name=="transfer_matches.tsv":
            continue
        with path.open() as f:
            rows.extend(csv.DictReader(f,delimiter="\t"))
    return rows

def discover(catalog=None,records=None):
    if records is None:
        records=canonical_records()
    known={(r["region"],r["module"],int(r["address"],16)) for r in records}
    # The two labels in each recovered C++ cleanup are certified together.
    # Keep that relationship when crediting a release.
    specs={(r["implementation"],r["mode"],int(r["size"])) for r in records
           if not r["implementation"].endswith("_exception_range")}
    # Capture the accepted implementations before compiling them. Independent
    # searches can publish additional canonical sources while compilation runs.
    plain,objs=catalog if catalog is not None else compile_catalog(ROOT/"build/matching",include_transfers=False)
    targets=defaultdict(list)
    for region in ("usa","eur"):
        for m in modules(region):
            for n,mode,size,addr in m.symbols:
                key=(region,m.name,addr)
                if key not in known:
                    off=addr-m.base
                    targets[mode,size].append((key,n,m.data[off:off+size]))
    rows=[]
    sources={}
    for name,mode,size in sorted(specs):
        obj=objs[name] if name in objs else (plain[name],[])
        data,refs=obj
        spans=[]
        start=0
        for off,*_ in sorted(refs):
            spans.append((start,off))
            start=off+4
        spans.append((start,size))
        a,b=max(spans,key=lambda p:p[1]-p[0])
        for key,n,original in targets[mode,size]:
            if key in known or original[a:b]!=data[a:b]:
                continue
            region,module,addr=key
            if not refs:
                bound=(obj,{})
            else:
                bound=bind(obj,addr,references(region,module))
            if bound is None or resolve_at(bound[0],addr)!=original:
                continue
            alias=f"{module}_{addr:08x}_{region}_shared"
            sources[alias]=dict(source=name,bindings=bound[1])
            rows.append((region,module,n,hex(addr),mode,size,alias))
            known.add(key)
    claimed={(r["region"],r["module"],int(r["address"],16)) for r in canonical_records()}
    rows=[r for r in rows if (r[0],r[1],int(r[3],16)) not in claimed]
    sources={r[-1]:sources[r[-1]] for r in rows}
    catalog=ROOT/"data/transfer_sources.json"
    catalog.with_suffix(".tmp").write_text(json.dumps(sources,indent=2)+"\n")
    catalog.with_suffix(".tmp").replace(catalog)
    manifest=ROOT/"data/matches"/"transfer_matches.tsv"
    with manifest.with_suffix(".tmp").open("w",newline="") as f:
        w=csv.writer(f,delimiter="\t")
        w.writerow(COLUMNS)
        w.writerows(sorted(rows))
    manifest.with_suffix(".tmp").replace(manifest)
    for region in ("usa","eur"):
        sub=[r for r in rows if r[0]==region]
        print(region,len(sub),"additional matches",sum(r[5] for r in sub),"bytes")
    return [dict(zip(COLUMNS,r)) for r in rows]

if __name__=="__main__":
    discover()
