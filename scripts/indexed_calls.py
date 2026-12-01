"""Recover calls on indexed C++ member arrays using constructor extents or a loop bound."""
import re
from collections import defaultdict
from functools import lru_cache
from modules import ROOT
from global_methods import CAST
from indexed_members import bound
from m2c_matches import emit
from cpp_types import cpp_types

NUM=r"(?:0[xX][\da-fA-F]+|\d+)"
IDX=r"(?:\w+|\(\s*\w+\s*[+-]\s*"+NUM+r"\s*\))"
INDEX=re.compile(r"\b(arg0|param_1|a1)\s*\+\s*("+IDX+r")\s*\*\s*("+NUM+r")\s*\+\s*("+NUM+r")",re.I)
REVERSE=re.compile(r"\b(arg0|param_1|a1)\s*\+\s*("+NUM+r")\s*\+\s*("+IDX+r")\s*\*\s*("+NUM+r")",re.I)

def index_info(expression):
    text=CAST.sub("",expression)
    hit=INDEX.search(text)
    if hit:root,index,stride,off=hit.groups()
    else:
        hit=REVERSE.search(text)
        if not hit:return
        root,off,index,stride=hit.groups()
    if re.sub(r"[\s()]","",text[:hit.start()]+text[hit.end():]):return
    stride=int(stride,0)
    if stride<2 or stride>0x5000:return
    return root,index,stride,int(off,0)

@lru_cache(maxsize=None)
def arrays(region,module):
    helper="020b5f70" if region=="usa" else "020b6b94"
    pattern=re.compile(r"(?:target_|func_)"+helper+r"(?:_a5)?\(([^,\n]+),\s*("+NUM+r")[uU]?,\s*("+NUM+r")[uU]?,")
    extents=set()
    for folder in ("ghidra-dwarf","ghidra-stack","ghidra"):
        p=ROOT/"build"/folder/region/(module+".c")
        if not p.is_file():continue
        for m in pattern.finditer(p.read_text(errors="replace")):
            offset=re.search(r"(?:\barg0|\bparam_1)\s*\+\s*("+NUM+r")\b",m[1])
            if offset:
                extents.add((int(offset[1],0),int(m[2],0),int(m[3],0)))
    return sorted(extents)

def source(seed,headers,groups,selected,ident,outer,returning):
    original=seed["body"];region,module,*_=seed["row"]
    first=None;sites=[];layouts={};funcs=defaultdict(dict)
    for _,fn,n in selected:
        for start,end,args,expr in groups[fn,fn,n]:
            parsed=index_info(expr)
            if not parsed:continue
            owner,idx,stride,off=parsed
            candidates={(base,count) for base,count,step in arrays(region,module)
                        if step==stride and base<=off<base+count*step and (off-base)%step==0}
            if len(candidates)==1:
                base,count=candidates.pop();delta=(off-base)//stride
                if delta:idx=f"({idx} + {delta})"
            else:
                root_index=re.fullmatch(r"\w+",idx)
                count=bound(original,idx,start) if root_index else None
                if not count:continue
                base=off
            key=(base,count,stride)
            if not 1<=count<=4096:continue
            if first is not None and owner!=first:continue
            first=owner
            if any(old!=key and base<old[0]+old[1]*old[2] and old[0]<base+count*stride for old in layouts):continue
            tag=layouts.setdefault(key,f"Object_{fn}")
            ret="s32" if returning else "void"
            if returning:
                for d in seed["decls"]:
                    m=re.match(r"^(?:extern )?([\w *]+?)\s*\btarget_"+fn+r"(?:_a\d+)?\(",d)
                    if m:
                        ret=m[1].strip()
                        if ret!="void":break
            funcs[tag,stride][fn,n]=ret
            expr=f"owner->items_{base:x}[{idx}]" if outer else f"(({tag} *)((u8 *){first} + {base:#x}))[{idx}]"
            sites.append((start,end,expr+f".method_{fn}("+", ".join("(s32)("+a+")" for a in args)+")"))
    if not sites:return
    prefix=[]
    if len({tag for tag,size in funcs})!=len(funcs):return
    for (tag,stride),methods in funcs.items():
        prefix.extend(["struct "+tag+" {",f"    u8 storage[{stride}];"])
        for (fn,n),ret in sorted(methods.items()):
            prefix.append("    "+ret+" method_"+fn+"("+", ".join(["s32"]*n)+");")
        prefix.append("};")
    body=original
    for a,b,text in sorted(sites,reverse=True):body=body[:a]+text+body[b:]
    if outer:
        prefix.append("struct GameArrays {");cursor=0
        for (off,count,stride),tag in sorted(layouts.items()):
            if cursor<off:prefix.append(f"    u8 reserved_{cursor:x}[{off-cursor}];")
            prefix.append(f"    {tag} items_{off:x}[{count}];");cursor=off+count*stride
        prefix.append("};")
        body=body.replace("{","{\n    GameArrays *owner=(GameArrays *)"+first+";",1)
    decls=set()
    for d in seed["decls"]:
        if d.startswith("extern "):d='extern "C" '+d[7:]
        elif re.search(r"\btarget_[0-9a-f]{8}(?:_a\d+)?\(",d):d='extern "C" '+d
        decls.add(d.replace("();","(...);"))
    types=[d for d in headers if d.strip() not in ("typedef int bool;","#define true 1","#define false 0")]
    body="\n".join(prefix)+'\nextern "C" '+body.replace(seed["row"][-1]+"(",ident+"(",1)
    return cpp_types(emit(types,{ident:(seed["row"],body,decls,b"")})[0])

