"""Infer function prototypes from calls across ARM9 and overlays, then emit m2c contexts."""
import argparse
import re
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from m2c_context import usable_type
from m2c_listings import decompile
from m2c_matches import BODY, PREAMBLE
from modules import ROOT

PROTOTYPE = re.compile(r"^([A-Za-z_][\w \t*]*?)\b(func_\w+)\(([^;{}\n]*)\);$",re.M)

def signature(ret, arguments):
    params=() if arguments in ("void","") else tuple(usable_type(x) for x in arguments.split(","))
    return usable_type(ret),params

def consensus(name, definitions, calls):
    own=definitions.get(name)
    votes=calls[name]
    if not votes:
        return own
    arities=Counter()
    for (_,params),count in votes.items():
        arities[len(params)]+=count
    # The body observes stack arguments that a single caller may forward implicitly.
    if own:
        arities[len(own[1])]+=2
    length=arities.most_common(1)[0][0]
    arguments=[]
    for i in range(length):
        evidence=Counter()
        for (_,params),count in votes.items():
            if len(params)==length:
                evidence[params[i]]+=count
        if own and len(own[1])>i:
            local=own[1][i]
            if local not in ("s32","M2C_UNK"):
                arguments.append(local)
                continue
            evidence[local]+=1
        if not evidence:
            arguments.append("s32")
        elif sum(n for t,n in evidence.items() if "*" in t)>sum(evidence.values())/2:
            pointers=[(t,n) for t,n in evidence.items() if "*" in t]
            arguments.append(max(pointers,key=lambda item:item[1])[0])
        else:
            arguments.append(evidence.most_common(1)[0][0])
    returns=Counter()
    for (ret,_),count in votes.items():
        returns[ret]+=count
    ret=own[0] if own else returns.most_common(1)[0][0]
    return ret,arguments

def build(region,jobs,style):
    base=ROOT/"build/m2c"/region
    out=ROOT/"build"/("m2c-"+style)/region
    out.mkdir(exist_ok=True,parents=True)
    calls=defaultdict(Counter)
    definitions={}
    for path in base.glob("*-?????.c"):
        text=path.read_text(errors="replace")
        # Match at column zero to exclude statements inside function bodies.
        for ret,name,args in PROTOTYPE.findall(text):
            calls[name][signature(ret,args)]+=1
        for ret,name,args,_ in BODY.findall(text):
            if name.startswith("func_"):
                definitions[name]=signature(ret,args)
    declarations={}
    for name in sorted(calls.keys()|definitions.keys()):
        ret,args=consensus(name,definitions,calls)
        declarations[name]=f"{ret} {name}({', '.join(args) or 'void'});"
    if style=="sdkflow":
        from sdk_prototypes import sdk_prototypes
        declarations.update(sdk_prototypes(region))
    paths=[]
    for listing in sorted(base.glob("*.s")):
        target=out/listing.name
        text=listing.read_text()
        local=declarations
        if style=="callsite":
            from callsite_types import rewrite
            text,extra=rewrite(text,declarations)
            local=declarations|extra
        names=sorted(set(re.findall(r"\bfunc_\w+\b",text))&local.keys())
        if not target.exists() or text!=target.read_text():
            target.write_text(text)
            target.with_suffix(".c").unlink(missing_ok=True)
        header=PREAMBLE.partition("#define")[0]+"\n".join(local[n] for n in names)+"\n"
        header_path=target.with_suffix(".h")
        if not header_path.exists() or header!=header_path.read_text():
            header_path.write_text(header)
            target.with_suffix(".c").unlink(missing_ok=True)
        paths.append(target)
    with ThreadPoolExecutor(jobs) as pool:
        for i,_ in enumerate(pool.map(decompile,paths),1):
            if i%30==0:
                print(i,"/",len(paths),"listings",flush=True)

if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("region",choices=["usa","eur"])
    p.add_argument("--jobs",type=int,default=6)
    p.add_argument("--style",choices=["consensus","sdkflow","stackargs","callsite"],default="consensus")
    args=p.parse_args()
    build(args.region,args.jobs,args.style)

