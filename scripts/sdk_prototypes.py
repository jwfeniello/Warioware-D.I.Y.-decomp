"""Resolve SDK prototypes into ARM ABI types for callers reconstructed by m2c."""
import csv
import json
import re
from functools import lru_cache
from modules import ROOT

PRIMITIVES = {
    "void":"void","char":"s8","signed char":"s8","unsigned char":"u8",
    "short":"s16","signed short":"s16","unsigned short":"u16","float":"f32","double":"f64",
    "long long":"s64","signed long long":"s64","unsigned long long":"u64",
    "unsigned":"u32","unsigned int":"u32","unsigned long":"u32","size_t":"u32",
    "fx16":"s16","fx32":"s32","fx64":"s64","fx64c":"s64",
    **{t:t for t in ("u8","s8","u16","s16","u32","s32","u64","s64","f32","f64")}}
def abi_type(raw,parameter=False):
    raw=re.sub(r"\b(?:static|extern|inline|const|volatile|register|restrict|SDK_WEAK_SYMBOL)\b"," ",raw)
    if "*" in raw or "[" in raw or "Callback" in raw or "Func" in raw:
        return "void *"
    if raw.strip()=="...":
        return "..."
    raw=" ".join(raw.split())
    if parameter and raw!="void":
        raw=re.sub(r"\s+[A-Za-z_]\w*$","",raw)
    return PRIMITIVES.get(raw,"s32")

@lru_cache(None)
def signatures(path):
    text=re.sub(r"/\*.*?\*/|//[^\n]*"," ",path.read_text(errors="replace"),flags=re.S)
    result={}
    for m in re.finditer(r"(?m)^([A-Za-z_][\w \t*]*?)\b(\w+)\s*\(([^{};()]*)\)\s*\{",text):
        ret,name,args=m.groups()
        if not ret.strip() or ret.strip() in ("if","while","switch","return"):
            continue
        args=" ".join(args.split())
        params=[] if args in ("","void") else [abi_type(p,True) for p in args.split(",")]
        result[name]=abi_type(ret),params
    return result

def sdk_prototypes(region):
    records=json.loads((ROOT/"data/sdk_sources.json").read_text())
    with (ROOT/"data/matches"/"sdk_matches.tsv").open() as f:
        rows=list(csv.DictReader(f,delimiter="\t"))
    out={}
    for row in rows:
        if row["region"]!=region:
            continue
        record=records[row["implementation"]]
        name=row["symbol"]
        if not re.fullmatch(r"func_\w+",name):
            continue
        definition=signatures(ROOT/record["source"]).get(record["function"])
        if definition:
            ret,args=definition
            out[name]=f"{ret} {name}({', '.join(args) or 'void'});"
    return out

