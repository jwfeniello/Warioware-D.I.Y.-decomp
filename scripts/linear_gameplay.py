"""Build C statements for linear ARM routines using verified memory widths and callee prototypes."""
from collections import Counter
from dataclasses import dataclass
import re
import struct
import zlib
import linear_stack
import linear_guards
from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM

REG=r"(?:r(?:1[0-2]|[0-9])|sb|sl|fp|ip|sp|lr|pc)"
NUM=r"-?(?:0x[\da-f]+|\d+)"
MEM=re.compile(rf"({REG}), \[({REG})(?:, (#?{NUM}|{REG})(?:, (lsl|asr|lsr) #({NUM}))?)?\]")
DATA_TYPES={"ldr":"u32","str":"u32","ldrb":"u8","strb":"u8","ldrsb":"s8","ldrh":"u16","strh":"u16","ldrsh":"s16"}
SHIFT={"lsl":"<<","lsr":">>","asr":">>"}
BLOCKS={i:f"typedef struct {{ u32 words[{i}]; }} GameWords{i};" for i in range(2,17)}

@dataclass(frozen=True)
class Value:
    base:str
    off:int=0

def ctext(x):
    if isinstance(x,int):
        return hex(x)+"u" if x>=10 else str(x)
    if x.base=="stack":
        raise ValueError("address-taken local")
    if not x.off:return x.base
    op="+" if x.off>0 else "-"
    return f"({x.base} {op} {hex(abs(x.off))})"

def math(op,x,y):
    if isinstance(y,int):
        if op=="sub":return math("add",x,-y)
        if op=="add":
            if isinstance(x,int):return (x+y)&0xffffffff
            return Value(x.base,x.off+y)
    if isinstance(x,int) and op=="add":return math(op,y,x)
    ops={"add":"+","sub":"-","and":"&","orr":"|","eor":"^","mul":"*","lsl":"<<","lsr":">>","asr":">>","bic":"& ~"}
    if op=="rsb":return math("sub",y,x)
    if op not in ops:raise ValueError(op)
    left=ctext(x)
    if op=="asr":left=f"(s32)({left})"
    return Value(f"({left} {ops[op]} {ctext(y)})")

def simple_type(t):
    t=t.strip()
    if not t or t=="void":return t
    if "*" in t:return "void *"
    if t not in {"int","u8","u16","u32","s8","s16","s32","s64","u64","char","unsigned int"}:raise ValueError("unsupported type")
    return t

def generate(blob,address,refs,protos,ident,typed=True,returns=True,aggregate=False,objects=None,guards=False,loops=False,tails=False,compound=False):
    if len(blob)%4:return
    signature=protos.get(address)
    if not signature:return
    try:return _generate(blob,address,refs,protos,ident,signature,typed,returns,aggregate,objects,guards,loops,tails,compound)
    except (KeyError,ValueError,IndexError):return

