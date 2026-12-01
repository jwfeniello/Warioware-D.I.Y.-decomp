"""Recover vtable recipients and struct copies from scalar m2c expressions."""
import re

DEFS=[f"typedef struct {{ u32 word[{n}]; }} Copy{n};" for n in range(2,9)]
FIELD=r"M2C_FIELD\(([&*\w]+), (?:s32|u32|M2C_UNK) \*, (0x[0-9A-Fa-f]+|\d+)\)"
COPY=re.compile(r"^(\s*)"+FIELD+r" = (?:\((?:s32|u32|M2C_UNK)\) )?"+FIELD+r";$")
VCALL=re.compile(r"M2C_FIELD\((?:\*(\w+)|M2C_FIELD\(\s*(\w+)\s*,\s*(?:s32|u32|M2C_UNK)\s*\*,\s*0(?:x0+)?\s*\)),\s*(?:\w+[ *]*)\(\*\*\)\([^()\n]*\),\s*(?:0x[\dA-Fa-f]+|\d+)\)\(")

def receiver_variants(body):
    positions=[]
    for m in VCALL.finditer(body):
        obj=m[1] or m[2]
        after=body[m.end():].lstrip()
        if re.match(re.escape(obj)+r"\s*[,)]",after):
            continue
        positions.append((m.end(),obj+("" if after.startswith(")") else ", ")))
    if positions:
        def changed(sites):
            result=body
            for pos,text in reversed(sites):
                result=result[:pos]+text+result[pos:]
            return result
        yield "this_all",changed(positions)
        if 1<len(positions)<=12:
            for i,site in enumerate(positions):
                yield "this_"+str(i),changed([site])

def aggregate_variant(body):
    lines=body.splitlines()
    changes=[]
    i=0
    while i<len(lines):
        m=COPY.match(lines[i])
        if not m:
            i+=1
            continue
        indent,dst,d,src,s=m.groups()
        d,s=int(d,0),int(s,0)
        n=1
        while n<8 and i+n<len(lines):
            q=COPY.match(lines[i+n])
            if not q or q[1]!=indent or q[2]!=dst or q[4]!=src or int(q[3],0)!=d+n*4 or int(q[5],0)!=s+n*4:
                break
            n+=1
        if n>=2 and (dst!=src or abs(s-d)>=4*n):
            left=f"M2C_FIELD({dst}, Copy{n} *, {d:#x})"
            right=f"M2C_FIELD({src}, const Copy{n} *, {s:#x})"
            changes.append((i,n,indent+left+" = "+right+";"))
        i+=n
    if changes:
        for start,n,replacement in reversed(changes):
            lines[start:start+n]=[replacement]
        return "\n".join(lines)

def variants(body):
    copies=aggregate_variant(body)
    if copies:
        yield "aggregate",copies
    yield from receiver_variants(body)
    if copies:
        for key,source in receiver_variants(copies):
            yield "aggregate_"+key,source

