"""Recognize contiguous ARM word objects, including address-taken locals and call arguments."""
import re
from collections import Counter

SCALAR=r"(?:[su]32|M2C_UNK|int|unsigned int)"
DECL=re.compile(r"^    ([\w ]+?\s*\**)\s*(sp[0-9A-F]+);$",re.M)
WORD_FIELD=re.compile(r"M2C_FIELD\((.+),\s*("+SCALAR+r"|[\w ]+?\s*\*)\s*\*,\s*(0x[0-9a-fA-F]+|\d+)\)")
SIMPLE=re.compile(r"^([&*]?\w+)(?:\s*\+\s*(0x[0-9a-fA-F]+|\d+))?$")
ASSIGN=re.compile(r"^([ \t]+)([^;]+?) = (.+);$")
CAST=re.compile(r"^\((?:[su]32|M2C_UNK|int|unsigned int|void \*)\)\s*")

def location(expr):
    expr=CAST.sub("",expr.strip()).strip()
    f=WORD_FIELD.fullmatch(expr)
    if f:
        base=f[1].strip()
        if base.startswith("(") and base.endswith(")"):
            base=base[1:-1]
        direct=SIMPLE.fullmatch(base)
        if not direct:
            return None
        base=direct[1]
        offset=int(f[3],0)+int(direct[2] or "0",0)
        if re.fullmatch(r"&sp[0-9A-F]+",base):
            return "stack",int(base[3:],16)+offset
        return base,offset
    if re.fullmatch(r"sp[0-9A-F]+",expr):
        return "stack",int(expr[2:],16)
    if re.fullmatch(r"\*\w+",expr):
        return expr[1:],0
    if re.fullmatch(r"target_[0-9a-f]{8}",expr):
        return "&"+expr,0
    return None

def contiguous(p,q):
    return p and q and p[0]==q[0] and q[1]==p[1]+4

class StackObjects:
    def __init__(self,body):
        self.locals={int(m[2][2:],16):(m[1].strip(),m[2]) for m in DECL.finditer(body)}
        self.blocks={}

    def allows(self,loc,n):
        base,off=loc
        if base!="stack":
            return True
        if (off,n) in self.blocks:
            return True
        if any(lo<off+4*n and off<lo+4*size for lo,size in self.blocks):
            return False
        for addr,(typ,name) in self.locals.items():
            if off<=addr<off+4*n and ((addr-off)%4 or not ("*" in typ or re.fullmatch(SCALAR,typ))):
                return False
        return off in self.locals

    def reference(self,loc,n,readonly=False):
        base,off=loc
        if base=="stack":
            self.blocks[off,n]=f"local_{off:x}_{n}"
            return self.blocks[off,n]
        return f"M2C_FIELD({base}, {'const ' if readonly else ''}Copy{n} *, {off:#x})"

    def render(self,body):
        if not self.blocks:
            return body
        mapping={}
        for (off,n),name in self.blocks.items():
            for j in range(n):
                entry=self.locals.get(off+4*j)
                if entry:
                    typ,old=entry
                    mapping[old]=f"(*({typ} *)&{name}.word[{j}])"
        def decl(m):
            return "" if m[2] in mapping else m[0]
        body=DECL.sub(decl,body)
        if mapping:
            token=re.compile(r"\b(?:"+"|".join(mapping)+r")\b")
            body=token.sub(lambda m:mapping[m[0]],body)
        decls="\n".join(f"    Copy{n} {name};" for (_,n),name in self.blocks.items())
        return body.replace("{","{\n"+decls,1)

def copy_runs(lines,stack):
    triples=[]
    for line in lines:
        match=ASSIGN.match(line)
        triples.append((match[1],location(match[2]),location(match[3])) if match else None)
    out=[]
    i=0
    changed=False
    while i<len(lines):
        first=triples[i]
        if not first or not first[1] or not first[2]:
            out.append(lines[i]);i+=1;continue
        n=1
        while n<8 and i+n<len(lines):
            prev,curr=triples[i+n-1],triples[i+n]
            if not curr or curr[0]!=first[0] or not contiguous(prev[1],curr[1]) or not contiguous(prev[2],curr[2]):
                break
            n+=1
        _,dst,src=first
        if n<2 or not stack.allows(dst,n) or not stack.allows(src,n) or dst[0]==src[0] and abs(dst[1]-src[1])<4*n:
            out.append(lines[i]);i+=1;continue
        out.append(first[0]+stack.reference(dst,n)+" = "+stack.reference(src,n,True)+";")
        changed=True
        i+=n
    return out,changed

def call_args(text,start):
    depth=0
    parts=[]
    begin=start
    for i in range(start,len(text)):
        c=text[i]
        if c=="(":
            depth+=1
        elif c==")":
            if depth==0:
                parts.append(text[begin:i].strip())
                return parts,i+1
            depth-=1
        elif c=="," and depth==0:
            parts.append(text[begin:i].strip());begin=i+1
    return [],start

def call_objects(lines,stack):
    # A load used as an outgoing argument can cross pure register computations.
    available={}
    changed=False
    out=[]
    for line in lines:
        previous=line
        for call in reversed(list(re.finditer(r"\btarget_[0-9a-f]{8}\(",line))):
            args,end=call_args(line,call.end())
            if len(args)<2:
                continue
            locs=[location(a) or available.get(CAST.sub("",a)) for a in args]
            combined=[]
            i=0
            while i<len(args):
                n=1
                while n<8 and i+n<len(args) and contiguous(locs[i+n-1],locs[i+n]):
                    n+=1
                if n>1 and stack.allows(locs[i],n):
                    combined.append(stack.reference(locs[i],n,True))
                    i+=n;changed=True
                else:
                    combined.append(args[i]);i+=1
            if len(combined)!=len(args):
                line=line[:call.end()]+", ".join(combined)+")"+line[end:]
        out.append(line)
        assign=ASSIGN.match(previous)
        if assign and re.fullmatch(r"(?:outgoing_|temp_|var_)\w+",assign[2]):
            rhs=location(assign[3])
            available.pop(assign[2],None)
            if rhs:
                available[assign[2]]=rhs
            elif re.search(r"\btarget_[0-9a-f]{8}\(",assign[3]):
                available.clear()
        elif previous.strip() and not re.match(r"^(?:[\w ]+\**\s+\w+;|[{}])$",previous.strip()):
            available.clear()
    return out,changed

def variants(body):
    for mode in ("copy","args","both"):
        stack=StackObjects(body)
        lines=body.splitlines()
        changed=False
        if mode!="args":
            lines,changed=copy_runs(lines,stack)
        if mode!="copy":
            lines,updated=call_objects(lines,stack)
            changed|=updated
        if changed:
            yield mode,stack.render("\n".join(lines))

