"""Follow known literal addresses through ARM/Thumb branches and loop backedges."""
from collections import defaultdict,deque
from functools import lru_cache
import capstone
from capstone import arm

WIDTH={arm.ARM_INS_LDR:"u32",arm.ARM_INS_LDRH:"u16",arm.ARM_INS_LDRSH:"s16",
       arm.ARM_INS_LDRB:"u8",arm.ARM_INS_LDRSB:"s8"}
SCRATCH=(arm.ARM_REG_R0,arm.ARM_REG_R1,arm.ARM_REG_R2,arm.ARM_REG_R3,arm.ARM_REG_R12)
ALWAYS=(arm.ARM_CC_AL,arm.ARM_CC_INVALID)


def immediate(o,registers):
    if o.type==arm.ARM_OP_IMM:return o.imm
    if o.type!=arm.ARM_OP_REG:return
    v=registers.get(o.reg)
    if v is None:return
    shift=o.shift
    if not shift.type:return v
    if shift.type==arm.ARM_SFT_LSL:return (v<<shift.value)&0xffffffff
    if shift.type==arm.ARM_SFT_LSR:return v>>shift.value


@lru_cache(maxsize=512)
def indexed_loads(blob,address,mode):
    cs=capstone.Cs(capstone.CS_ARCH_ARM,capstone.CS_MODE_ARM if mode=="arm" else capstone.CS_MODE_THUMB)
    cs.detail=True
    stop=address+len(blob);queue=deque([address]);states={address:{}};decoded={}
    def read(pc):
        if pc not in decoded:
            i=next(cs.disasm(blob[pc-address:pc-address+4],pc,count=1),None)
            if i:
                decoded[pc]=i.id,i.operands,i.regs_access()[1],i.cc,i.size
            else:decoded[pc]=None
        return decoded[pc]
    def offer(pc,reg):
        if not address<=pc<stop:return
        old=states.get(pc)
        if old is None:
            states[pc]=dict(reg);queue.append(pc)
        else:
            both={r:v for r,v in old.items() if reg.get(r)==v}
            if both!=old:states[pc]=both;queue.append(pc)
    while queue:
        pc=queue.popleft();rec=read(pc)
        if not rec:continue
        op,args,writes,cc,size=rec;incoming=states[pc]
        if op==arm.ARM_INS_B:
            if args and args[0].type==arm.ARM_OP_IMM:offer(args[0].imm,incoming)
            if cc not in ALWAYS:offer(pc+size,incoming)
            continue
        after=dict(incoming);dst=None;value=None
        if len(args)>=2 and args[0].type==arm.ARM_OP_REG:
            dst=args[0].reg
            if op==arm.ARM_INS_LDR and args[1].type==arm.ARM_OP_MEM:
                m=args[1].mem
                if m.base==arm.ARM_REG_PC and not m.index:
                    p=((pc+8) if mode=="arm" else (pc+4)&~3)+m.disp-address
                    if 0<=p<=len(blob)-4:value=int.from_bytes(blob[p:p+4],"little")
            elif op in (arm.ARM_INS_MOV,arm.ARM_INS_MVN):
                value=immediate(args[1],incoming)
                if value is not None and op==arm.ARM_INS_MVN:value=(~value)&0xffffffff
            elif op in (arm.ARM_INS_ADD,arm.ARM_INS_SUB,arm.ARM_INS_ORR) and len(args)==3:
                x=immediate(args[1],incoming);y=immediate(args[2],incoming)
                if x is not None and y is not None:
                    value=(x+y if op==arm.ARM_INS_ADD else x-y if op==arm.ARM_INS_SUB else x|y)&0xffffffff
        for r in writes:after.pop(r,None)
        if dst and value is not None and (cc in ALWAYS or incoming.get(dst)==value):after[dst]=value
        if op in (arm.ARM_INS_BL,arm.ARM_INS_BLX):
            for r in SCRATCH:after.pop(r,None)
        elif op==arm.ARM_INS_BX or arm.ARM_REG_PC in writes:
            if cc not in ALWAYS:offer(pc+size,incoming)
            continue
        offer(pc+size,after)
    result=defaultdict(set)
    for pc,reg in states.items():
        rec=decoded.get(pc)
        if not rec:continue
        op,args,_,_,_=rec
        if op not in WIDTH or len(args)<2 or args[1].type!=arm.ARM_OP_MEM:continue
        o=args[1];m=o.mem
        if not m.index or o.shift.type not in (0,arm.ARM_SFT_LSL):continue
        stride=(1<<o.shift.value) if o.shift.type else 1
        base=reg.get(m.base)
        if base is None and stride==1:base=reg.get(m.index)
        if base is not None and 0x01000000<=base+m.disp<0x10000000:result[base+m.disp].add((WIDTH[op],stride))
    return {k:next(iter(v)) for k,v in result.items() if len(v)==1}

