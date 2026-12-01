"""Infer embedded arrays from counted, constant-stride accesses in the game code."""
from collections import defaultdict
import re
from m2c_matches import BODY

NUM=r"(?:0[xX][0-9a-fA-F]+|\d+)"
NAME=r"[A-Za-z_]\w*"
INDEXED=re.compile(
    rf"\((?P<index>{NAME}) \* (?P<stride>{NUM})\) \+ "
    rf"(?P<cast>\([su]32\) )?(?:\((?P<base>arg[0-3]) \+ (?P<off>{NUM})\)|(?P<zero>arg[0-3])\b)")
SCALAR=re.compile(r"^    (?:struct \w+ |[us]\d+ ?)(?:\*+\s*)?field_([a-f0-9]+);$")


def accesses(body):
    for match in INDEXED.finditer(body):
        index=match["index"];width=int(match["stride"],0)
        if not 4<=width<=0x8000:continue
        bound=re.findall(r"\b"+re.escape(index)+r"\s*<\s*("+NUM+r")[uU]?\b",body)
        counts={int(b,0) for b in bound}
        if len(counts)!=1:continue
        count=counts.pop()
        if not 2<=count<=512 or not re.search(r"\b"+re.escape(index)+r"\s*=\s*0\b",body):continue
        off=int(match["off"] or 0,0) if match["off"] else 0
        if off+count*width>0x180000:continue
        yield match,match["base"] or match["zero"],off,width,count


def variants(body):
    matches=list(accesses(body))
    if not matches:return
    for together in [list(range(len(matches))),*([i] for i in range(len(matches)))]:
        changed=body;defs={}
        for i in reversed(together):
            m,arg,off,width,count=matches[i]
            name=f"ObjectArray_{arg}_{off:x}_{width:x}_{count}"
            prefix=f"u8 before[{off}]; " if off else ""
            defs[name]=f"    struct {name} {{ {prefix}u8 items[{count}][{width}]; }};"
            exp=f"(((struct {name} *){arg})->items[{m['index']}])"
            if m["cast"]:exp="(s32)"+exp
            changed=changed[:m.start()]+exp+changed[m.end():]
        yield changed.replace("{","{\n"+"\n".join(defs.values()),1)


def collect(directory):
    arrays=defaultdict(lambda:defaultdict(set))
    for path in directory.glob("*.c"):
        for fn in BODY.finditer(path.read_text()):
            sym=fn[2]
            for _,arg,off,width,count in accesses(fn[4]):
                arrays[sym][int(arg[-1])].add((off,width,count))
    return arrays


def layout(label, original, arrays):
    typ,definitions=original or ("void *","")
    definitions=definitions or ""
    parent="Data_"+label
    decl=re.search(r"(?m)^struct "+parent+r" \{\n.*?^\};",definitions,re.S)
    existing={}
    if decl:
        for line in decl[0].splitlines()[1:-1]:
            if "padding_" in line:continue
            field=SCALAR.fullmatch(line)
            if not field:return
            width=4 if "*" in line else int(re.search(r"\b[us](\d+)",line)[1])//8
            existing[int(field[1],16)]=(width,line)
    elif typ in ("u32 *","s32 *","u16 *","s16 *","u8 *","s8 *"):
        width=int(typ[1:-2])//8
        existing[0]=(width,f"    {typ[:-2]} field_0;")
    elif typ!="void *":return
    accepted=0
    for off,stride,count in sorted(arrays):
        size=stride*count
        if any(start<off+size and off<start+n for start,(n,_) in existing.items()):continue
        existing[off]=(size,f"    u8 items_{off:x}[{count}][{stride}];")
        accepted+=1
    if not accepted:return
    lines=["struct "+parent+" {"];cursor=0
    for off,(size,line) in sorted(existing.items()):
        if off>cursor:lines.append(f"    u8 padding_{cursor:x}[{off-cursor}];")
        lines.append(line);cursor=off+size
    lines.append("};");new="\n".join(lines)
    defs=definitions[:decl.start()]+new+definitions[decl.end():] if decl else new
    return "struct "+parent+" *",defs
