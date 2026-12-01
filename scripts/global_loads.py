"""Use the retail index scale and load width to recover global array expressions."""
import re
from collections import defaultdict
from retail_access import accesses

DEREF=re.compile(r"\*\(\s*&\s*(target_([0-9a-f]{8}))\s*\+\s*")
SUBSCRIPT=re.compile(r"(?<![&\w])(target_([0-9a-f]{8}))\s*\[")

def close(text,start,opening,closing):
    depth=1
    for i in range(start,len(text)):
        ch=text[i]
        if ch==opening:depth+=1
        elif ch==closing:
            depth-=1
            if depth==0:return i
        elif ch==";":return
    return

def variants(body,binary,address,mode,flow=False):
    if not (DEREF.search(body) or SUBSCRIPT.search(body)):return
    known=accesses(binary,address,mode,True)
    if flow:
        from table_flow import indexed_loads
        known=known|indexed_loads(binary,address,mode)
    edits=defaultdict(list)
    for regex in (DEREF,SUBSCRIPT):
        for m in regex.finditer(body):
            typ_stride=known.get(int(m[2],16))
            if not typ_stride:continue
            typ,stride=typ_stride
            end=close(body,m.end(),"(",")") if regex==DEREF else close(body,m.end(),"[","]")
            if end is None:continue
            idx=body[m.end():end].strip();width=int(typ[1:])//8
            base="&"+m[1]
            if stride==width:expr=f"(({typ} *){base})[{idx}]"
            elif stride==1:expr=f"*({typ} *)((u8 *){base} + ({idx}))"
            else:expr=f"*({typ} *)((u8 *){base} + ({idx}) * {stride})"
            # m2c also emits byte offsets with the stride already folded into the index.
            byte_expr=f"*({typ} *)((u8 *){base} + ({idx}))" if stride!=1 else expr
            edits[m[2]].append((m.start(),end+1,expr,byte_expr))
    groups=list(edits.values())
    if len(groups)>1:groups.append([v for g in groups for v in g])
    for group in groups:
        for form in {2,3}:
            text=body;last=len(text)
            for edit in sorted(group,reverse=True):
                start,end=edit[:2]
                if end>last:continue
                text=text[:start]+edit[form]+text[end:];last=start
            yield text

PRED=re.compile(r"\b(?:if|while)\s*\(")
REVERSE={"<":">",">":"<","<=":">=",">=":"<=","==":"==","!=":"!="}
def relational(body):
    changes=[]
    for m in PRED.finditer(body):
        end=close(body,m.end(),"(",")")
        if end is None:continue
        cond=body[m.end():end].strip()
        if "&&" in cond or "||" in cond or "++" in cond or "--" in cond:continue
        depth=0;op=None
        for t in re.finditer(r"\(|\)|<<|>>|<=|>=|==|!=|<|>",cond):
            if t[0]=="(":depth+=1
            elif t[0]==")":depth-=1
            elif not depth and t[0] in REVERSE:
                if op:op=None;break
                op=t
        if not op:continue
        left=cond[:op.start()].strip();right=cond[op.end():].strip()
        if not left or not right or any(re.search(r"\btarget_[0-9a-f]+(?:_a\d+)?\s*\(|\bvolatile\b",v) for v in [left,right]):continue
        replacement=right+" "+REVERSE[op[0]]+" "+left
        changes.append((m.end(),end,replacement))
    for edits in ([[a] for a in changes]+([changes] if len(changes)>1 else [])):
        text=body
        for start,end,replacement in reversed(edits):text=text[:start]+replacement+text[end:]
        yield text

