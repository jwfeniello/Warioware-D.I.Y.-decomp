"""Exchange the recovered game C records with Ghidra's type manager."""
from functools import lru_cache
import re
from modules import ROOT

STRUCT=re.compile(r"^struct (Data_\w+) \{\n([^{}]*?)^\};",re.M)
MEMBER=re.compile(r"^\s*(.+?)\s+(field|padding)_([0-9a-f]+)(?:\[(\d+)\])?;$")
SIGNATURE=re.compile(r"^[\w *]+?\b(func_(?:ov\d+_)?[0-9a-f]{8})\([^;]*\);$",re.M)
NAME=re.compile(r"\bData_\w+\b")


@lru_cache(maxsize=4)
def data(region,interproc=False):
    signatures={};definitions={}
    listing="m2c-records-interproc" if interproc else "m2c-records-members"
    for path in sorted((ROOT/"build"/listing/region).glob("*.h")):
        text=path.read_text()
        for m in SIGNATURE.finditer(text):
            if "Data_" in m[0]:signatures[m[1]]=m[0]
        for m in STRUCT.finditer(text):definitions[m[1]]=m[0]
    if not definitions:raise ValueError(f"No recovered structure definitions for {region}")
    return signatures,definitions


def selected_defs(definitions,text):
    needed=set(NAME.findall(text));pending=list(needed)
    while pending:
        refs=set(NAME.findall(definitions.get(pending.pop(),"")))-needed
        needed.update(refs);pending.extend(refs)
    return [d for n,d in definitions.items() if n in needed]


def exchange(job,region,prototypes,interproc=False):
    _,definitions=data(region,interproc)
    chosen=selected_defs(definitions,"\n".join(prototypes))
    job.with_suffix(".records.h").write_text("\n".join(chosen)+"\n")
    rows=[]
    for definition in chosen:
        m=STRUCT.fullmatch(definition);name=m[1];fields=[];length=0;align=1
        for line in m[2].splitlines():
            part=MEMBER.fullmatch(line)
            if not part:raise ValueError(f"Unknown field declaration {line} in {name}")
            typ,kind,off,count=part.groups();a=int(off,16);count=int(count or "1")
            w=4 if "*" in typ else int(typ[1:])//8
            fields.append((a,typ,kind+"_"+off,count));length=max(length,a+w*count);align=max(align,w)
        length=(length+align-1)//align*align
        for offset,typ,field,count in fields:rows.append(f"{name}\t{length}\t{offset}\t{typ}\t{field}\t{count}")
    job.with_suffix(".tsv.records").write_text("\n".join(rows)+"\n")


def c_names(body):
    return re.sub(r"(?<!struct )\bData_\w+\b",lambda m:"struct "+m[0],body)

