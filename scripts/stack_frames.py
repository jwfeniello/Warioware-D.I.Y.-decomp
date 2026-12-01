"""Recover address-taken stack objects from m2c's ARM stack offsets."""
import re

LOCAL=re.compile(r"^    ([\w ]+?\s*\**)\s*(sp[0-9A-F]+);$",re.M)
SIZE={"s8":1,"u8":1,"char":1,"s16":2,"u16":2,"s32":4,"u32":4,"M2C_UNK":4,
      "M2C_UNK8":1,"M2C_UNK16":2,"M2C_UNK32":4,"f32":4,"s64":8,"u64":8,"f64":8,
      "M2C_UNK64":8,"int":4,"unsigned int":4}

def allocations(assembly):
    result={}
    for match in re.finditer(r"^(\w+): ; 0x[0-9a-f]+\n((?:    [^\n]+\n){1,12})",assembly,re.M):
        totals=0
        saved_r3=False
        for instruction in match[2].splitlines():
            line=instruction.strip()
            if line.startswith(("push ","stmdb sp!")):
                saved_r3=bool(re.search(r"\br3\b",line))
            elif line.startswith(("sub sp, sp, #","sub sp, #")):
                totals+=int(line.split("#")[1],0)
            elif line in ("mov ip, sp","mov r12, sp"):
                continue
            else:
                break
        result[match[1]]=(totals,saved_r3)
    return result

def frames(body,allocation):
    fields=[]
    for match in LOCAL.finditer(body):
        typ,name=match[1].strip(),match[2]
        size=4 if "*" in typ else SIZE.get(typ)
        if not size:
            return
        fields.append((int(name[2:],16),size,typ,name))
    if not fields or not re.search(r"&sp[0-9A-F]+\b",body):
        return
    fields.sort()
    first=fields[0][0]
    cursor=first
    layout=[]
    for addr,size,typ,name in fields:
        if addr<cursor or (addr-first)%min(4,size):
            return
        if addr!=cursor:
            layout.append(f"        u8 pad_{cursor:x}[{addr-cursor}];")
        layout.append(f"        {typ} {name};")
        cursor=addr+size
    token=re.compile(r"\b(?:"+"|".join(f[3] for f in fields)+r")\b")
    source=LOCAL.sub("",body)
    source=token.sub(lambda m:"frame."+m[0],source)
    # Treat a displacement from a local's address as an access within the aggregate.
    # Its true object may span multiple apparent m2c scalar temporaries.
    members={name:addr for addr,_,_,name in fields}
    base=re.compile(r"M2C_FIELD\(&frame\.(sp[0-9A-F]+),\s*([^,\n]+),\s*(0x[\dA-Fa-f]+|\d+)\)")
    def field(m):
        displacement=members[m[1]]-first+int(m[3],0)
        return f"M2C_FIELD(&frame, {m[2]}, {displacement:#x})"
    source=base.sub(field,source)
    totals,saved_r3=allocation
    ends={cursor}
    if totals>=cursor:
        ends.add(totals)
    if saved_r3 and totals+4>=cursor:
        ends.add(totals+4)
    for end in sorted(ends):
        padding=[f"        u8 pad_{cursor:x}[{end-cursor}];"] if end>cursor else []
        frame="\n".join(["    struct {",*layout,*padding,"    } frame;"])
        yield f"frame_{end:x}",source.replace("{","{\n"+frame,1)

