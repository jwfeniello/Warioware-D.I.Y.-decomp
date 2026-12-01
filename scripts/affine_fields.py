"""Restore array members and counted clearing loops with typed C indexing."""
import re

NUM=r"(?:0[xX][0-9a-fA-F]+|\d+)"
NAME=r"(?:target_[0-9a-f]{8}|arg\d+|(?:temp|var)_\w+|\w+Var\d+)"
AFFINE=re.compile(r"M2C_FIELD\(\(\(("+NAME+r") \* ("+NUM+r")\) \+ ("+NAME+r") \+ ("+NAME+r")\), ([su](?:8|16|32)) \*, ("+NUM+r")\)")
CLEAR=re.compile(r"(?m)^([ \t]*)(\w+) = 0;\n\1do \{\n[ \t]*(\w+) = \2 \* ("+NUM+r");\n[ \t]*\2 = \2 \+ 1;\n[ \t]*\*\((\w+) \*\)\(\(int\)(arg\d+) \+ \3 \+ ("+NUM+r")\) = ("+NUM+r");\n\1\} while \(\2 < ("+NUM+r")\);")


def replace_groups(body,hits):
    for idx in range(max((len(opts) for _,opts in hits),default=0)):
        changes=[(m.start(),m.end(),opts[idx]) for m,opts in hits if idx<len(opts)]
        for group in ([[e] for e in changes]+([changes] if len(changes)>1 else [])):
            text=body
            for start,end,sub in reversed(group):
                text=text[:start]+sub+text[end:]
            yield text


def fields(body):
    for m in AFFINE.finditer(body):
        idx,stride,base,sub,typ,off=m.groups()
        width=int(typ[1:])//8
        decl_size=int(stride,0);field=int(off,0)
        if not 0<field<decl_size<=0x10000 or field%width or (decl_size-field)%width:continue
        record="struct ArrayRecord"
        declaration=f"{record} {{ u8 prefix[{field}]; {typ} elements[{(decl_size-field)//width}]; }};"
        e=f"(({record} *){base})[{idx}]"
        forms=[f"{e}.elements[{sub}]",f"(({typ} *)&{e})[({sub} + {off}) / {width}]",
               f"*({typ} *)((u8 *)&{e} + {sub} + {off})",
               f"*({typ} *)({sub} + (u8 *)&{e} + {off})",
               f"(({record} *)((u8 *){base}+{sub}))[{idx}].elements[0]"]
        pos=body.rfind("\n",0,m.start())+1
        for form in forms:
            text=body[:m.start()]+form+body[m.end():]
            yield text[:pos]+"    "+declaration+"\n"+text[pos:]
        for base_expr in (f"({base} + ({idx} * {stride}))",f"(({idx} * {stride}) + {base})",f"((u32)&{e})"):
            for left,right in ((base_expr,sub),(sub,base_expr)):
                refs=[f"M2C_FIELD(((u8 *)({left}) + (s32)({right})), {typ} *, {off})",
                      f"M2C_FIELD(((s32)({left}) + (u8 *)({right})), {typ} *, {off})",
                      f"M2C_FIELD(({left} + {right}), {typ} *, {off})"]
                for expr in refs:
                    text=body[:m.start()]+expr+body[m.end():]
                    if record in expr:text=text[:pos]+"    "+declaration+"\n"+text[pos:]
                    yield text


def loops(body):
    hits=[]
    for m in CLEAR.finditer(body):
        pad,i,tmp,scale,typ,base,off,val,count=m.groups()
        pre=f"{pad}{i} = 0;\n"
        index=f"((u8 *){base} + {i} * {scale})"
        addr=f"({typ} *)({index} + {off})"
        field=f"((struct ClearSlot *){index})->value"
        node=f"struct ClearSlot {{ u8 prefix[{off}]; {typ} value; }};"
        opt=[]
        exprs=[f"*({addr})",f"(({typ} *)((u8 *){base} + {off}))[{i}]",field]
        for e in exprs:
            if e==exprs[1] and int(scale,0)!=4:continue
            head=f"{pad}{{ {node}\n" if e==field else ""
            tail=f"\n{pad}}}" if head else ""
            opt.append(head+pre+f"{pad}do {{\n{pad}  {e} = {val};\n{pad}  ++{i};\n{pad}}} while ({i} < {count});"+tail)
            opt.append(head+f"{pad}for ({i}=0; {i}<{count}; ++{i}) {{\n{pad}  {e} = {val};\n{pad}}}"+tail)
            opt.append(head+pre+f"{pad}do {{\n{pad}  {typ} *element = &({e});\n{pad}  ++{i};\n{pad}  *element = {val};\n{pad}}} while ({i} < {count});"+tail)
        hits.append((m,opt))
    yield from replace_groups(body,hits)


def variants(body):
    yield from fields(body)
    yield from loops(body)