def _generate(blob,address,refs,protos,ident,signature,typed,returns,aggregate=False,objects=None,guards=False,loops=False,tails=False,compound=False):
    ret,params=signature
    ret=simple_type(ret)
    if not ret:raise ValueError("unknown return type")
    params=[simple_type(t) for t in params if t and t!="void"]
    layout,incoming=linear_stack.frame_layout(blob,address,objects) if objects is not None else ((),{})
    if incoming:
        highest=max(incoming)+4
        if highest>40:raise ValueError("excessive argument count")
        while len(params)<=highest:
            observed=incoming.get(len(params)-4,set())
            params.append(next(iter(observed)) if len(observed)==1 else "u32")
    if any(t in ("s64","u64") for t in params) or ret in ("s64","u64"):raise ValueError("wide signature")
    regs={"sp":Value("stack")};frame={};statements=[];loads=set();calls={}
    types={};locals_=[];pieces={}
    def render(v):
        if isinstance(v,Value) and v.base=="stack" and objects is not None:
            loc=linear_stack.located(layout,v.off)
            if loc:
                name,offset=loc
                return f"((u32){name} + {offset})" if offset else f"((u32){name})"
            if 0<=v.off and 4+v.off//4<len(params):
                return f"((u32)&arg{4+v.off//4} + {v.off%4})"
        return ctext(v)
    def operand(s):
        if s.startswith("#"):return int(s[1:],0)
        return regs[s]
    def local(expr,t="u32",effect=False):
        name=("result" if effect else "value")+str(len(locals_))
        locals_.append(name);types[name]=t;statements.append((name,expr,effect))
        return Value(name)
    def cast(t,v):
        exp=render(v)
        return f"({t})({exp})" if t not in ("u32","unsigned int","s32","int") else exp
    def memory(ptr,t):
        q="volatile " if isinstance(ptr,int) and 0x4000000<=ptr<0x5000000 else ""
        return f"*({q}{t} *)({render(ptr)})"
    def load_words(ptr,count):
        if isinstance(ptr,Value) and ptr.base=="stack" and not linear_stack.located(layout,ptr.off):
            entries=[frame[ptr.off+4*i] for i in range(count)]
            return local("(GameWords"+str(count)+"){{"+", ".join(ctext(v) for v in entries)+"}}",f"GameWords{count}")
        return local(memory(ptr,f"GameWords{count}"),f"GameWords{count}")
    def literal(at):
        if not address<=at<=address+len(blob)-4:raise ValueError("literal outside function")
        loc=refs.get(at)
        val=struct.unpack_from("<I",blob,at-address)[0]
        if loc and loc[0]=="load":
            s=f"target_{loc[1]:08x}";loads.add(s)
            return Value("((u32)"+s+")",val-loc[1])
        return val
    for i,t in enumerate(params):
        name=f"arg{i}"
        v=Value("((u32)"+name+")") if t=="void *" else Value(name)
        if i<4:regs[f"r{i}"]=v
        else:frame[(i-4)*4]=v
    decoder=Cs(CS_ARCH_ARM,CS_MODE_ARM)
    ended=False
    flags=None
    live=True
    scopes=[]
    loop_state=[]
    used_merged_flags=False
    def snapshot():
        return regs.copy(),frame.copy(),flags,live
    def merge(condition,then,otherwise):
        if not then[3]:return otherwise
        if not otherwise[3]:return then
        def values(left,right):
            result={}
            for key in left.keys() & right.keys():
                x,y=left[key],right[key]
                if x==y:result[key]=x
                elif key!="sp":
                    try:result[key]=Value(f"({condition} ? {render(x)} : {render(y)})")
                    except ValueError:pass
            return result
        merged_flags=then[2] if then[2]==otherwise[2] else None
        if compound and merged_flags is None and then[2] is not None and otherwise[2] is not None:
            merged_flags=("selected",condition,then[2],otherwise[2])
        return values(then[0],otherwise[0]),values(then[1],otherwise[1]),merged_flags,True
    stream=linear_guards.events(blob,address,loops,tails) if guards else (
        ("op",ins.mnemonic,ins.op_str,ins.address) for ins in decoder.disasm(blob,address))
    for event,op,s,at in stream:
        if event=="tail":continue
        if event=="loop":
            if not live:raise ValueError("unreachable loop")
            carried={}
            for r in op:
                if r not in regs:continue
                carried[r]=local(render(regs[r]))
                regs[r]=carried[r]
            loop_state.append(carried)
            flags=None
            statements.append((None,"do {","control"))
            continue
        if event=="repeat":
            carried=loop_state.pop()
            if any(r not in regs for r in carried):
                raise ValueError("unknown loop-carried value")
            pred=local(linear_guards.predicate(op,flags,render),"s32")
            future={r:local(render(regs[r])) for r in carried if r in regs and regs[r]!=carried[r]}
            names={v.base for v in carried.values()}
            for r,value in list(regs.items()):
                if r in carried or not isinstance(value,Value) or value.base=="stack":continue
                if names.intersection(re.findall(r"\bvalue\d+\b",value.base)):
                    regs[r]=local(render(value))
            for r,v in future.items():
                statements.append((None,carried[r].base+" = "+v.base,True))
            regs.update({r:v for r,v in carried.items() if r in regs})
            statements.append((None,"} while ("+pred.base+");","control"))
            flags=None
            continue
        if event=="if":
            if flags and flags[0]=="selected":used_merged_flags=True
            condition=linear_guards.predicate(op,flags,render) if live else "0"
            scopes.append([condition,snapshot(),None])
            statements.append((None,"if ("+condition+") {","control"))
            continue
        if event=="else":
            scopes[-1][2]=snapshot()
            regs,frame,flags,live=scopes[-1][1]
            regs,frame=regs.copy(),frame.copy()
            statements.append((None,"} else {","control"))
            continue
        if event=="end":
            condition,before,then=scopes.pop()
            after=snapshot()
            regs,frame,flags,live=merge(condition,then or after,after if then is not None else before)
            statements.append((None,"}","control"))
            continue
        if not live:continue
        if event=="return":
            expr="return "+cast(ret,regs["r0"]) if returns and ret!="void" else "return"
            statements.append((None,expr,True))
            live=False
            ended=True
            continue
        parts=s.split(", ")
        if guards and op in ("cmp","tst"):
            a,b=operand(parts[0]),operand(parts[1])
            if len(parts)==3:
                shift,imm=parts[2].split(" ")
                if shift not in SHIFT:raise ValueError("shifted comparison")
                b=math(shift,b,operand(imm))
            flags=("cmp",a,b) if op=="cmp" else ("result",math("and",a,b),0)
            continue
        sets_flags=guards and op in ("movs","lsls","lsrs","asrs","adds","subs","ands","eors")
        if sets_flags:
            op=op[:-1]
            if op=="sub" and len(parts)==3:flags=("cmp",operand(parts[1]),operand(parts[2]))
        if op in ("push","pop"):
            rr=s.strip("{}").split(", ")
            if op=="pop" and "pc" in rr:ended=True;break
            regs["sp"]=math("add",regs["sp"],len(rr)*(-4 if op=="push" else 4))
            if op=="pop":
                for x in rr:regs.pop(x,None)
            continue
        if (op=="bx" and s=="lr") or (op=="mov" and s=="pc, lr"):ended=True;break
        if op in ("mov","mvn") and len(parts)==2:
            v=operand(parts[1])
            regs[parts[0]]=v if op=="mov" else ((~v)&0xffffffff if isinstance(v,int) else Value("~("+ctext(v)+")"))
        elif op in ("add","sub","rsb","and","orr","eor","bic","mul","lsl","lsr","asr") and len(parts) in (3,4):
            v=operand(parts[2])
            if len(parts)==4:
                shift,imm=parts[3].split(" ")
                if shift not in SHIFT:raise ValueError("shift")
                v=math(shift,v,operand(imm))
            regs[parts[0]]=math(op,operand(parts[1]),v)
        elif op=="mla" and len(parts)==4:
            regs[parts[0]]=math("add",math("mul",operand(parts[1]),operand(parts[2])),operand(parts[3]))
        elif op in ("ldm","ldmib","ldmda","ldmdb","stm","stmib","stmda","stmdb"):
            m=re.fullmatch(r"("+REG+r")(!?), \{([^}]+)\}",s)
            if not m:raise ValueError("invalid multiple transfer")
            base,write,words=m.groups();rr=words.split(", ");count=len(rr)
            if count not in BLOCKS or "pc" in rr:raise ValueError("unsupported register list")
            initial=regs[base];off=4 if op.endswith("ib") else -4*count if op.endswith("db") else -4*(count-1) if op.endswith("da") else 0
            ptr=math("add",initial,off)
            if op.startswith("ldm"):
                value=load_words(ptr,count)
                for j,r in enumerate(rr):
                    v=Value(f"{value.base}.words[{j}]");regs[r]=v;pieces[v]=value,j,count
            elif isinstance(ptr,Value) and ptr.base=="stack" and not linear_stack.located(layout,ptr.off):
                for j,r in enumerate(rr):frame[ptr.off+j*4]=regs[r]
            else:
                vals=[regs[r] for r in rr];group=pieces.get(vals[0])
                if group and group[1]==0 and group[2]==count and all(pieces.get(v)==(group[0],j,count) for j,v in enumerate(vals)):
                    expr=ctext(group[0])
                else:expr="(GameWords"+str(count)+"){{"+", ".join(ctext(v) for v in vals)+"}}"
                statements.append((None,memory(ptr,f"GameWords{count}")+" = "+expr,True))
            if write:regs[base]=math("add",initial,4*count*(-1 if op.endswith(("da","db")) else 1))
        elif op in DATA_TYPES:
            m=MEM.fullmatch(s)
            if not m:raise ValueError("address mode")
            reg,base,delta,shift,amount=m.groups()
            off=operand(delta) if delta else 0
            if shift:off=math(shift,off,int(amount,0))
            if base=="pc" and op=="ldr":regs[reg]=literal(at+8+off);continue
            ptr=math("add",regs[base],off);typ=DATA_TYPES[op]
            if isinstance(ptr,Value) and ptr.base=="stack" and not linear_stack.located(layout,ptr.off):
                if typ=="u32":
                    if op=="str":frame[ptr.off]=regs[reg]
                    else:regs[reg]=frame[ptr.off]
                elif objects is not None and ptr.off>=0 and op.startswith("ldr"):
                    v=frame[ptr.off&~3]
                    if ptr.off%4:v=math("lsr",v,8*(ptr.off%4))
                    regs[reg]=Value(cast(typ,v))
                else:raise ValueError("typed stack object")
            else:
                expr=memory(ptr,typ)
                if op.startswith("ldr"):regs[reg]=local(expr,typ,"volatile" in expr)
                else:statements.append((None,expr+" = "+render(regs[reg]),True))
        elif op in ("bl","blx") and s.startswith("#"):
            flags=None
            a=int(s[1:],0)
            fn=f"target_{(a|int(op=='blx')):08x}";rt,pt=protos[a];rt=simple_type(rt)
            if not rt:raise ValueError("unknown call")
            pt=[simple_type(t) for t in pt if t and t!="void"]
            if any(t in ("u64","s64") for t in pt):raise ValueError("wide call argument")
            vals=[regs[f"r{i}"] if i<4 else frame[regs["sp"].off+(i-4)*4] for i in range(len(pt))]
            if not typed:
                pt=["u32"]*len(pt)
                if rt not in ("void","s64","u64"):rt="u32"
            if aggregate:
                newargs=[];newtypes=[];i=0
                while i<len(vals):
                    g=pieces.get(vals[i])
                    if g and g[1]==0 and i+g[2]<=len(vals) and all(pieces.get(v)==(g[0],j,g[2]) for j,v in enumerate(vals[i:i+g[2]])):
                        newargs.append(g[0]);newtypes.append("GameWords"+str(g[2]));i+=g[2]
                    else:newargs.append(vals[i]);newtypes.append(pt[i]);i+=1
                if newtypes!=pt:
                    pt,vals=newtypes,newargs;fn+=f"_a{zlib.crc32(','.join(pt).encode())}"
            calls[fn]=f"extern {rt} {fn}("+(", ".join(pt) or "void")+");"
            args=", ".join(ctext(v) if t.startswith("GameWords") else cast(t,v) for t,v in zip(pt,vals))
            for r in ("r0","r1","r2","r3","ip","lr"):regs.pop(r,None)
            expr=f"{fn}({args})"
            if rt=="void":statements.append((None,expr,True))
            else:
                result=local(expr,rt,True)
                if rt in ("s64","u64"):
                    regs["r0"]=Value("((u32)"+result.base+")")
                    regs["r1"]=Value("((u32)((u64)"+result.base+" >> 32))")
                elif rt=="void *":regs["r0"]=Value("((u32)"+result.base+")")
                else:regs["r0"]=result
        else:raise ValueError(op)
        if sets_flags and not (op=="sub" and len(parts)==3):
            flags=("result",regs[parts[0]],0)
    if not ended or guards and live or compound and not used_merged_flags:return
    if not returns:ret="void"
    if not guards and ret!="void":
        statements.append((None,"return "+cast(ret,regs["r0"]),True))
    uses=Counter(re.findall(r"\b(?:value|result)\d+\b"," ".join(e for n,e,s in statements)))
    lines=list(linear_stack.declarations(layout))
    if guards:
        lines.extend(f"    {types[n]} {n};" for n in locals_ if uses[n])
    depth=1
    for name,expr,effect in statements:
        if guards:
            if effect=="control":
                if expr.startswith("}"):depth-=1
                lines.append("    "*depth+expr)
                if expr.endswith("{"):depth+=1
            elif name and uses[name]:lines.append("    "*depth+f"{name} = {expr};")
            elif effect:lines.append("    "*depth+expr+";")
            continue
        if not name or not uses[name]:
            if effect:lines.append("    "+expr+";")
        else:lines.append(f"    {types[name]} {name} = {expr};")
    decls=set(calls.values())|{f"extern u8 {s}[];" for s in loads if s not in calls}
    signature=", ".join(t+" arg"+str(i) for i,t in enumerate(params)) or "void"
    return f"{ret} {ident}({signature}) {{\n"+"\n".join(lines)+"\n}",decls

