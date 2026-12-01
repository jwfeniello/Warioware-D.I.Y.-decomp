"""Recover structured ARM arguments carried in multiple registers or stack slots."""
from dataclasses import dataclass
import re
import zlib
from collections import defaultdict
from bulk_arguments import REG,LABEL,LITERAL,ADD,MULT,CALL,TARGET
from word_objects import call_args,StackObjects,location,contiguous

MEM=re.compile(rf"(ldr|str) ({REG}), \[({REG})(?:, #(-?0x[\da-f]+|-?\d+))?\]")
MOVE=re.compile(rf"mov ({REG}), ({REG})")
STM=re.compile(rf"stm(ia|ib)? sp, \{{([^}}]+)\}}")
@dataclass(frozen=True)
class Pointer:
    base: str
    offset: int=0
    def offset_by(self,displacement):
        return Pointer(self.base,self.offset+displacement)
    def at(self):
        return self.base if self.offset==0 else f"((u8 *)({self.base}) + {self.offset:#x})"

@dataclass(frozen=True)
class Word:
    start: Pointer
    count: int
    index: int
    uid: int

def infer(assembly):
    literals={key:Pointer("&target_"+a,int(d or "0",0)) for key,a,d in LABEL.findall(assembly)}
    regs={f"r{i}":Pointer(f"arg{i}") for i in range(4)}
    regs["sp"]=Pointer("stack")
    slots={}
    groups=defaultdict(list)
    for serial,line in enumerate(assembly.splitlines()[2:]):
        ins=line.strip()
        literal=LITERAL.fullmatch(ins)
        add=ADD.fullmatch(ins)
        mov=MOVE.fullmatch(ins)
        mem=MEM.fullmatch(ins)
        multi=MULT.fullmatch(ins)
        store=STM.fullmatch(ins)
        call=CALL.fullmatch(ins)
        if literal:
            regs[literal[1]]=literals.get(literal[2])
        elif mov:
            regs[mov[1]]=regs.get(mov[2])
        elif add:
            root=regs.get(add[3])
            if add[2]=="sp":
                regs["sp"]=Pointer("stack")
            elif isinstance(root,Pointer):
                regs[add[2]]=root.offset_by(int(add[4],0)*(1 if add[1]=="add" else -1))
            else:
                regs[add[2]]=None
        elif mem:
            op,r,base,off=mem.groups()
            off=int(off or "0",0)
            if op=="str":
                if base=="sp":slots[off]=regs.get(r)
            elif base=="sp":
                regs[r]=slots.get(off)
            else:
                ptr=regs.get(base)
                regs[r]=None
                if isinstance(ptr,Pointer) and ptr.base!="stack" and len(ptr.base)<150:
                    regs[r]=Pointer("M2C_FIELD("+ptr.base+", void **, "+str(ptr.offset+off)+")")
        elif multi:
            base=regs.get(multi[2])
            if not isinstance(base,Pointer):
                base=Pointer("?")
            rs=multi[4].split(", ")
            for i,r in enumerate(rs):
                regs[r]=Word(base.offset_by(4*int(multi[1]=="ib")),len(rs),i,serial)
            if multi[3]:
                regs[multi[2]]=base.offset_by(4*len(rs))
        elif store:
            off=4*int(store[1]=="ib")
            for i,r in enumerate(store[2].split(", ")):
                slots[off+i*4]=regs.get(r)
        elif call:
            outgoing=[regs.get(f"r{i}") for i in range(4)]+[slots.get(i*4) for i in range(16)]
            valid=[]
            for i,v in enumerate(outgoing):
                if not isinstance(v,Word) or v.index or not 2<=v.count<=8:
                    continue
                if all(i+j<len(outgoing) and isinstance(outgoing[i+j],Word) and outgoing[i+j].uid==v.uid and outgoing[i+j].index==j for j in range(v.count)):
                    valid.append((i,v))
            groups[int(call[1],16)].append(valid)
            for r in ("r0","r1","r2","r3","ip","lr"):
                regs.pop(r,None)
            slots.clear()
        elif ins.endswith(":") or re.match(r"b(?:eq|ne|lt|ge|gt|le|lo|hs|hi|ls|pl|mi|cc|cs)? ",ins):
            # Callee-saved base pointers commonly span branches. A missed
            # reaching definition merely yields an unaccepted source candidate.
            for r in ("r0","r1","r2","r3","ip","lr"):
                regs.pop(r,None)
            slots.clear()
        elif not re.match(r"(?:str|stm|cmp|tst|teq|cmn|push|pop)",ins):
            dest=re.match(r"\w+ ("+REG+r"),",ins)
            if dest:regs.pop(dest[1],None)
    return groups

