"""Apply original RTTI class names to methods using an unchanged primary receiver."""
from collections import defaultdict
import json
import re
from global_pointers import pointer_decl
from modules import ROOT


def class_parameters(region,parts,uses,forwarded):
    tables=json.loads((ROOT/"build"/f"classes-{region}.json").read_text())
    lookup={k:{a:s for s,_,n,a in mod.symbols} for k,mod in parts.items()}
    tags=defaultdict(set)
    for mod,data in tables.items():
        for table in data["tables"]:
            owner=table.get("owner")
            if table["top_offset"] or not owner:continue
            for a in table["methods"]:
                a&=~1
                for group in dict.fromkeys((mod,"main","itcm","dtcm")):
                    if a in lookup[group]:
                        tags[lookup[group][a]].add(owner);break
    # Restrict inferred relationships to calls within an image. Shared library
    # and base-class methods can have multiple possible owners.
    anchors=set(tags)
    edges={s:{lookup[mod][a] for a in callees if a in lookup[mod]} for (mod,s),callees in forwarded.items()}
    for _ in range(5):
        changed=False
        for caller,callees in edges.items():
            owners=tags.get(caller)
            if not owners:continue
            for callee in callees-anchors:
                existing=tags[callee]
                if not owners<=existing:
                    existing.update(owners);changed=True
        if not changed:break
    evidence=defaultdict(set);assignments={}
    for sym,owners in tags.items():
        if len(owners)!=1:continue
        owner=next(iter(owners));assignments[sym]=owner
        evidence[owner].update(uses.get(sym,()))
    named={}
    for owner,observed in evidence.items():
        label="Class_"+re.sub(r"[^a-zA-Z0-9_]", "_",owner)
        result=pointer_decl(label,{item for item in observed if item[3]==0},0x100000)
        if not result or not result[0]:continue
        # A named class with fixed fields retains its identity in the C listing.
        struct,d=result
        named[owner]=(d.removeprefix("extern ").removesuffix(label+";").strip(),struct)
    return {sym:named[owner] for sym,owner in assignments.items() if owner in named}

