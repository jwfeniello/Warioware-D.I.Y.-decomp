"""Recognize structured forward branches and predicated ARM instructions."""
from functools import lru_cache
import re
from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM

INVERSE = dict(zip(
    "eq ne hs lo hi ls ge lt gt le mi pl".split(),
    "ne eq lo hs ls hi lt ge le gt pl mi".split()
))
PREDICABLE = set("""
    add adds and ands asr asrs b bic bl blx bx cmp cmn eor eors ldm ldr ldrb
    ldrh ldrsb ldrsh lsl lsls lsr lsrs mla mov movs mul mvn orr pop push
    rsb stm str strb strh sub subs tst
""".split())
FLAG_OPS = {"cmp", "tst", "cmn", "adds", "subs", "ands", "eors",
            "movs", "lsls", "lsrs", "asrs", "bl", "blx"}


def opcode(ins):
    op = ins.mnemonic
    suffix = op[-2:]
    if suffix in INVERSE and op[:-2] in PREDICABLE:
        return op[:-2], suffix
    return op, None


def is_return(op, args):
    return (op == "bx" and args == "lr" or op == "mov" and args == "pc, lr"
            or op == "pop" and "pc" in args)


@lru_cache(maxsize=512)
def events(blob, address, loops=False, tails=False):
    decoder=Cs(CS_ARCH_ARM, CS_MODE_ARM)
    decoder.detail=loops
    code = list(decoder.disasm(blob, address))
    if not any(opcode(ins)[1] for ins in code):
        raise ValueError("no predication")
    out = []
    def target_index(ins):
        if not ins.op_str.startswith("#"):
            raise ValueError("indirect branch")
        dest = int(ins.op_str[1:], 0)
        if (dest - address) % 4:
            raise ValueError("unaligned branch")
        return (dest - address) // 4

    loop_heads={}
    if loops:
        for end, item in enumerate(code):
            op,cc=opcode(item)
            if op!="b" or not cc or not item.op_str.startswith("#"):continue
            first=target_index(item)
            if not 0<=first<end or first in loop_heads:continue
            defined=set();needed=set();changed=set()
            for step in code[first:end]:
                operation,condition=opcode(step)
                if operation=="b" or is_return(operation,step.op_str) or operation in ("push","pop") or (
                        operation.startswith("st") and ("[sp" in step.op_str or step.op_str.startswith("sp"))):
                    break
                reads,writes=step.regs_access()
                uses={step.reg_name(r) for r in reads};sets={step.reg_name(r) for r in writes}
                if "sp" in sets:break
                if operation in ("bl","blx"):
                    uses.update(("r0","r1","r2","r3"));sets.update(("r0","r1","r2","r3","ip","lr"))
                needed.update(uses-defined)
                changed.update(sets)
                if condition is None:defined.update(sets)
            else:
                carry=(needed & changed)-{"pc","sp","lr","cpsr","apsr","apsr_nzcv"}
                loop_heads[first]=(end,cc,tuple(sorted(carry)))
        if not loop_heads:raise ValueError("no simple loop")

    def emit(ins, op):
        if is_return(op, ins.op_str):
            out.append(("return", "", "", ins.address))
            return True
        out.append(("op", op, ins.op_str, ins.address))
        return False

    def terminal(start):
        steps=[];seen=set()
        while 0<=start<len(code) and start not in seen and len(seen)<18:
            seen.add(start)
            step=code[start];operation,cond=opcode(step)
            if cond or operation=="push":return
            if operation=="b":
                if not step.op_str.startswith("#"):return
                idx=target_index(step)
                if 0<=idx<len(code):start=idx;continue
                steps.extend((("op","bl",step.op_str,step.address),("return","","",step.address)))
                return steps
            if is_return(operation,step.op_str):
                steps.append(("return","","",step.address));return steps
            steps.append(("op",operation,step.op_str,step.address))
            start+=1

    active=set()
    def sequence(i, stop, depth):
        if depth > 14:
            raise ValueError("nested control")
        while i < stop:
            if i in loop_heads and i not in active and loop_heads[i][0]<stop:
                end,condition,carry=loop_heads[i]
                out.append(("loop",carry,"",code[i].address))
                active.add(i)
                sequence(i,end,depth+1)
                active.remove(i)
                out.append(("repeat",condition,"",code[end].address))
                i=end+1
                continue
            ins = code[i]
            op, cc = opcode(ins)
            if op == "b":
                target = target_index(ins)
                if not 0 <= target < len(code):
                    if address <= address + 4 * target < address + len(blob):
                        raise ValueError("undecoded branch target")
                    if cc:
                        out.append(("if", cc, "", ins.address))
                    out.append(("op", "bl", ins.op_str, ins.address))
                    out.append(("return", "", "", ins.address))
                    if cc:
                        out.append(("end", "", "", ins.address))
                        i += 1
                        continue
                    return
                if target <= i or target > stop:
                    end_steps=terminal(target) if tails else None
                    if end_steps:
                        out.append(("tail","","",ins.address))
                        if cc:out.append(("if",cc,"",ins.address))
                        out.extend(end_steps)
                        if cc:
                            out.append(("end","","",ins.address));i+=1;continue
                        return
                    raise ValueError("branch outside structured region")
                if cc is None:
                    i = target
                    continue
                out.append(("if", INVERSE[cc], "", ins.address))
                join = target
                # A forward jump at the end of the first arm skips an else arm.
                if target > i + 1 and opcode(code[target - 1]) == ("b", None):
                    after = target_index(code[target - 1])
                    if target < after <= stop:
                        sequence(i + 1, target - 1, depth + 1)
                        out.append(("else", "", "", ins.address))
                        sequence(target, after, depth + 1)
                        join = after
                    else:
                        sequence(i + 1, target, depth + 1)
                else:
                    sequence(i + 1, target, depth + 1)
                out.append(("end", "", "", ins.address))
                i = join
                continue
            if not cc:
                if emit(ins, op):
                    return
                i += 1
                continue
            out.append(("if", cc, "", ins.address))
            arm = cc
            dead = False
            while i < stop:
                item = code[i]
                op, cond = opcode(item)
                if op == "b" or cond not in (cc, INVERSE[cc]):
                    break
                if cond != arm:
                    if arm != cc:
                        break
                    out.append(("else", "", "", item.address))
                    arm, dead = cond, False
                if not dead:
                    dead = emit(item, op)
                i += 1
                if op in FLAG_OPS:
                    break
            out.append(("end", "", "", ins.address))
    sequence(0, len(code), 0)
    if tails and not any(step[0]=="tail" for step in out):raise ValueError("no shared exit")
    if not any(step[0] == ("loop" if loops else "if") for step in out):
        raise ValueError("no reachable control")
    return tuple(out)


