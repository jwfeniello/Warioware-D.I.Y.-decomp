"""Infer signed words and pointer-valued structure fields from how ARM uses each load."""
from collections import defaultdict,deque
from capstone import Cs,CS_ARCH_ARM,CS_MODE_ARM,CS_MODE_THUMB
from capstone import arm
from global_pointers import pointer_decl

LOADS={arm.ARM_INS_LDR:("u32",4),arm.ARM_INS_LDRB:("u8",1),arm.ARM_INS_LDRH:("u16",2),
       arm.ARM_INS_LDRSB:("s8",1),arm.ARM_INS_LDRSH:("s16",2)}
STORES={arm.ARM_INS_STR:("u32",4),arm.ARM_INS_STRB:("u8",1),arm.ARM_INS_STRH:("u16",2)}
ARGS=(arm.ARM_REG_R0,arm.ARM_REG_R1,arm.ARM_REG_R2,arm.ARM_REG_R3)
SIGNED_CC={arm.ARM_CC_LT,arm.ARM_CC_LE,arm.ARM_CC_GT,arm.ARM_CC_GE,arm.ARM_CC_MI,arm.ARM_CC_PL}
UNSIGNED_CC={arm.ARM_CC_HI,arm.ARM_CC_HS,arm.ARM_CC_LO,arm.ARM_CC_LS}
UNCONDITIONAL=(arm.ARM_CC_AL,arm.ARM_CC_INVALID)
FLAGS=-1


