"""Infer virtual method prototypes from compiled overrides in the same primary-base slot."""
import json
import re
from collections import defaultdict
from functools import lru_cache
from ghidra_types import verified_signatures
from modules import ROOT, modules

def infer(region):
    parts={p.name:p for p in modules(region)}
    classes=json.loads((ROOT/"build"/f"classes-{region}.json").read_text())
    proved=verified_signatures(region)
    sizes={s:n for p in parts.values() for s,_,n,_ in p.symbols}
    by_addr={k:{a:n for n,_,_,a in p.symbols} for k,p in parts.items()}
    common=by_addr["main"]|by_addr["itcm"]|by_addr["dtcm"]
    bases=defaultdict(set);widths=defaultdict(set);tables=[]
    for mod,unit in classes.items():
        visible=common|by_addr[mod]
        for typ in unit["types"]:
            for base in typ["bases"]:
                if not base["virtual"] and base["offset"]==0 and base.get("name"):
                    bases[typ["name"]].add(base["name"])
        for t in unit["tables"]:
            if t["top_offset"]:continue
            names=[visible.get(p&~1) for p in t["methods"]]
            widths[t["owner"]].add(len(names))
            tables.append((t["owner"],names))
    @lru_cache(None)
    def family(owner,slot):
        seen=set()
        while owner not in seen and len(bases[owner])==1:
            seen.add(owner);base=next(iter(bases[owner]))
            if not widths[base] or slot>=min(widths[base]):break
            owner=base
        return owner,slot
    relatives=defaultdict(set);origins=defaultdict(set)
    for owner,names in tables:
        for slot,symbol in enumerate(names):
            if symbol:
                f=family(owner,slot);relatives[f].add(symbol);origins[symbol].add(f)
    def signature(symbol):
        if symbol not in proved or sizes[symbol]<32:return
        m=re.fullmatch(r"(.+?) "+re.escape(symbol)+r"\((.*)\);",proved[symbol])
        if not m:return
        params=m[2].split(", ")
        if not params or params[0] in ("void","..."):return
        if not ("*" in params[0] or params[0] in ("u32","s32")):return
        params[0]="void *"
        ret="void *" if "*" in m[1] else m[1]
        return ret,tuple(params)
    consensus={}
    for f,group in relatives.items():
        results=defaultdict(set)
        for sym in group:
            sig=signature(sym)
            if sig:results[sig].add(sym)
        if not results:continue
        # Optimized overrides and no-op base methods can discard trailing parameters.
        # Accept only compatible prefixes, at least two independent full-length donors.
        longest=max(len(sig[1]) for sig in results)
        full=[sig for sig in results if len(sig[1])==longest]
        if len({sig[1] for sig in full})!=1:continue
        params=full[0][1]
        if any(s[1]!=params[:len(s[1])] for s in results):continue
        # A listing can infer different return types for overrides with no typed
        # caller. Preserve the alternatives and their individual donor evidence.
        choices=sorted((s for s in full if len(results[s])>=2),key=lambda s:-len(results[s]))
        if choices:consensus[f]=[(sig,sorted(results[sig])) for sig in choices]
    out={}
    for sym,families in origins.items():
        if sym in proved:continue
        valid=[options for f in families if (options:=consensus.get(f))]
        if not valid:continue
        common_sigs=set.intersection(*[{s for s,_ in opts} for opts in valid])
        ranked=sorted(((sig,sorted({d for opts in valid for s,ds in opts if s==sig for d in ds})) for sig in common_sigs),key=lambda item:(-len(item[1]),item[0]))
        if not ranked:continue
        def format_sig(sig):
            ret,params=sig
            return f"{ret} {sym}({', '.join(params)});"
        out[sym]={"signature":format_sig(ranked[0][0]),"slots":sorted(families),"donors":ranked[0][1],"alternatives":[format_sig(s) for s,_ in ranked[1:]]}
    return out

if __name__=="__main__":
    import sys
    r=sys.argv[1];result=infer(r)
    (ROOT/"build"/f"virtual-prototypes-{r}.json").write_text(json.dumps(result,indent=2))
    print(r,len(result),"virtual methods with corroborating prototypes")

