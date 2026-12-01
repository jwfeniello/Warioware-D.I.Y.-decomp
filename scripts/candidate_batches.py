"""Group compatible C declarations so unrelated functions can share a compiler process."""
import re
from collections import defaultdict


def requirements(types, seed):
    tagged={};other={}
    for decl in types:
        name=re.match(r"struct (Data_\w+)\s*\{",decl)
        if name:tagged[name[1]]=decl
        else:other[decl.split("{",1)[0].strip()]=decl
    names=set(re.findall(r"\bstruct (Data_\w+)\b","\n".join([seed["body"],*seed["decls"],*other.values()])))
    pending=list(names)
    while pending:
        deps=set(re.findall(r"\bstruct (Data_\w+)\b",tagged.get(pending.pop(),"")))-names
        pending.extend(deps);names.update(deps)
    headers=dict(other)
    for name,decl in tagged.items():
        if name in names:headers["struct "+name]=decl
    exports={}
    for decl in seed["decls"]:
        symbol=re.search(r"\b(target_[\da-f]{8}(?:_a\d+)?(?:_pair)?)\b",decl)
        if symbol:exports[symbol[1]]=decl.removeprefix("extern ").strip()
    return headers,exports


def compatible(current,incoming):
    return all(current.get(k,value)==value for k,value in incoming.items())


def pack(groups,size=20):
    """A bin holds only one variant of an address and one declaration per symbol."""
    active=defaultdict(list)
    for (types,compact,mode,rank),chunk in groups.items():
        bins=active[compact,mode]
        for seed in chunk:
            row=seed["row"];key=row[1],row[3]
            headers,decls=requirements(types,seed)
            for i,(hs,ds,addresses,seeds) in enumerate(bins):
                if key not in addresses and compatible(hs,headers) and compatible(ds,decls):
                    break
            else:
                hs,ds,addresses,seeds={},{},set(),[]
                bins.append((hs,ds,addresses,seeds));i=len(bins)-1
            hs.update(headers);ds.update(decls);addresses.add(key);seeds.append(seed)
            if len(seeds)==size:
                bins.pop(i)
                yield tuple(hs.values()),compact,mode,seeds
    for (compact,mode),bins in active.items():
        for hs,_,_,seeds in bins:yield tuple(hs.values()),compact,mode,seeds
