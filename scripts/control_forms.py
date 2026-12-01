"""Recover switch default placement, indexed writes, and grouped member initialization."""
import re
from itertools import groupby

def switches(body):
    lines=body.splitlines()
    for start,line in enumerate(lines):
        head=re.match(r"^(\s*)switch\s*\(.*\) \{$",line)
        if not head:
            continue
        indent=head[1]
        label=re.compile("^"+indent+r"(case\s+[^:]+|default):$")
        end=next((i for i in range(start+1,len(lines)) if lines[i]==indent+"}"),None)
        if end is None:
            continue
        starts=[i for i in range(start+1,end) if label.match(lines[i])]
        groups=[]
        for i in starts:
            if not groups or i!=groups[-1][-1]+1:
                groups.append([i])
            else:
                groups[-1].append(i)
        if not groups:
            continue
        for j,g in enumerate(groups[:-1]):
            if not any(lines[k].strip()=="default:" for k in g):
                continue
            stop=groups[j+1][0]
            # Moving a terminating case past the last case preserves fallthrough.
            if not re.match(r"^(return\b.*;|break;|goto\b.*;)$",lines[stop-1].strip()):
                continue
            insert=[] if re.match(r"^(return\b.*;|break;|goto\b.*;)$",lines[end-1].strip()) else [indent+"    break;"]
            rest=lines[:g[0]]+lines[stop:end]+insert
            yield "default_last_"+str(start),"\n".join(rest+lines[g[0]:stop]+lines[end:])
            yield "default_only_"+str(start),"\n".join(rest+[indent+"default:"]+lines[g[-1]+1:stop]+lines[end:])

LOOP=re.compile(r"(?m)^(?P<p> +)do \{\n(?P=p)    (?P<tmp>\w+) = (?P<base>\w+) \+ (?P<idx>\w+) \+ (?P<page>0x[0-9A-F]+);\n(?P=p)    (?P=idx) \+= 1;\n(?P=p)    M2C_FIELD\((?P=tmp), (?P<typ>[su](?:8|16|32)) \*, (?P<off>0x[0-9A-F]+|\d+)\) = (?P<val>\w+);\n(?P=p)\} while \((?P<test>[^;]+)\);")

def indexed(body):
    for i,m in enumerate(LOOP.finditer(body)):
        p,base,idx,t,val,test=(m[k] for k in ("p","base","idx","typ","val","test"))
        off=int(m["page"],0)+int(m["off"],0)
        for n,line in enumerate([
            f"*({t} *)((u8 *){base} + {off:#x} + {idx}) = {val};",
            f"*({t} *)((u8 *){base} + {idx} + {off:#x}) = {val};",
            f"M2C_FIELD((u8 *){base} + {idx}, {t} *, {off:#x}) = {val};"]):
            for style,loop in [
                ("do",f"{p}do {{\n{p}    {line}\n{p}    ++{idx};\n{p}}} while ({test});"),
                ("for",f"{p}for (; {test}; ++{idx}) {{\n{p}    {line}\n{p}}}")]:
                if style=="for":
                    before=body[:m.start()]
                    init=list(re.finditer(r"\b"+re.escape(idx)+r" = ([0-9]+);",before))
                    cond=re.fullmatch(re.escape(idx)+r" < (0x[0-9A-F]+|\d+)",test)
                    if not init or not cond or int(init[-1][1])>=int(cond[1],0):
                        continue
                yield f"indexed_{i}_{n}_{style}",body[:m.start()]+loop+body[m.end():]

STORE=re.compile(r"^( *)M2C_FIELD\(([\w&]+), ([su](?:8|16|32)) \*, (0x[0-9A-F]+|\d+)\) = (0|1);$")
def initializers(body):
    lines=body.splitlines()
    for stable,indices in groupby(range(len(lines)),lambda i:(m[1],m[2],m[5]) if (m:=STORE.match(lines[i])) else None):
        run=list(indices)
        if stable is None or len(run)<2:
            continue
        i,j=run[0],run[-1]+1
        p,base,val=stable
        targets=[lines[k].strip().split(" = ")[0] for k in run]
        name=f"fill_value_{i}"
        for kind,contents in [
                ("local",[p+"{",p+f"    s32 {name} = {val};",*(p+"    "+t+" = "+name+";" for t in targets),p+"}"]),
                ("chain",[p+" = ".join(reversed(targets))+" = "+val+";"])]:
            yield f"init_{kind}_{i}","\n".join(lines[:i]+contents+lines[j:])
        # A typed object permits the scheduler to track disjoint fields.
        offsets=[int(STORE.match(lines[k])[4],0) for k in run]
        if len(set(offsets))!=len(offsets):
            continue
        layout=[]
        cursor=0
        for k,off in sorted(zip(run,offsets),key=lambda v:v[1]):
            typ=STORE.match(lines[k])[3];size=int(typ[1:])//8
            if off<cursor or off%size:
                break
            if off>cursor:
                layout.append(f"u8 pad_{cursor:x}[{off-cursor}];")
            layout.append(f"{typ} field_{off:x};")
            cursor=off+size
        else:
            tn=f"Init_{i}"
            fields=[p+"{",p+f"    struct {tn} {{ "+" ".join(layout)+" };",p+f"    struct {tn} *state = (struct {tn} *){base};"]
            fields += [p+f"    state->field_{off:x} = {val};" for off in offsets]
            yield f"init_fields_{i}","\n".join(lines[:i]+fields+[p+"}"]+lines[j:])

def variants(body):
    yield from switches(body)
    yield from indexed(body)
    yield from initializers(body)
    lines=body.splitlines()
    groups=[]
    for stable,indices in groupby(range(len(lines)),lambda i:(m[1],m[2],m[5]) if (m:=STORE.match(lines[i])) else None):
        run=list(indices)
        if stable and len(run)>=2:
            groups.append((stable,run))
    if len(groups)>1:
        for (indent,base,val),g in reversed(groups):
            targets=[lines[k].strip().split(" = ")[0] for k in reversed(g)]
            lines[g[0]:g[-1]+1]=[indent+" = ".join(targets)+" = "+val+";"]
        yield "chains_all","\n".join(lines)

