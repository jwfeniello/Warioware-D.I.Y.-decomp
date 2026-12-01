"""Track field accesses through pointers loaded from named globals in retail ARM code."""
from collections import defaultdict
from functools import lru_cache
import capstone
from capstone import arm

WIDTH={"ldr":("u32",4),"str":("u32",4),"ldrb":("u8",1),"strb":("u8",1),
       "ldrh":("u16",2),"strh":("u16",2),"ldrsb":("s8",1),"ldrsh":("s16",2)}
CALL_SCRATCH=(arm.ARM_REG_R0,arm.ARM_REG_R1,arm.ARM_REG_R2,arm.ARM_REG_R3,arm.ARM_REG_R12)
CONDS=("eq","ne","hs","lo","mi","pl","vs","vc","hi","ls","ge","lt","gt","le","cs","cc")


@lru_cache(maxsize=256)
def pointer_uses(data,address,mode,arguments=False,keep_calls=False):
    cs=capstone.Cs(capstone.CS_ARCH_ARM,capstone.CS_MODE_ARM if mode=="arm" else capstone.CS_MODE_THUMB)
    cs.detail=True
    regs={reg:("pointer",-(i+1),0) for i,reg in enumerate(CALL_SCRATCH[:4])} if arguments else {}
    fields=defaultdict(set);callees=set()
    for ins in cs.disasm(data,address):
        original=ins.mnemonic.split(".")[0];op=original
        conditional=False
        if original[-2:] in CONDS and original[:-2] in (*WIDTH,"add","sub","mov","bl","b"):
            conditional=True;op=original[:-2]
        args=ins.operands
        if keep_calls and op in ("bl","blx","b") and args and args[0].type==arm.ARM_OP_IMM:
            if regs.get(arm.ARM_REG_R0)==("pointer",-1,0):callees.add(args[0].imm&~1)
        value=None
        if len(args)>=2 and args[0].type==arm.ARM_OP_REG:
            if op in WIDTH and args[1].type==arm.ARM_OP_MEM:
                o=args[1];m=o.mem;t,width=WIDTH[op]
                base=regs.get(m.base);index=regs.get(m.index)
                if m.base==arm.ARM_REG_PC and op=="ldr" and not m.index:
                    pc=ins.address+8 if mode=="arm" else (ins.address+4)&~3
                    pos=pc+m.disp-address
                    if 0<=pos<=len(data)-4:
                        a=int.from_bytes(data[pos:pos+4],"little")
                        if 0x01000000<=a<0x03000000:value=("literal",a,0)
                elif base:
                    kind,a,off=base
                    if kind=="literal" and not m.index and op=="ldr" and off+m.disp==0:
                        value=("pointer",a,0)
                    if kind=="pointer":
                        stride=0
                        if m.index:
                            if o.shift.type not in (0,arm.ARM_SFT_LSL):stride=-1
                            else:stride=1<<o.shift.value
                        fields[a].add((off+m.disp,t,width,stride))
                elif index and index[0]=="pointer" and not o.shift.type:
                    fields[index[1]].add((index[2]+m.disp,t,width,1))
            elif op=="mov" and args[1].type==arm.ARM_OP_REG and not args[1].shift.type:
                value=regs.get(args[1].reg)
            elif op in ("add","sub","adds","subs") and len(args)==3 and args[1].type==arm.ARM_OP_REG:
                base=regs.get(args[1].reg);rhs=args[2]
                if base and rhs.type==arm.ARM_OP_IMM:
                    kind,a,off=base
                    value=(kind,a,off+rhs.imm*(-1 if op.startswith("sub") else 1))
        for r in ins.regs_access()[1]:regs.pop(r,None)
        if op in ("bl","blx"):
            for r in CALL_SCRATCH:regs.pop(r,None)
        if value and not conditional:regs[args[0].reg]=value
        if op in ("b","bx") or op=="pop" and "pc" in ins.op_str:regs.clear()
    return (dict(fields),callees) if keep_calls else dict(fields)


def pointer_decl(name,uses,maximum=0x20000):
    if not uses:return
    ordinary=defaultdict(set);array=set()
    for off,t,width,stride in uses:
        if off<0 or off>maximum:continue
        if stride:array.add((t,width,stride,off))
        else:ordinary[off].add((t,width))
    if array:
        widths={width for t,width,stride,off in array}
        if len(widths)==1:
            w=next(iter(widths))
            if all(stride==w and off%w==0 for t,_,stride,off in array) and all(all(width==w for t,width in kinds) and off%w==0 for off,kinds in ordinary.items()):
                sign=any(t.startswith("s") for t,w,s,o in array)
                return None,f"extern {'s' if sign else 'u'}{w*8} *{name};"
    if not ordinary:return None,f"extern void *{name};"
    fields=[];cursor=0
    for off,types in sorted(ordinary.items()):
        widths={w for t,w in types}
        if len(widths)!=1 or off<cursor:continue
        w=next(iter(widths))
        if off%w:continue
        if off>cursor:fields.append(f"    u8 padding_{cursor:x}[{off-cursor}];")
        sign=any(t.startswith("s") for t,w in types)
        fields.append(f"    {'s' if sign else 'u'}{8*w} field_{off:x};")
        cursor=off+w
    if not fields:return
    label="Data_"+name.removeprefix("data_")
    if len(ordinary)==1 and 0 in ordinary:
        t=fields[-1].strip().split()[0]
        return None,f"extern {t} *{name};"
    return "struct "+label+" {\n"+"\n".join(fields)+"\n};",f"extern struct {label} *{name};"

