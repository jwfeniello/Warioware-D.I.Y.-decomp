"""Recover initialization order of independent C++ callback-table entries."""
import argparse
import csv
import itertools
import re
from pathlib import Path
from modules import ROOT,modules
from sdk_matches import other_claims
from m2c_matches import COLUMNS
from verify import compile_c,address_functions,resolve_at

def orders(lines):
    seen=set()
    def emit(v):
        v=tuple(v)
        if v!=tuple(lines) and v not in seen:
            seen.add(v);return v
    # The final callback arrays can be registered a member at a time across
    # multiple tables, and CodeWarrior can interleave their independent stores.
    for width in (4,5,3):
        for start in range(len(lines)-width,max(-1,len(lines)-width-10),-1):
            if start<0:continue
            for perm in itertools.permutations(lines[start:start+width]):
                v=emit([*lines[:start],*perm,*lines[start+width:]])
                if v:yield v
    for i in range(len(lines)-1,-1,-1):
        for j in range(max(0,i-8),i):
            v=list(lines);v[i],v[j]=v[j],v[i];result=emit(v)
            if result:yield result

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument("region");ap.add_argument("module");ap.add_argument("--limit",type=int,default=1200)
    args=ap.parse_args();region=args.region;mod=args.module
    origin=next((ROOT/"build/member-arrays"/region).glob(mod+"_*_best.cpp"))
    text=origin.read_text()
    m=re.search(r'extern "C" void (\w+)\(\) \{\n',text)
    old=m[1];a=int(old.split("_")[1],16);ident=f"{mod}_{a:08x}_{region}_callback_order"
    if (region,mod,a) in other_claims(""):return
    part=next(p for p in modules(region) if p.name==mod)
    sym,mode,n,_=next(r for r in part.symbols if r[3]==a);wanted=part.data[a-part.base:a-part.base+n]
    before=text[:m.start()]
    lines=[l for l in text[m.end():].splitlines() if l.strip() and l.strip()!="}"]
    if any(" = static_cast<" not in l for l in lines):raise ValueError("unexpected callback initializer")
    work=ROOT/"build/callback-order"/region;dest=ROOT/"src/member_arrays"/region
    for d in (work,dest):d.mkdir(parents=True,exist_ok=True)
    file=work/f"mw_calls_{ident}_arm.cpp"
    def source(name,order):
        return 'extern "C" void '+name+'() {\n'+'\n'.join(order)+'\n}\n'
    options=iter(itertools.islice(orders(lines),args.limit));best=(0,0)
    for base in range(0,args.limit,20):
        group=list(itertools.islice(options,20))
        if not group:break
        candidates={ident+"_v"+str(i):v for i,v in enumerate(group)}
        file.write_text(before+"\n".join(source(k,v) for k,v in candidates.items()))
        obj=address_functions(compile_c(file,mode,file.with_suffix(".o"),True))
        for name,order in candidates.items():
            if name not in obj:continue
            data=resolve_at(obj[name],a)
            if not data:continue
            eq=sum(data[i:i+4]==wanted[i:i+4] for i in range(0,min(len(data),n),4))
            prefix=next((i for i in range(0,min(len(data),n),4) if data[i:i+4]!=wanted[i:i+4]),min(len(data),n))
            if (eq,prefix)>best:
                best=eq,prefix
                (work/(ident+"_best.cpp")).write_text(before+source(ident,order))
            if data!=wanted:continue
            final=before+source(ident,order);file.write_text(final)
            obj2=address_functions(compile_c(file,mode,file.with_suffix(".o"),True))[ident]
            if resolve_at(obj2,a)!=wanted:continue
            (dest/file.name).write_text(final)
            mf=ROOT/"data/matches"/f"callback_order_{mod}_{region}_matches.tsv"
            if (region,mod,a) not in other_claims(mf.name):
                with mf.with_suffix(".tmp").open("w",newline="") as fh:
                    w=csv.writer(fh,delimiter="\t");w.writerow(COLUMNS);w.writerow((region,mod,sym,hex(a),mode,n,ident))
                mf.with_suffix(".tmp").replace(mf)
            print("exact",mod,hex(a),n,flush=True);return
        if base%100==0:print(base+len(group),"orderings",best,flush=True)
if __name__=="__main__":main()
