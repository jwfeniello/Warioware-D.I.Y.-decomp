"""Rebuild C++ calls on member objects at observed byte offsets of a game object."""
import re
from collections import defaultdict
from cpp_types import cpp_types
from m2c_matches import emit
from structured_fields import LOAD, M2C, TYPES, SIZES
from global_methods import CAST


def displacement(expr,first,root_type):
    simple=re.sub(r"[\s()]","",CAST.sub("",expr))
    m=re.fullmatch(re.escape(first)+r"(?:\+(0[xX][\da-fA-F]+|\d+)[Uu]?)?",simple)
    if not m:
        return
    size=1
    if not CAST.search(expr) and "*" in root_type and not re.search(r"\b(?:void|char|byte|s8|u8|undefined1?)\b",root_type):
        normalized=root_type.replace("*","").strip()
        size=SIZES.get(TYPES.get(normalized,normalized))
        if not size or root_type.count("*")!=1:
            return
    return int(m[1] or "0",0)*size


def source(seed,headers,groups,selected,ident,typed,returning):
    original=seed["body"]
    signature=original.partition("{")[0]
    param=re.search(r"\(\s*([\w\s*]+?)\b(arg0|param_1|a1)\b\s*[,)]",signature)
    if not param:
        return
    first=param[2];sites=[];methods=defaultdict(dict)
    for _,fn,n in selected:
        for start,end,args,expr in groups[fn,fn,n]:
            offset=displacement(expr,first,param[1].strip())
            if offset is None or offset>0x200000:
                continue
            ret="s32" if returning else "void"
            if returning:
                for d in seed["decls"]:
                    m=re.match(r"^(?:extern )?([\w *]+?)\s*\btarget_"+fn+r"(?:_a\d+)?\(",d)
                    if m:
                        ret=m[1].strip()
                        if ret!="void":
                            break
            methods[offset][fn,n]=ret
            args=", ".join("(s32)("+v+")" for v in args)
            sites.append((start,end,f"owner->member_{offset:x}.method_{fn}({args})"))
    if not methods:
        return
    fields={}
    replacements=[]
    if typed:
        for pat in (M2C,LOAD):
            for m in pat.finditer(original):
                if pat==M2C:
                    base,typ,raw=m.groups()
                else:
                    typ,base,raw,zero=m.groups()
                    if zero:base,raw=zero,"0"
                if base!=first:
                    continue
                offset=int(raw,0);t=TYPES.get(typ,typ)
                if offset>0x200000 or offset%SIZES[t] or any(a<=m.start()<b for a,b,_ in sites):
                    continue
                fields.setdefault(offset,t)
                if fields[offset]==t:
                    replacements.append((m.start(),m.end(),offset))
    member_names={o:"Object_"+min(f for f,n in fs) for o,fs in methods.items()}
    # Give each same-named member type a single declaration shared by all instances.
    by_type=defaultdict(dict)
    for off,fs in methods.items():
        by_type[member_names[off]].update(fs)
    definitions=[]
    for name,fs in by_type.items():
        definitions.append("struct "+name+" {")
        for (fn,n),ret in sorted(fs.items()):
            definitions.append("    "+ret+" method_"+fn+"("+", ".join(["s32"]*n)+");")
        definitions.append("};")
    definitions.append("struct MemberLayout {")
    accepted={};cursor=0
    for off in sorted(methods.keys() | fields.keys()):
        if off<cursor:
            continue
        if off>cursor:
            definitions.append(f"    u8 reserved_{cursor:x}[{off-cursor}];")
        if off in methods:
            definitions.append(f"    {member_names[off]} member_{off:x};")
            cursor=off+1
        else:
            width=SIZES[fields[off]]
            if any(off<n<off+width for n in methods):
                cursor=off
                continue
            definitions.append(f"    {fields[off]} field_{off:x};")
            cursor=off+width;accepted[off]=True
    definitions.append("};")
    sites.extend((a,b,f"owner->field_{off:x}") for a,b,off in replacements if off in accepted)
    body=original
    boundary=len(body)+1
    for start,end,val in sorted(sites,reverse=True):
        if end<=boundary:
            body=body[:start]+val+body[end:];boundary=start
    body=body.replace("{","{\n    MemberLayout *owner=(MemberLayout *)"+first+";",1)
    decls=set()
    for d in seed["decls"]:
        if d.startswith("extern "):d='extern "C" '+d[7:]
        elif re.search(r"\btarget_[0-9a-f]{8}(?:_a\d+)?\(",d):d='extern "C" '+d
        decls.add(d.replace("();","(...);"))
    types=[d for d in headers if d.strip() not in ("typedef int bool;","#define true 1","#define false 0")]
    body="\n".join(definitions)+'\nextern "C" '+body.replace(seed["row"][-1]+"(",ident+"(",1)
    return cpp_types(emit(types,{ident:(seed["row"],body,decls,b"")})[0])

