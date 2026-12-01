"""Recover indexed C members from loops with an explicit recovered trip bound."""
import re
from collections import defaultdict
from structured_fields import KIND,NUM,P,SIZES,TYPES
INDEX=r"(?:[ui]Var\d+|(?:var|temp)_\w+|i\d*)"
ARRAY=re.compile(r"\*\(("+KIND+r")\s*\*\)\(\s*(?:\((?:int|s32|u32)\)\s*)?("+P+r")\s*\+\s*("+INDEX+r")(?:\s*\*\s*("+NUM+r"))?\s*\+\s*("+NUM+r")\s*\)")
REVERSE=re.compile(r"\*\(("+KIND+r")\s*\*\)\(\s*(?:\((?:int|s32|u32)\)\s*)?("+P+r")\s*\+\s*("+NUM+r")\s*\+\s*("+INDEX+r")(?:\s*\*\s*("+NUM+r"))?\s*\)")
M2C=re.compile(r"M2C_FIELD\(\s*("+P+r")\s*\+\s*\(?("+INDEX+r")(?:\s*\*\s*("+NUM+r"))?\)?,\s*("+KIND+r")\s*\*,\s*("+NUM+r")\s*\)")
def bound(body,index,pos):
    loops=list(re.finditer(r"(?m)^\s*(?:do\s*\{|for\s*\(|while\s*\()",body[:pos]))
    if not loops:return
    start=loops[-1].start()
    text=body[start:start+max(pos-start+850,1300)]
    name=re.escape(index)
    if not re.search(r"\b"+name+r"\s*=\s*(?:0|0x0+)[uU]?\s*;",body[max(0,start-400):pos]):return
    ids=[index]
    ids.extend(re.findall(r"\b(\w+)\s*=\s*"+name+r"\s*\+\s*1[uU]?\s*;",text))
    for i in ids:
        for cond in re.finditer(r"\b"+re.escape(i)+r"\s*(<|<=|!=)\s*("+NUM+r")[uU]?\b",text):
            if i==index and not re.search(r"\b"+name+r"(?:\+\+|\s*\+=\s*1|\s*=\s*"+name+r"\s*\+\s*1)|\+\+"+name,text):continue
            n=int(cond[2],0)+int(cond[1]=="<=")
            if 0<n<=4096:return n
def variants(body):
    sig,_,stmts=body.partition("{");entries=[]
    for p in (ARRAY,REVERSE,M2C):
        for m in p.finditer(stmts):
            if p==ARRAY:t,owner,idx,stride,off=m.groups()
            elif p==REVERSE:t,owner,off,idx,stride=m.groups()
            else:owner,idx,stride,t,off=m.groups()
            n=bound(stmts,idx,m.start())
            if not n:continue
            t=TYPES.get(t,t);stride=int(stride or "1",0);off=int(off,0)
            if stride<SIZES[t] or stride%SIZES[t] or off%SIZES[t] or off+stride*n>0x400000:continue
            entries.append((m.start(),m.end(),owner,idx,off,stride,t,n))
    groups=defaultdict(list)
    for e in entries:groups[e[2],e[4],e[5],e[6],e[7]].append(e)
    if not groups:return
    for subset in ([k] for k in groups):
        yield from render(sig,stmts,groups,subset)
    if len(groups)>1:yield from render(sig,stmts,groups,sorted(groups,key=lambda k:k[1]))
def render(sig,stmts,groups,keys):
    if len({k[0] for k in keys})!=1:return
    owner=keys[0][0];cursor=0;defs=[];edits=[]
    for _,o,stride,t,n in keys:
        if o<cursor:return
        if o>cursor:defs.append(f"u8 reserved_{cursor:x}[{o-cursor}];")
        suffix=""
        if stride==SIZES[t]:defs.append(f"{t} values_{o:x}[{n}];")
        else:
            defs.append(f"struct {{ {t} value; u8 unused[{stride-SIZES[t]}]; }} values_{o:x}[{n}];")
            suffix=".value"
        cursor=o+n*stride
        edits.extend((a,b,f"owner->values_{o:x}[{idx}]"+suffix) for a,b,_,idx,*_ in groups[owner,o,stride,t,n])
    rest=stmts
    for a,b,text in sorted(edits,reverse=True):rest=rest[:a]+text+rest[b:]
    head="\n    struct IndexedFields {\n        "+"\n        ".join(defs)+"\n    };"
    yield sig+"{"+head+f"\n    struct IndexedFields *owner=(struct IndexedFields *){owner};\n"+rest
    yield sig+"{"+head+"\n"+rest.replace("owner->",f"((struct IndexedFields *){owner})->")

