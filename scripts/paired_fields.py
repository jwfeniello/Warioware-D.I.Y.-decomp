"""Recover two-field copies when both source words are read before destination stores."""
import re


def field(expr):
    expr=expr.strip()
    expr=re.sub(r"^\((?:s32|u32|int|unsigned int)\)\s*","",expr)
    m=re.fullmatch(r"(?:M2C_FIELD|VOL_FIELD)\(([^,]+),\s*(?:s32|u32) \*,\s*(0[xX][\da-fA-F]+|\d+)\)",expr)
    if m:return m[1].strip(),int(m[2],0),expr
    m=re.fullmatch(r"(\w+)->field_([0-9a-fA-F]+)",expr)
    if m:return m[1],int(m[2],16),expr
    m=re.fullmatch(r"\*\((?:int|uint|u32|s32|undefined4) \*\)\((.+?)\s*\+\s*(0x[\da-f]+|\d+)\)",expr)
    if m:return m[1],int(m[2],0),expr
    return


def variants(body):
    lines=body.splitlines();changes=[]
    for i in range(len(lines)-1):
        pair=[re.fullmatch(r"(\s*)(.+?) = (.+);",line) for line in lines[i:i+2]]
        if not all(pair):continue
        da,db=[field(m[2]) for m in pair];sa,sb=[field(m[3]) for m in pair]
        if not (da and db and sa and sb):continue
        if da[0]!=db[0] or sa[0]!=sb[0] or db[1]-da[1]!=4 or sb[1]-sa[1]!=4:continue
        if da[0]==sa[0]:continue
        name=f"CopyPair{i}";pad=pair[0][1]
        def block(items):
            return [pad+"{"]+[pad+"    "+l for l in items]+[pad+"}"]
        ap,bp=sa[2],sb[2];aq,bq=da[2],db[2]
        choices=[]
        for typ in ("s32","u32"):
            loads=[f"{typ} first = {ap};",f"{typ} second = {bp};"]
            writes=[f"{aq} = first;",f"{bq} = second;"]
            decl=f"struct {name} {{ {typ} first, second; }};"
            choices.extend([block(loads+writes),block(loads[::-1]+writes),block([decl,f"*(struct {name} *)&({aq}) = *(const struct {name} *)&({ap});"]),
                            block([decl,f"struct {name} value = *(const struct {name} *)&({ap});",f"{aq}=value.first;",f"{bq}=value.second;"]),
                            block([decl,f"struct {name} value = {{ {ap}, {bp} }};",f"*(struct {name} *)&({aq})=value;"])])
        choices.append(block([f"*(u64 *)&({aq}) = *(const u64 *)&({ap});"]))
        changes.append((i,choices))
    for j in range(max((len(v) for _,v in changes),default=0)):
        subset=[(i,v[j]) for i,v in changes if j<len(v)]
        for group in ([[p] for p in subset]+([subset] if len(subset)>1 else [])):
            lines2=lines[:];last=len(lines2)
            for i,ls in reversed(group):
                if i+2<=last:lines2[i:i+2]=ls;last=i
            yield "\n".join(lines2)

