"""Recover Ghidra parameter types from the source of verified functions in both regions."""
import csv
import json
from functools import lru_cache
import re
from modules import ROOT
from sdk_prototypes import PRIMITIVES, signatures

TYPES=PRIMITIVES|{"int":"s32","long":"s32","signed":"s32","signed int":"s32",
                   "uint":"u32","ushort":"u16","byte":"u8","uchar":"u8","BOOL":"s32",
                   "undefined":"u8","undefined1":"u8","undefined2":"u16","undefined4":"u32",
                   "undefined8":"u64","ulonglong":"u64","longlong":"s64"}

def abi(spelling,argument=False):
    clean=re.sub(r'\b(?:const|volatile|static|extern|inline|register|restrict|SDK_INLINE|SDK_WEAK_SYMBOL)\b|extern "C"'," ",spelling)
    if clean.strip()=="...":return "..."
    if "(*" in clean.replace(" ","") or "Callback" in clean or "Func" in clean:return "void *"
    stars=clean.count("*")+int("[" in clean)
    bare=" ".join(clean.split("*")[0].split("[")[0].split())
    if bare not in TYPES and argument and (not stars or "[" in clean):
        bare=re.sub(r"\s+\w+$","",bare)
    base=TYPES.get(bare,"void" if stars else "s32")
    return base+(" "+"*"*stars if stars else "")

@lru_cache(None)
def lines(path):
    return path.read_text(errors="replace").splitlines()

def verified_signatures(region):
    protos={}
    cache=ROOT/"build/sdk-debug-signatures.json"
    compiled=json.loads(cache.read_text()) if cache.is_file() else {}
    with (ROOT/"data/functions.tsv").open() as f:
        for row in csv.DictReader(f,delimiter="\t"):
            if row["region"]!=region:continue
            file,anchor=row["source"].split("#");path=ROOT/file;sym=row["symbol"]
            if row["source"] in compiled:
                ret,params=compiled[row["source"]]
            elif anchor.startswith("L") and anchor[1:].isdigit():
                start=int(anchor[1:])-1
                declaration=" ".join(lines(path)[start:start+8]).split("{")[0]
                match=re.search(r"^(.*?)\b(?:main|itcm|dtcm|ov\d+)_[0-9a-f]{8}_\w+\s*\((.*)\)\s*$",declaration)
                if not match:continue
                ret=abi(match[1]);params=[abi(x,True) for x in match[2].split(",") if x.strip() not in ("","void")]
            else:
                signature=signatures(path).get(anchor)
                if signature is None:continue
                ret,params=signature
            protos[sym]=f"{ret} {sym}({', '.join(params) or 'void'});"
    return protos
