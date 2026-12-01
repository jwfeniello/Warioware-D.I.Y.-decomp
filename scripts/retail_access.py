"""Recover scalar memory-access widths from the original function's address calculations."""
import re
from collections import defaultdict
from functools import lru_cache
import capstone
from capstone import arm

ABS=re.compile(r"\b(?:volatile\s+)?(?:u32|s32|u16|s16|u8|s8|unsigned int|int|ushort|byte)\s*\*\s*\)\s*(?:\(\s*)?(?:0[xX]([0-9a-fA-F]{6,8})[uUlL]*|target_([0-9a-fA-F]{8}))\b")
TYPE=re.compile(r"\b(?:u32|s32|u16|s16|u8|s8|unsigned int|int|ushort|byte)\b")

@lru_cache(maxsize=768)
def accesses(data,address,mode,indexed=False):
    cs=capstone.Cs(capstone.CS_ARCH_ARM,capstone.CS_MODE_ARM if mode=="arm" else capstone.CS_MODE_THUMB)
    cs.detail=True;result=defaultdict(set);regs={}
    for ins in cs.disasm(data,address):
        operands=ins.operands;op=ins.mnemonic.split(".")[0]
        value=None;dest=None
        if len(operands)>=2 and operands[0].type==arm.ARM_OP_REG:
            dst=operands[0].reg
            if operands[1].type==arm.ARM_OP_MEM and op.startswith(("ldr","str")):
                mem=operands[1].mem
                base=(ins.address+8 if mode=="arm" else (ins.address+4)&~3) if mem.base==arm.ARM_REG_PC else regs.get(mem.base)
                index=regs.get(mem.index) if mem.index else 0
                if indexed and mem.index and op in ("ldr","ldrb","ldrsb","ldrh","ldrsh"):
                    shift=operands[1].shift
                    if not shift.type or shift.type==arm.ARM_SFT_LSL:
                        stride=1<<shift.value if shift.type else 1
                        origin=base
                        if origin is None and index is not None and stride==1:origin=index
                        if origin is not None and 0x01000000<=origin+mem.disp<0x10000000:
                            typ={"ldr":"u32","ldrh":"u16","ldrsh":"s16","ldrb":"u8","ldrsb":"s8"}[op]
                            result[origin+mem.disp].add((typ,stride))
                if base is not None and index is not None:
                    pos=base+mem.disp+index*mem.scale
                    if mem.base==arm.ARM_REG_PC and op=="ldr" and address<=pos<=address+len(data)-4:
                        value=int.from_bytes(data[pos-address:pos-address+4],"little");dest=dst
                    elif not indexed and 0x01000000<=pos<0x10000000:
                        if op in ("ldrb","strb","ldrsb"):result[pos].add(1)
                        elif op in ("ldrh","strh","ldrsh"):result[pos].add(2)
                        elif op in ("ldr","str"):result[pos].add(4)
            elif op in ("mov","movs","mvn") and operands[1].type in (arm.ARM_OP_REG,arm.ARM_OP_IMM):
                rhs=operands[1];value=rhs.imm if rhs.type==arm.ARM_OP_IMM else regs.get(rhs.reg)
                if value is not None:dest=dst;value=(~value if op=="mvn" else value)&0xffffffff
            elif len(operands)==3 and op in ("add","adds","sub","subs","orr"):
                left,right=operands[1:3]
                if left.type==arm.ARM_OP_REG and left.reg in regs and right.type==arm.ARM_OP_IMM:
                    v=regs[left.reg];d=right.imm;dest=dst
                    value=(v+d if op.startswith("add") else v-d if op.startswith("sub") else v|d)&0xffffffff
        for reg in ins.regs_access()[1]:regs.pop(reg,None)
        if op in ("bl","blx"):
            for reg in (arm.ARM_REG_R0,arm.ARM_REG_R1,arm.ARM_REG_R2,arm.ARM_REG_R3,arm.ARM_REG_R12):regs.pop(reg,None)
        if dest is not None and value is not None:regs[dest]=value
        if op in ("b","bx","pop") and (op!="pop" or "pc" in ins.op_str):regs.clear()
    return {a:next(iter(v)) for a,v in result.items() if len(v)==1}

def variants(body,data,address,mode):
    seen=accesses(data,address,mode);sets=defaultdict(list)
    for m in ABS.finditer(body):
        a=int(m[1] or m[2],16);width=seen.get(a)
        if not width:continue
        t=TYPE.search(m[0])
        orig={"unsigned int":4,"int":4,"ushort":2,"byte":1}.get(t[0])
        orig=orig or int(t[0][1:])//8
        if orig==width:continue
        signed=t[0].startswith("s") or t[0]=="int"
        replacement=("s" if signed else "u")+str(width*8)
        sets[a].append((m.start()+t.start(),m.start()+t.end(),replacement))
    choices=list(sets.values())
    if len(choices)>1:choices.append([e for group in sets.values() for e in group])
    for edits in choices:
        out=body
        for a,b,t in sorted(edits,reverse=True):out=out[:a]+t+out[b:]
        yield out

