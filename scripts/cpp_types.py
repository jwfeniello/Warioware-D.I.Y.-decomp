"""Translate C pointer operations and decompiler typedefs for the DS C++ compiler."""
import re

def cpp_types(source):
    # Decompiler labels denote fixed C-linkage addresses, even when a
    # recovered prototype was printed without an explicit extern keyword.
    source=re.sub(r'(?m)^(?:extern )?(?!return\b)([A-Za-z_]\w*(?:[ \t]+\w+)*[ \t*]+target_[a-f0-9]{8}(?:_a\d+)?(?:_pair)?\([^;{}\n]*\);)$',
                  lambda m:'extern "C" '+m[1].replace("();","(...);"),source)
    if re.search(r"\bschar\b",source) and "typedef signed char schar;" not in source:
        source="typedef signed char schar;\n"+source
    source=re.sub(r"\b_Bool\b","bool",source)
    source=re.sub(r"\bnullptr\b","0",source)
    source=source.replace("typedef int code();","typedef int code(...);")
    source=re.sub(r"(\(\s*\*\s*\*\s*\))\(\)",r"\1(...)",source)
    # C treats these additions as byte displacements. Spell out that unit for C++.
    bytep=set(re.findall(r"\bvoid\s*\*\s*(\w+)\s*[,);=]",source))
    for ptr in bytep:
        source=re.sub(r"\b"+re.escape(ptr)+r"\b(?=\s*[+-]\s*(?![+=-]))",
                      "((u8 *)"+ptr+")",source)
    return source

def diagnostic_casts(source,diagnostic):
    lines=source.splitlines()
    repaired=False
    for message in diagnostic.split("###"):
        num=re.search(r"(?m)^#\s+(\d+):",message)
        if not num:continue
        i=int(num[1])-1
        if i<0 or i>=len(lines):continue
        line=lines[i]
        m=re.search(r"illegal implicit conversion from '([^']+)' to\s*#\s*'([^']+)'",message)
        if m and re.fullmatch(r"[\w ]+\s*[* ]*|unsigned (?:int|long)",m[2]):
            target=m[2].strip()
            rhs=re.fullmatch(r"(\s*(?:[\w *()\[\]+.>\-]+?\s*=\s*|return\s+))(.+?);(\s*)",line)
            if rhs and not rhs[2].startswith("("+target+")("):
                lines[i]=rhs[1]+"("+target+")("+rhs[2]+");"+rhs[3]
                repaired=True
        f=re.search(r"function call '(target_[a-f0-9]{8}(?:_a\d+)?)\(",message)
        if f:
            for j,old in enumerate(lines):
                if not old.startswith('extern "C" '):continue
                new=re.sub(r"\b"+f[1]+r"\((?:void|)\);",f[1]+"(...);",old)
                if old!=new:lines[j]=new;repaired=True
    return "\n".join(lines)+"\n" if repaired else None

def compile_cpp(path,source,mode):
    from verify import compile_c
    visited=set()
    for _ in range(5):
        if source in visited:return
        visited.add(source);path.write_text(source)
        try:return compile_c(path,mode,path.with_suffix(".o"),True),source
        except Exception as error:
            report=(getattr(error,"stdout",b"") or b"").decode(errors="replace")
            revised=diagnostic_casts(source,report)
            if not revised:return
            source=revised

