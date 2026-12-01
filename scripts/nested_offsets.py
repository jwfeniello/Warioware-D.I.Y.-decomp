"""Recover nested subobject addresses from successive ARM immediate additions."""
from functools import lru_cache
import re
from capstone import Cs,CS_ARCH_ARM,CS_MODE_ARM
from capstone import arm

ADDRESS=re.compile(r"(?P<base>\(\(u32\)arg0\)|\((?:int|uint|u32)\)arg0|arg0)\s*\+\s*(?P<off>0[xX][\da-fA-F]+|\d+)\b")


@lru_cache(maxsize=512)
def chains(data,address):
    cs=Cs(CS_ARCH_ARM,CS_MODE_ARM);cs.detail=True
    regs={arm.ARM_REG_R0:()};known={}
    for ins in cs.disasm(data,address):
        args=ins.operands;op=ins.mnemonic;value=None;dst=None
        if len(args)>=2 and args[0].type==arm.ARM_OP_REG and args[1].type==arm.ARM_OP_REG:
            dst=args[0].reg;old=regs.get(args[1].reg)
            if old is not None:
                if op=="mov":value=old
                elif op=="add" and len(args)==3 and args[2].type==arm.ARM_OP_IMM and 0<args[2].imm<=0x200000:
                    value=old+(args[2].imm,)
                    if len(value)>=3:known.setdefault(sum(value),set()).update(sum(value[:i]) for i in range(2,len(value)))
        for r in ins.regs_access()[1]:regs.pop(r,None)
        if dst and value is not None:regs[dst]=value
        if op in ("bl","blx"):
            for r in (arm.ARM_REG_R0,arm.ARM_REG_R1,arm.ARM_REG_R2,arm.ARM_REG_R3,arm.ARM_REG_R12):regs.pop(r,None)
        if op in ("b","bx") or arm.ARM_REG_PC in ins.regs_access()[1] and op not in ("bl","blx"):regs.clear()
    return known


def variants(body,data,address,mode):
    if mode!="arm":return
    plans=chains(data,address)
    for m in ADDRESS.finditer(body):
        end=int(m["off"],0)
        for mid in sorted(plans.get(end,())):
            if not 0<mid<end:continue
            delta=end-mid
            name=f"Node_{mid:x}";owner=f"Parent_{mid:x}";cast="(u8 *)" if m["base"]=="arg0" else "(u32)"
            head=f"    struct {name} {{ u8 prefix[{delta}]; u8 value; }};\n"
            outer=head+f"    struct {owner} {{ u8 prefix[{mid}]; struct {name} node; }};\n"
            expr=f"((struct {owner} *)arg0)->node"
            pos=body.index("{")+1
            for decl,replacement in (
                (outer,f"{cast}(&{expr}.value)"),
                (head,f"{cast}(&((struct {name} *)((u8 *)arg0 + {mid}))->value)"),
                (head,f"{cast}((u8 *)((struct {name} *)((u8 *)arg0 + {mid})) + {delta})"),
                (outer,f"{cast}((u8 *)&{expr} + {delta})"),
                (outer+f"    struct {name} *member=&{expr};\n",f"{cast}(&member->value)"),
                (head+f"    struct {name} *member=(struct {name} *)((u8 *)arg0+{mid});\n",f"{cast}((u8 *)member+{delta})")
            ):
                text=body[:m.start()]+"("+replacement+")"+body[m.end():]
                yield text[:pos]+"\n"+decl+text[pos:]