def infer(blob,address,mode,targets=None,edges=None):
    decoder=Cs(CS_ARCH_ARM,CS_MODE_ARM if mode=="arm" else CS_MODE_THUMB);decoder.detail=True
    stop=address+len(blob);decoded={};queue=deque([address])
    states={address:{reg:((i,),0) for i,reg in enumerate(ARGS)}}
    def offer(pc,state):
        if not address<=pc<stop:return
        old=states.get(pc)
        if old is None:states[pc]=state.copy();queue.append(pc)
        else:
            joined={r:v for r,v in old.items() if state.get(r)==v}
            if joined!=old:states[pc]=joined;queue.append(pc)
    def decode(pc):
        if pc not in decoded:
            ins=next(decoder.disasm(blob[pc-address:pc-address+4],pc,count=1),None)
            decoded[pc]=(ins.id,ins.operands,ins.regs_access()[1],ins.cc,ins.update_flags,ins.size) if ins else None
        return decoded[pc]
    while queue:
        pc=queue.popleft();rec=decode(pc)
        if not rec:continue
        op,args,writes,cc,update,width=rec;before=states[pc];after=dict(before)
        if op==arm.ARM_INS_B:
            if args and args[0].type==arm.ARM_OP_IMM:offer(args[0].imm,before)
            if cc not in UNCONDITIONAL:offer(pc+width,before)
            continue
        for r in writes:after.pop(r,None)
        if update:after.pop(FLAGS,None)
        dest=None;value=None
        if op in (arm.ARM_INS_CMP,arm.ARM_INS_CMN):
            dest=FLAGS
            value=tuple(before[x.reg][0] for x in args if x.type==arm.ARM_OP_REG and x.reg in before and before[x.reg][1]==0)
        elif len(args)>=2 and args[0].type==arm.ARM_OP_REG:
            dest=args[0].reg;rhs=args[1]
            if op==arm.ARM_INS_MOV and rhs.type==arm.ARM_OP_REG and not rhs.shift.type:value=before.get(rhs.reg)
            elif op in (arm.ARM_INS_ADD,arm.ARM_INS_SUB) and rhs.type==arm.ARM_OP_REG and rhs.reg in before and len(args)==3 and args[2].type==arm.ARM_OP_IMM:
                path,off=before[rhs.reg];off+=args[2].imm*(1 if op==arm.ARM_INS_ADD else -1)
                if abs(off)<=0x100000:value=(path,off)
            elif op==arm.ARM_INS_LDR and rhs.type==arm.ARM_OP_MEM and not rhs.mem.index and rhs.mem.base in before:
                path,off=before[rhs.mem.base];off+=rhs.mem.disp
                if len(path)<3 and 0<=off<=0x100000:value=(path+(off,),0)
        if dest is not None and value is not None and (cc in UNCONDITIONAL or before.get(dest)==value):after[dest]=value
        if op in (arm.ARM_INS_BL,arm.ARM_INS_BLX):
            for r in (*ARGS,arm.ARM_REG_R12,FLAGS):after.pop(r,None)
            if targets and cc in UNCONDITIONAL and args and args[0].type==arm.ARM_OP_IMM:
                called=targets.get(args[0].imm&~1)
                if called:after[ARGS[0]]=((called,),0)
        elif op==arm.ARM_INS_BX or arm.ARM_REG_PC in writes:
            if cc not in UNCONDITIONAL:offer(pc+width,before)
            continue
        offer(pc+width,after)
    fields=defaultdict(set);signed=set();unsigned=set()
    for pc,state in states.items():
        rec=decoded.get(pc)
        if not rec:continue
        op,args,writes,cc,_,_=rec
        if targets is not None and edges is not None:
            if op in (arm.ARM_INS_BL,arm.ARM_INS_BLX,arm.ARM_INS_B) and args and args[0].type==arm.ARM_OP_IMM:
                callee=targets.get(args[0].imm&~1)
                if callee and (op!=arm.ARM_INS_B or not address<=args[0].imm<stop):
                    for i,r in enumerate(ARGS):
                        if r in state:edges.add((callee,i,state[r]))
            if (op==arm.ARM_INS_BX and args and args[0].type==arm.ARM_OP_REG and args[0].reg==arm.ARM_REG_LR or
                op==arm.ARM_INS_POP and arm.ARM_REG_PC in writes) and ARGS[0] in state:
                edges.add((None,-1,state[ARGS[0]]))
        if cc in SIGNED_CC:signed.update(state.get(FLAGS,()))
        if cc in UNSIGNED_CC:unsigned.update(state.get(FLAGS,()))
        for j,x in enumerate(args):
            if x.type==arm.ARM_OP_REG and x.reg in state and (x.shift.type==arm.ARM_SFT_ASR or j>0 and op in (arm.ARM_INS_ASR,arm.ARM_INS_SMULL)):
                path,off=state[x.reg]
                if not off:signed.add(path)
        access=LOADS.get(op) or STORES.get(op)
        if not access or len(args)<2 or args[1].type!=arm.ARM_OP_MEM:continue
        mem=args[1].mem;src=state.get(mem.base)
        if src is None:continue
        path,base=src;off=base+mem.disp
        if not 0<=off<=0x100000:continue
        stride=0
        if mem.index:
            shift=args[1].shift
            stride=-1 if shift.type not in (0,arm.ARM_SFT_LSL) else 1<<shift.value
        fields[path].add((off,*access,stride))
    for path,items in fields.items():
        changed={(off,"s32" if t=="u32" and path+(off,) in signed-unsigned else t,w,stride) for off,t,w,stride in items}
        fields[path]=changed
    return fields


def receiver(label,path,observations):
    uses=observations.get(path)
    if not uses:return
    result=pointer_decl(label,uses,0x100000)
    if not result:return
    parent,external=result;typ=external.removeprefix("extern ").removesuffix(label+";").strip()
    definitions=[]
    for off,_,w,stride in sorted(uses):
        if w!=4 or stride or path+(off,) not in observations:continue
        field_name=f"field_{off:x};"
        if parent and field_name not in parent:continue
        if not parent and (off or typ not in ("u32 *","s32 *")):continue
        child=receiver(label+f"_field{off:x}",path+(off,),observations)
        if not child:continue
        inner,body=child
        if parent:
            old=parent
            for t in ("u32","s32"):parent=parent.replace(f"    {t} {field_name}",f"    {inner} {field_name}")
            if parent==old:continue
        else:typ=inner+"*"
        if body and body not in definitions:definitions.append(body)
    if parent:definitions.append(parent)
    return typ,"\n".join(definitions) or None

