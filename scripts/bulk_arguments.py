"""Recover by-value call arguments from ARM loads of consecutive global words."""
import re
from collections import defaultdict
from itertools import permutations
from word_objects import call_args,location

REG=r"(?:r(?:1[0-5]|[0-9])|ip|lr|sp)"
LABEL=re.compile(r"^(\.L_\w+): \.word (?:data|func)_(?:ov\d+_)?([0-9a-f]{8})(?: \+ (0x[\da-f]+|\d+))?$",re.M)
LITERAL=re.compile(rf"ldr ({REG}), (\.L_\w+)")
ADD=re.compile(rf"(add|sub) ({REG}), ({REG}), #(-?0x[\da-f]+|-?\d+)")
MULT=re.compile(rf"ldm(ia|ib)? ({REG})(!)?, \{{([^}}]+)\}}")
CALL=re.compile(r"blx? func_(?:ov\d+_)?([0-9a-f]{8})")
TARGET=re.compile(r"\b(target_([0-9a-f]{8})(?:_a\d+)?)\(")

def loaded_arguments(assembly):
    literals={k:(int(a,16),int(d or "0",0)) for k,a,d in LABEL.findall(assembly)}
    regs={}
    calls=defaultdict(list)
    for line in assembly.splitlines():
        ins=line.strip()
        if ins.endswith(":") or ": ;" in ins:
            regs.clear()
        literal=LITERAL.fullmatch(ins)
        add=ADD.fullmatch(ins)
        multi=MULT.fullmatch(ins)
        call=CALL.fullmatch(ins)
        if literal and literal[2] in literals:
            regs[literal[1]]=("base",*literals[literal[2]])
        elif add:
            v=regs.get(add[3])
            if v and v[0]=="base":
                regs[add[2]]=("base",v[1],v[2]+int(add[4],0)*(1 if add[1]=="add" else -1))
            else:
                regs.pop(add[2],None)
        elif multi:
            base=regs.get(multi[2])
            rs=multi[4].split(", ")
            for i,r in enumerate(rs):
                regs.pop(r,None)
                if base and base[0]=="base" and 2<=len(rs)<=8:
                    disp=base[2]+4*int(multi[1]=="ib")
                    regs[r]=("word",base[1],disp,len(rs),i)
            if multi[3]:
                regs.pop(multi[2],None)
        elif call:
            callee=int(call[1],16)
            here=[]
            for i in range(4):
                v=regs.get("r"+str(i))
                if v and v[0]=="word" and v[-1]==0 and i+v[3]<=4:
                    if all(regs.get("r"+str(i+j))==v[:-1]+(j,) for j in range(v[3])):
                        here.append((i,v[1],v[2],v[3]))
            calls[callee].append(here)
            for r in ("r0","r1","r2","r3","ip","lr"):
                regs.pop(r,None)
        elif re.match(r"blx? ",ins) or re.match(r"b(?:eq|ne|lt|ge|gt|le|lo|hs|hi|ls|pl|mi|cc|cs)? ",ins):
            regs.clear()
        elif not re.match(r"(?:str|stm|cmp|tst|teq|cmn|push|pop)",ins):
            dest=re.match(r"\w+ ("+REG+r"),",ins)
            if dest:
                regs.pop(dest[1],None)
    return calls

def initial_order(body):
    lines=body.splitlines()
    i=0
    assignment=re.compile(r"^( +)((?:var|temp)_\w+) = (-?0x[\da-fA-F]+|-?\d+);$")
    while i<len(lines):
        m=assignment.fullmatch(lines[i])
        if not m:
            i+=1
            continue
        n=i+1
        names={m[2]}
        while n<len(lines):
            other=assignment.fullmatch(lines[n])
            if not other or other[1]!=m[1] or other[2] in names:
                break
            names.add(other[2]);n+=1
        if 2<=n-i<=4 and len(set(lines[k].split(" = ")[-1] for k in range(i,n)))>1:
            for j,perm in enumerate(permutations(lines[i:n])):
                if j:
                    yield "init_"+str(i)+"_"+str(j),"\n".join(lines[:i]+list(perm)+lines[n:])
        i=n

def variants(body,assembly):
    evidence=loaded_arguments(assembly)
    if not any(any(groups) for groups in evidence.values()):
        return
    hits=defaultdict(list)
    for m in TARGET.finditer(body):
        hits[int(m[2],16)&~1].append(m)
    edits=[[],[]]
    for address,sites in hits.items():
        observed=evidence.get(address,())
        if len(sites)!=len(observed):
            continue
        for m,groups in zip(sites,observed):
            if not groups:
                continue
            args,end=call_args(body,m.end())
            if not args or end<=m.end():
                continue
            for slot,base,offset,n in reversed(groups):
                symbol=f"target_{base:08x}"
                if slot>len(args) or not any(symbol in a for a in args) and slot!=len(args):
                    continue
                if slot<len(args) and symbol not in args[slot]:
                    continue
                old=0
                while slot+old<len(args) and old<n:
                    loc=location(args[slot+old])
                    if not loc or loc[0].lstrip("&")!=symbol or loc[1]!=offset+old*4:
                        break
                    old+=1
                if old==0 and slot<len(args):
                    continue
                for j in (0,1):
                    alias=f"{symbol}_a{900+n}"
                    decl=f"extern const Copy{n} {alias};"
                    atom=alias if not offset else f"M2C_FIELD(&{alias}, const Copy{n} *, {offset:#x})"
                    if j==1:
                        decl=f"extern u32 {alias}[];"
                        atom=f"M2C_FIELD({alias}, const Copy{n} *, {offset:#x})"
                    new=args[:slot]+[atom]+args[slot+old:]
                    edits[j].append((m.end(),end,", ".join(new)+")",decl))
    seen=set()
    for j,group in enumerate(edits):
        if not group:
            continue
        src=body
        decls=set()
        left=len(src)
        for start,end,new,d in sorted(group,reverse=True):
            if end>left:
                continue
            src=src[:start]+new+src[end:]
            decls.add(d);left=start
        # Block-scope external declarations isolate alternate C views of
        # the same address across unrelated functions in the translation unit.
        src=src.replace("{","{\n    "+"\n    ".join(sorted(decls)),1)
        if src in seen:
            continue
        seen.add(src)
        yield "value_"+str(j),src
        for key,other in initial_order(src):
            yield f"value_{j}_{key}",other