def variants(body,assembly,decls):
    groups=infer(assembly)
    if not any(any(i) for i in groups.values()):
        return
    hits=defaultdict(list)
    for m in TARGET.finditer(body):
        hits[int(m[2],16)&~1].append(m)
    prototypes={}
    for d in decls:
        m=re.fullmatch(r"(?:extern )?(.+?)\b(target_[0-9a-f]{8}(?:_a\d+)?)\((.*)\);",d)
        if m:
            prototypes[m[2]]=(m[1].strip(),call_args(m[3]+")",0)[0] if m[3] and m[3]!="void" else [])
    declarations="\n".join(decls)
    for strategy in ("source","registers"):
        for typed in (True,False):
            stack=StackObjects(body)
            edits=[]
            new_decls=set()
            for addr,sites in hits.items():
                evidence=groups.get(addr,())
                if len(sites)!=len(evidence):
                    continue
                for m,arguments in zip(sites,evidence):
                    if not arguments:continue
                    args,end=call_args(body,m.end())
                    if not args or end<=m.end():continue
                    raw=args[:]
                    ret,params=prototypes.get(m[1],("s32",[]))
                    params=params[:] if len(params)==len(args) and typed else []
                    changed=False
                    for slot,word in reversed(arguments):
                        if slot>len(raw):continue
                        n=word.count
                        ref=word.start
                        loc=location(raw[slot]) if slot<len(raw) else None
                        if strategy=="source" and loc:
                            base,off=loc
                            if not stack.allows(loc,n):continue
                            expr=stack.reference(loc,n,True)
                        elif strategy=="registers" and ref.base not in ("?","stack"):
                            if any(not re.search(r"\b"+v+r"\b",body) for v in re.findall(r"\barg\d+\b",ref.base)):
                                continue
                            syms=re.findall(r"\btarget_[0-9a-f]{8}\b",ref.base)
                            if any(s not in declarations for s in syms):
                                continue
                            expr=f"M2C_FIELD({ref.base}, const Copy{n} *, {ref.offset:#x})"
                        elif strategy=="registers" and ref.base=="stack":
                            key=("stack",ref.offset)
                            if not stack.allows(key,n):continue
                            expr=stack.reference(key,n,True)
                        else:
                            continue
                        count=min(n,len(raw)-slot)
                        raw[slot:slot+count]=[expr]
                        if params:
                            params[slot:slot+count]=[f"Copy{n}"]
                        changed=True
                    if not changed:continue
                    sig=", ".join(params)
                    ident=zlib.crc32((ret+"/"+sig).encode())
                    alias=f"target_{int(m[2],16):08x}_a{ident}"
                    new_decls.add(f"extern {ret} {alias}({sig});")
                    edits.append((m.start(),end,alias+"("+", ".join(raw)+")"))
            if edits:
                src=body
                last=len(src)
                for start,end,new in sorted(edits,reverse=True):
                    if end>last:continue
                    src=src[:start]+new+src[end:]
                    last=start
                src=stack.render(src)
                src=src.replace("{","{\n    "+"\n    ".join(sorted(new_decls)),1)
                yield strategy+("_proto" if typed else "_open"),src

