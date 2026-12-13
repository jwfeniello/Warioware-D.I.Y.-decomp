"""Restore C++ callback clears that Ghidra folded into two scalar zero stores."""
import argparse
import csv
import re
from bisect import bisect_left
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor

from cpp_types import cpp_types
from ghidra_matches import BLOCK, DEFS, normalize
from ghidra_records import STRUCT, c_names, selected_defs
from m2c_listings import FUNCTION
from m2c_matches import COLUMNS, emit
from modules import ROOT, modules
from null_callbacks import OWNER, publish, work
from register_objects import ADD, LABEL, LITERAL, MEM, MOVE, MULT
from sdk_matches import other_claims, references
from runtime_calls import HELPERS

def null_offsets(assembly, null):
    literal={k:a for k,a,_ in LABEL.findall(assembly)}
    regs={f"r{i}":("object",f"arg{i}",0) for i in range(4)}
    stores=defaultdict(set)
    for serial,line in enumerate(assembly.splitlines()[2:]):
        ins=line.strip()
        # A guarded pair of stores still initializes one complete callback.
        ins=re.sub(r"^(ldr|str|ldm|mov|add|sub)(?:eq|ne|lt|le|gt|ge|hi|ls|lo|hs|mi|pl)\b",r"\1",ins)
        m=LITERAL.fullmatch(ins)
        if m:
            regs[m[1]]=("null" if literal.get(m[2])==null else "object",serial,0)
            continue
        m=MOVE.fullmatch(ins)
        if m:
            regs[m[1]]=regs.get(m[2],("object",m[2],0))
            continue
        m=ADD.fullmatch(ins)
        if m:
            k,b,o=regs.get(m[3],("object",m[3],0))
            regs[m[2]]=(k,b,o+int(m[4],0)*(1 if m[1]=="add" else -1))
            continue
        m=MEM.fullmatch(ins)
        if m:
            op,r,base,off=m.groups();k,b,o=regs.get(base,("object",base,0))
            disp=int(off or "0",0)
            if op=="ldr":
                regs[r]=("word",b,o+disp) if k=="null" else ("object",serial,0)
            elif r in regs and regs[r][0]=="word" and base!="sp" and k=="object":
                half=regs[r][2]
                stores[b].add((o+disp,half))
                stores[base].add((disp,half))
            continue
        m=MULT.fullmatch(ins)
        if m:
            k,b,o=regs.get(m[2],("object",serial,0))
            for j,r in enumerate(m[4].split(", ")):
                regs[r]=("word",b,o+4*(j+int(m[1]=="ib"))) if k=="null" else ("object",(serial,j),0)
            continue
        if re.match(r"blx?(?:eq|ne)? ",ins):
            for r in ("r0","r1","r2","r3","ip","lr"):regs.pop(r,None)
        elif not ins.startswith(("str","stm","cmp","tst","push","pop")):
            m=re.match(r"\w+ (r\d+|ip|lr),",ins)
            if m:regs[m[1]]=("object",serial,0)
    return {off for items in stores.values() for off,w in items if w==0 and (off+4,4) in items}

def field(line):
    m=re.fullmatch(r"(\s*)(.*?)\s*=\s*(?:0[uUlL]*|'\\0'|\(.*?\)\s*0);",line)
    if not m:return
    lhs=m[2].strip()
    record=re.fullmatch(r"(.+)->field_([a-f0-9]+)",lhs,re.I)
    if record:return m[1],lhs,record[1],int(record[2],16)
    direct=re.fullmatch(r"\*\((?:u?int|u?long|unsigned int|unsigned long|undefined4|[su]32|int\s*\*?|void\s*\*)\s*\*\)\((.+?)\s*\+\s*(0x[\da-f]+|\d+)\)",lhs,re.I)
    if direct:return m[1],lhs,direct[1],int(direct[2],0)

def restore(body,offsets):
    lines=body.splitlines();out=[];i=0
    while i<len(lines):
        a=field(lines[i]);b=field(lines[i+1]) if i+1<len(lines) else None
        if a and b and a[2]==b[2] and a[3] in offsets and b[3]==a[3]+4:
            out.append(f"{a[0]}*reinterpret_cast<Callback *>(&({a[1]})) = 0;")
            i+=2
        else:
            out.append(lines[i]);i+=1
    result="\n".join(out)
    return result if result!=body and "reinterpret_cast<Callback *>" in result else None

