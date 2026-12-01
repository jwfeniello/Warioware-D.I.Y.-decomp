"""Normalize untyped ARM byte addresses to C pointers of observed access widths."""
import re

IDENT=r"(?:arg\d+|temp_\w+|var_\w+|sp[0-9A-F]+)"
TYPE=r"(?:s(?:8|16|32|64)|u(?:8|16|32|64)|M2C_UNK(?:8|16|32|64)?|void|int)"
VARIABLE=re.compile(r"\b("+TYPE+r")([ \t]*\**)[ \t]*\b("+IDENT+r")\b")
STACK_DECL=re.compile(r"^\s*"+TYPE+r"[ \t*]+(sp[0-9A-F]+);",re.M)
LOAD_TYPES={"ldrb":"u8","ldrsb":"s8","ldrh":"u16","ldrsh":"s16","ldr":"s32",
            "strb":"u8","strh":"u16","str":"s32"}
INST=re.compile(r"^\s*(ldrsh|ldrsb|ldrh|ldrb|ldr|strh|strb|str)(?:eq|ne|lt|gt|ge|le|hi|lo|cc|cs|pl|mi)?\s+\w+, \[sp(?:, #(0x[\da-f]+|\d+))?\]",re.M)
DEREF=re.compile(r"(^[ \t]*|(?<=[=,(+!;?:])[ \t]*|\breturn[ \t]+)\*(\(?)[ \t]*("+IDENT+r")\b",re.M)

def operands(body):
    types={}
    for match in VARIABLE.finditer(body):
        typ,stars,name=match.groups()
        types.setdefault(name,(typ,stars.count("*")))
    for m in DEREF.finditer(body):
        _,group,name=m.groups()
        t,depth=types.get(name,("",0))
        if not t or depth>1 or depth==1 and t!="void":
            continue
        end=m.end()
        if group:
            level=1
            while end<len(body) and level:
                level+=int(body[end]=="(")-int(body[end]==")")
                end+=1
            if level:
                continue
        yield m,end,depth

def sources(body,assembly,allocation):
    locals_set=set(re.findall(r"\bsp[0-9A-F]+\b",body))-set(STACK_DECL.findall(body))
    declarations=[]
    if locals_set:
        observed={}
        for op,imm in INST.findall(assembly):
            observed.setdefault(int(imm or "0",0),set()).add(LOAD_TYPES[op])
        end=allocation[0]+4*int(allocation[1])
        for name in sorted(locals_set):
            addr=int(name[2:],16)
            kinds=observed.get(addr,set())
            if addr<end and len(kinds)==1 and re.search(r"\b"+name+r"\s*=|&"+name+r"\b",body):
                declarations.append(f"    {next(iter(kinds))} {name};")
        if declarations:
            body=body.replace("{","{\n"+"\n".join(declarations),1)
    accesses=list(operands(body))
    yield "calls",body
    if accesses:
        for width in ("u8","u16","s16","s32","s8"):
            fixed=body
            last=len(body)
            for m,end,depth in reversed(accesses):
                if end>last:
                    continue
                name=m[3]
                if m[2]:
                    rest=body[m.end():end-1]
                    address=f"((u8 *){name}{rest})"
                else:
                    address=name
                fixed=fixed[:m.start()]+m[1]+f"*({width} *)"+address+fixed[end:]
                last=m.start()
            yield "deref_"+width,fixed

