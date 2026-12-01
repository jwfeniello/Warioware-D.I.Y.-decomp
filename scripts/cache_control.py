"""Recover switch exits and scalar call types at compiler-identified differences."""
import re

TOKEN=re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[{}]|\b(?:case\s+(-?(?:0x[0-9a-fA-F]+|\d+))\s*:|default\s*:)',re.S)
TERMINAL=re.compile(r"\b(?:break|return|goto\s+\w+)\s*;\s*$")
SCALAR=re.compile(r"\b(?:unsigned short(?: int)?|signed short(?: int)?|unsigned char|signed char|unsigned int|short|char|int|u(?:8|16|32)|s(?:8|16|32)|M2C_UNK|undefined[124]?|ushort|uint)\b")


def arms(body,start):
    depth=1;labels=[]
    for t in TOKEN.finditer(body,start):
        word=t[0]
        if word=="{":depth+=1
        elif word=="}":
            depth-=1
            if depth==0:return labels,t.start()
        elif depth==1 and (word.startswith("case ") or word.startswith("default")):
            labels.append((t.start(),t.end(),int(t[1],0) if t[1] else None))
    return [],start


def control_edits(body,hot,cases):
    for switch in re.finditer(r"\bswitch\s*\([^{}\n]*\)\s*\{",body):
        labels,end=arms(body,switch.end())
        if len(labels)<2:continue
        first_line=body.count("\n",0,switch.start());last_line=body.count("\n",0,end)
        if not any(first_line-2<=l<=last_line+2 for l in hot):continue
        options=[]
        for i,(a,b,value) in enumerate(labels):
            stop=labels[i+1][0] if i+1<len(labels) else end
            options.append((value,body[b:stop]))
        def block(o):
            return "\n".join(("default:" if k is None else f"case {k}:")+t for k,t in o)
        def render(o):return body[:switch.end()]+"\n"+block(o)+body[end:]
        existing={k for k,_ in options}
        default=next((txt for k,txt in options if k is None),None)
        ordinary=[p for p in options if p[0] is not None]
        changes=[options]
        if default is not None and (default.strip()=="" or TERMINAL.fullmatch(default.strip())):
            changes.extend([ordinary,ordinary+[(None,default)],[(None,default)]+ordinary])
        for group in changes:
            yield render(group)
            for action in ("break;","return;"):
                changed=[(k,TERMINAL.sub(action+"\n",t)) for k,t in group]
                yield render(changed)
                for idx,(k,t) in enumerate(group):
                    if TERMINAL.search(t):
                        yield render(group[:idx]+[(k,TERMINAL.sub(action+"\n",t))]+group[idx+1:])
        for k in sorted(cases-existing):
            for at in range(len(ordinary)+1):
                for action in ("break;","return;"):
                    inserted=ordinary[:at]+[(k,"\n        "+action+"\n    ")]+ordinary[at:]
                    yield render(inserted+([(None,default)] if default is not None else []))
    lines=body.splitlines()
    for l in sorted(hot):
        for i in range(max(0,l-1),min(len(lines),l+2)):
            m=re.match(r"(\s*)if\s*\((.+)\)\s*(\{)?\s*$",lines[i])
            if m and i+1<len(lines):
                # Some destructor calls generate their own null test even when
                # an enclosing test guards the block that clears the pointer.
                j=i+1+(lines[i+1].strip()=="{")
                if j<len(lines) and "(*" in lines[j] and lines[j].strip().endswith(";"):
                    yield "\n".join(lines[:j]+[m[1]+"    if ("+m[2]+") {",lines[j],m[1]+"    }"]+lines[j+1:])


def signature_edits(head,body,hot,types):
    lines=body.splitlines(); hot=[i for i in hot if 0<=i<len(lines)]
    local_names=set();callees=set()
    for i in hot:
        line=lines[i]
        local_names.update(re.findall(r"\b(?:arg\w+|[a-z]+Var\w+|[a-z]+Stack\w+|(?:var|temp)_\w+|a\d+)\b",line))
        callees.update(re.findall(r"\b(target_\w+)\(",line))
    types=list(dict.fromkeys([*types,"int","unsigned int","short","unsigned short"]))
    for typ in types:
        for i,line in enumerate(lines):
            for m in SCALAR.finditer(line):
                var=re.match(r"\s+(\w+)\s*(?:,|\)|;|=)",line[m.end():])
                if var and var[1] in local_names and typ!=m[0]:
                    yield head,"\n".join(lines[:i]+[line[:m.start()]+typ+line[m.end():]]+lines[i+1:])
        for fn in callees:
            proto=re.search(r"(?m)^(?:extern\s+)?[\w \t*]+\b"+re.escape(fn)+r"\([^{};\n]*\)\s*;",head)
            if not proto:continue
            for m in SCALAR.finditer(proto[0]):
                tail=proto[0][m.end():].lstrip()
                if tail.startswith("*") or typ==m[0]:continue
                a,b=proto.start()+m.start(),proto.start()+m.end()
                yield head[:a]+typ+head[b:],body
