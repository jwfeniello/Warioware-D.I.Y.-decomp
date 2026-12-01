"""Give repeated object displacements a C struct layout with the observed access widths."""
import re
from collections import Counter,defaultdict

P=r"(?:arg0|param_1|a1)"
NUM=r"(?:0[xX][\da-fA-F]+|\d+)"
KIND=r"(?:u8|s8|u16|s16|u32|s32|undefined[124]?|byte|char|short|ushort|int|uint|unsigned (?:int|char|short)|signed (?:char|short)|M2C_UNK(?:8|16|32)?)"
M2C=re.compile(r"\bM2C_FIELD\(\s*("+P+r"),\s*("+KIND+r")\s*\*,\s*("+NUM+r")\s*\)")
LOAD=re.compile(r"\*\(("+KIND+r")\s*\*\)\s*(?:\(\s*(?:\((?:int|uint|u32|s32|u8\s*\*|char\s*\*)\)\s*)?("+P+r")\s*\+\s*("+NUM+r")\s*\)|("+P+r")\b)")
IDA=re.compile(r"\*\(\(("+KIND+r")\s*\*\)("+P+r")\s*\+\s*("+NUM+r")\)")
ADDR=re.compile(r"(?:(\((?:int|uint|u32|s32|u8\s*\*|char\s*\*)\))\s*)?\b("+P+r")\s*\+\s*("+NUM+r")(?![\w*]|\s*\*)")
SIZES={"u8":1,"s8":1,"u16":2,"s16":2,"u32":4,"s32":4}
TYPES={"undefined":"u8","undefined1":"u8","undefined2":"u16","undefined4":"u32","byte":"u8",
       "char":"s8","short":"s16","ushort":"u16","int":"s32","uint":"u32","unsigned char":"u8","unsigned short":"u16","unsigned int":"u32",
       "signed char":"s8","signed short":"s16","M2C_UNK":"s32","M2C_UNK8":"s8","M2C_UNK16":"s16","M2C_UNK32":"s32"}

def variants(body):
    sig,sep,statements=body.partition("{")
    if not sep:return
    fm=re.search(r"\(\s*([\w\s*]+?)\b("+P+r")\b\s*[,)]",sig)
    if not fm:return
    first=fm[2];original_type=fm[1].strip();loads=[]
    for pattern in (M2C,LOAD,IDA):
        for m in pattern.finditer(statements):
            if pattern==M2C:p,t,o=m.groups()
            elif pattern==IDA:
                t,p,o=m.groups()
                o=str(int(o,0)*SIZES[TYPES.get(t,t)])
            else:
                t,p,o,zero=m.groups()
                if zero:p,o=zero,"0"
            if p!=first:continue
            typ=TYPES.get(t,t);off=int(o,0)
            if off%SIZES[typ]==0 and off<0x400000:loads.append((m.start(),m.end(),off,typ))
    votes=defaultdict(Counter)
    for a,b,o,t in loads:votes[o][t]+=1
    adds=[]
    for m in ADDR.finditer(statements):
        cast,p,o=m.groups();off=int(o,0)
        if p!=first or off>=0x400000 or any(a<=m.start()<b for a,b,_,_ in loads):continue
        # Uncast arithmetic on a typed pointer is element-scaled.
        if not cast and "*" in original_type and not re.search(r"\b(?:void|char|s8|u8|undefined1?|byte)\b",original_type):continue
        adds.append((m.start(),m.end(),off,cast or ("(u8 *)" if "*" in original_type else "(s32)")))
    if len(votes)<2 and len({a[2] for a in adds})<2:return
    for with_addresses in (False,True):
        assigned={o:counts.most_common(1)[0][0] for o,counts in votes.items()}
        if with_addresses:
            for _,_,o,_ in adds:assigned.setdefault(o,"u8")
        fields={};definition=["struct ObjectFields {"];cursor=0
        for o,t in sorted(assigned.items()):
            if o<cursor:continue
            if o>cursor:definition.append(f"        u8 reserved_{cursor:x}[{o-cursor}];")
            definition.append(f"        {t} field_{o:x};");fields[o]=t;cursor=o+SIZES[t]
        if not fields:continue
        definition.append("    };")
        for inline in (False,True):
            owner=f"((struct ObjectFields *){first})" if inline else "object"
            edits=[(a,b,owner+f"->field_{o:x}") for a,b,o,t in loads if fields.get(o)==t]
            if with_addresses:
                for a,b,o,cast in adds:
                    if o in fields:edits.append((a,b,f"({cast}&{owner}->field_{o:x})"))
            if not edits:continue
            t=statements
            for a,b,new in sorted(edits,reverse=True):t=t[:a]+new+t[b:]
            decl="\n    "+"\n".join(definition)
            if not inline:decl+=f"\n    struct ObjectFields *object=(struct ObjectFields *){first};"
            yield sig+"{"+decl+"\n"+t