def predicate(cc, flags, render):
    if flags is None:
        raise ValueError("unknown condition flags")
    if flags[0]=="selected":
        _,condition,left,right=flags
        yes=predicate(cc,left,render);no=predicate(cc,right,render)
        if yes==no:return yes
        if len(yes)+len(no)+len(condition)>4096:raise ValueError("complex merged flags")
        reverse={"==":"!=","!=":"==",">=":"<","<":">=","<=":">",">":"<="}
        inverse=None
        if not any(op in condition for op in ("&&","||","?")) and len(re.findall(r" (==|!=|>=|<=|<|>) ",condition))==1:
            inverse=re.sub(r" (==|!=|>=|<=|<|>) ",lambda m:" "+reverse[m[1]]+" ",condition,count=1)
        if no==condition:return f"({condition} && {yes})"
        if yes==condition:return f"({condition} || {no})"
        if no==inverse:return f"(!({condition}) || {yes})"
        if yes==inverse:return f"(!({condition}) && {no})"
        return f"({condition} ? {yes} : {no})"
    kind, left, right = flags
    a, b = render(left), render(right)
    if cc in ("mi", "pl"):
        op = "<" if cc == "mi" else ">="
        val = a if kind == "result" else f"((u32)({a}) - (u32)({b}))"
        return f"((s32)({val}) {op} 0)"
    if kind == "result" and cc not in ("eq", "ne"):
        raise ValueError("carry or overflow unavailable")
    op = {"eq":"==", "ne":"!=", "hi":">", "hs":">=", "lo":"<", "ls":"<=",
          "le":"<=", "lt":"<", "gt":">", "ge":">="}[cc]
    typ = "s32" if cc in ("le", "lt", "gt", "ge") else "u32"
    return f"(({typ})({a}) {op} ({typ})({b}))"