def main():
    ap=argparse.ArgumentParser();ap.add_argument("region",choices=("usa","eur"));ap.add_argument("--jobs",type=int,default=3)
    ap.add_argument("--calls",action="store_true",help="recover member-pointer argument types from register and stack pairs")
    args=ap.parse_args();reg=args.region
    null=HELPERS["__ptmf_null"][reg=="eur"]
    parts={p.name:p for p in modules(reg)}
    call_traces={}
    if args.calls:
        from callback_parameters import analyze,forms
        from register_objects import infer
        constant,parameters,assembly=analyze(reg,parts)
        for (mod,sym),block in assembly.items():
            if not any(f"{addr:08x}" in block for addr,_ in parameters[mod]):continue
            if not any(op in block for op in ("ldm","stm")):continue
            trace=infer(block)
            if any((a,i) in parameters[mod] and w.count==2 for a,sites in trace.items() for site in sites for i,w in site):
                call_traces[mod,sym]=trace
    modes={a:mode for k in ("main","itcm","dtcm") for _,mode,_,a in parts[k].symbols}
    known=other_claims("");offsets={}
    for file in (ROOT/"build/m2c-stackargs"/reg).glob("*.s"):
        mod=file.stem.split("-")[0]
        for f in FUNCTION.finditer(file.read_text()):
            if f"{null:08x}" in f[0]:
                v=null_offsets(f[0],f"{null:08x}")
                if v:offsets[mod,f[1]]=v
    candidates=defaultdict(list);seen=defaultdict(set)
    for kind in ("ghidra-dwarf-records","ghidra-dwarf","ghidra-stack","ghidra-dwarf-records-interproc","ghidra"):
        for path in (ROOT/"build"/kind/reg).glob("*.c"):
            if path.stem not in parts:continue
            p=path.with_suffix(".records.h")
            records={m[1]:m[0] for m in STRUCT.finditer(p.read_text())} if p.is_file() else {}
            code={int(m[1],16):m[2] for m in BLOCK.finditer(path.read_text(encoding="utf8"))}
            ret={};params={}
            for l in path.with_suffix(".tsv").read_text().splitlines():
                a,_,_,_,_,typ,arguments=l.split("\t")
                if typ:
                    ret[int(a,16)]=typ
                    params[int(a,16)]=[x for x in arguments.split(",") if x not in ("","void")]
            for mod in (("main","itcm","dtcm") if path.stem=="main" else (path.stem,)):
                part=parts[mod];mode_at=modes|{a:mode for _,mode,_,a in part.symbols}
                loads=sorted((k,v[1]) for k,v in references(reg,mod).items() if v[0]=="load")
                for sym,mode,n,a in part.symbols:
                    key=(mod,a);off=offsets.get((mod,sym))
                    trace=call_traces.get((mod,sym))
                    if (not trace if args.calls else not off) or a not in code or (reg,mod,a) in known:continue
                    targets={to for _,to in loads[bisect_left(loads,(a,)):bisect_left(loads,(a+n,))]}
                    ident=f"{mod}_{a:08x}_{reg}_ghidra_callback"+("_args" if args.calls else "")
                    row=(reg,mod,sym,hex(a),mode,n,ident)
                    for proto in (params,None):
                        t=normalize(code[a],sym,ident,reg,mode_at,ret,targets,proto)
                        if not t:continue
                        body,ds=t
                        body=c_names(body) if records else body
                        fixed=restore(body,off) if off else None
                        if args.calls:
                            alternatives=forms(fixed or body,ds,trace,parameters[mod],constant)
                        elif fixed:
                            alternatives=[(fixed,set())]
                        else:continue
                        ds={('extern "C" '+d.removeprefix("extern ")).replace("();","(...);") for d in ds}
                        for source,new_decls in alternatives:
                            declarations=ds|new_decls
                            headers=[s for s in DEFS if not s.startswith("typedef int bool;")]
                            headers.extend(selected_defs(records,source+"\n"+"\n".join(declarations)));headers.append(OWNER)
                            src=cpp_types(emit(headers,{ident:(row,'extern "C" '+source,declarations,b"")})[0])
                            if src not in seen[key]:
                                seen[key].add(src)
                                candidates[key].append((row,src,part.data[a-part.base:a-part.base+n]))
    print(len(offsets),"known callback clear sites,",len(candidates),"unmatched functions,",sum(map(len,candidates.values())),"source forms",flush=True)
    stage="ghidra_callback_arguments" if args.calls else "ghidra_callback_null"
    mf=ROOT/"data/matches"/f"{stage}_{reg}_matches.tsv"
    rows=list(csv.reader(mf.open(),delimiter="\t"))[1:] if mf.is_file() else []
    dest=ROOT/"src/null_callbacks"/reg;tmp=ROOT/"build"/stage/reg
    for d in (dest,tmp):d.mkdir(parents=True,exist_ok=True)
    with ThreadPoolExecutor(args.jobs) as pool:
        for i,r in enumerate(pool.map(work,[(v,dest,tmp) for v in candidates.values()]),1):
            publish(r,dest,mf,rows)
            if i%30==0 or r or i==len(candidates):print(i,"/",len(candidates),len(rows),"exact",sum(int(r[5]) for r in rows),"bytes",flush=True)
if __name__=="__main__":main()
