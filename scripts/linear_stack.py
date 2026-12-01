"""Recover addressable automatic objects and incoming stack parameters in linear ARM code."""
from bisect import bisect_right
from collections import defaultdict
from functools import lru_cache
import re
from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM


@lru_cache(maxsize=512)
def frame_layout(blob,address,padded):
    sp=0
    upper=0
    starts=set()
    incoming=defaultdict(set)
    narrow=set()
    for ins in Cs(CS_ARCH_ARM,CS_MODE_ARM).disasm(blob,address):
        op,s=ins.mnemonic,ins.op_str
        parts=s.split(", ")
        if op=="push":
            saved=s.strip("{}").split(", ")
            sp-=4*len(saved)
            upper=sp+(4 if padded and saved[0]=="r3" else 0)
        elif op=="pop":
            if "pc" in s:break
            sp+=4*len(parts)
        elif (op=="bx" and s=="lr") or (op=="mov" and s=="pc, lr"):break
        elif op in ("add","sub") and len(parts)==3 and parts[1]=="sp" and parts[2].startswith("#"):
            off=sp+int(parts[2][1:],0)*(1 if op=="add" else -1)
            if parts[0]=="sp":sp=off
            elif off<upper:starts.add(off)
        elif op=="mov" and len(parts)==2 and parts[1]=="sp" and parts[0]!="sp" and sp<upper:
            starts.add(sp)
        elif op in ("ldr","ldrb","ldrh","ldrsb","ldrsh","strb","strh","str"):
            operands=re.fullmatch(r"[\w]+, \[sp(?:, #(-?(?:0x[\da-f]+|\d+)))?\]",s)
            if not operands:continue
            off=sp+int(operands[1] or "0",0)
            typ={"b":"u8","h":"u16"}.get(op[-1],"u32")
            if op in ("ldrsh","ldrsb"):typ=typ.replace("u","s",1)
            if off>=0 and op.startswith("ldr"):incoming[off//4].add(typ)
            elif off<upper and typ!="u32":narrow.add(off)
    # A subword spill preceding the first escaping object has its own storage.
    for off in sorted(narrow):
        if not any(o<=off for o in starts):starts.add(off)
    starts=sorted(starts)
    return tuple((off,end) for off,end in zip(starts,starts[1:]+[upper]) if off<end),dict(incoming)


def located(layout,offset):
    i=bisect_right(layout,(offset,float("inf")))-1
    if i>=0:
        start,end=layout[i]
        if start<=offset<end:
            return f"local_{-start:x}",offset-start


def declarations(layout):
    for start,end in reversed(layout):
        size=end-start
        unit="u32" if start%4==0 and size%4==0 else "u16" if start%2==0 and size%2==0 else "u8"
        yield f"    {unit} local_{-start:x}[{size//(int(unit[1:])//8)}];"

