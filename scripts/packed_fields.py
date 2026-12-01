"""Recover packed byte fields from decompiler masks, shifts and read/modify/write accesses."""
import re

MEMORY=r"(?:M2C_FIELD\([^,\n]+,\s*(?:u8|s8|M2C_UNK8)\s*\*,\s*[^)\n]+\)|\*\((?:byte|u8|undefined1) \*\)\((?:\(int\))?\w+ \+ (?:0x[\da-fA-F]+|\d+)\)|\*\(\((?:u8|byte) \*\)\w+ \+ (?:0x[\da-fA-F]+|\d+)\))"
ACCESS=re.compile(MEMORY)
NUMBER=r"(?:0[xX][\da-fA-F]+|\d+)[uU]?"
EXTRACT=re.compile(r"\(u32\)\s*\(("+MEMORY+r")\s*<<\s*("+NUMBER+r")\)\s*>>\s*("+NUMBER+r")")
WRITE=re.compile(r"(?m)^([ \t]*)("+MEMORY+r")\s*([=&|]+)\s*([^;\n]+);")
HINT=re.compile(r"M2C_FIELD|\*\((?:byte|u8|undefined1) \*\)|\*\(\((?:u8|byte) \*\)")

def unwrap(text):
    text=text.strip()
    while text.startswith("(") and text.endswith(")"):
        depth=0
        for i,c in enumerate(text):
            depth+=(c=="(")-(c==")")
            if depth==0:break
        if i+1!=len(text):break
        text=text[1:-1].strip()
    return text

def number(s):
    return int(s.rstrip("uU"),0)

def field(mask,mem):
    if not 0<mask<=255:return
    pos=(mask&-mask).bit_length()-1
    width=(mask>>pos).bit_length()
    if mask!=((1<<width)-1)<<pos:return
    name=f"PackedBits{pos}_{width}"
    before=f"unsigned char : {pos}; " if pos else ""
    decl=f"struct {name} {{ {before}unsigned char value : {width}; }};"
    return f"((struct {name} *)&({mem}))->value",decl,pos

def changes(body):
    for m in EXTRACT.finditer(body):
        l,r=number(m[2]),number(m[3])
        if 0<=l<=r<32 and r-l+32-r<=8:
            item=field(((1<<(32-r))-1)<<(r-l),m[1])
            if item:yield m.start(),m.end(),item[0],item[1],"load"
    for m in WRITE.finditer(body):
        indent,mem,op,value=m.groups();value=unwrap(value)
        if op=="=":
            value=unwrap(re.sub(r"^\((u8|byte|undefined1)\)\s*","",value))
            masked=re.fullmatch(r"\(?\s*"+re.escape(mem)+r"\s*&\s*(~?)("+NUMBER+r")\s*\)?(?:\s*\|\s*(.+))?",value)
            if not masked:continue
            inv,c,expr=masked.groups();n=number(c);mask=n&255 if inv else (~n)&255
        elif op=="&=":
            c=re.fullmatch(r"(~?)("+NUMBER+r")",value)
            if not c:continue
            mask=number(c[2])&255 if c[1] else (~number(c[2]))&255;expr=None
        elif op=="|=" and re.fullmatch(NUMBER,value):
            mask=number(value);expr=value
        else:continue
        item=field(mask,mem)
        if not item:continue
        part,decl,pos=item
        if expr is None:val="0"
        else:
            expr=unwrap(expr)
            if re.fullmatch(NUMBER,expr):
                n=number(expr)
                if n&~mask:continue
                val=str(n>>pos)
            elif pos==0 and re.fullmatch(r"\w+(?:\s*&\s*"+NUMBER+r")?",expr):
                if "&" in expr:
                    v,_,n=expr.partition("&")
                    if number(n.strip())!=mask:continue
                    val=v.strip()
                elif re.search(r"\b"+re.escape(expr)+r" = [^;\n]*(?:&\s*"+str(mask)+r"|>>\s*0[xX]1[fF])\s*;",body):val=expr
                else:continue
            else:continue
        yield m.start(),m.end(),f"{indent}{part} = {val};",decl,"store"

def variants(body):
    edits=list(changes(body))
    if not edits:return
    groups=[[e] for e in edits]
    groups.extend([[e for e in edits if e[-1]==kind] for kind in ("load","store")])
    groups.append(edits)
    if len(edits)>=3:
        groups.extend(edits[i:i+length] for length in (2,3) for i in range(len(edits)-length+1))
    for group in groups:
        if not group:continue
        t=body;decls=set();end=len(body)+1
        for a,b,c,d,_ in sorted(group,reverse=True):
            if b>end:continue
            t=t[:a]+c+t[b:];decls.add(d);end=a
        yield t.replace("{","{\n    "+"\n    ".join(sorted(decls)),1)

