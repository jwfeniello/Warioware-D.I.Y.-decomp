"""Verify C++ secondary-base destructor thunks and their primary vtable targets."""
import csv
import json
from modules import ROOT, modules
from m2c_matches import COLUMNS
from sdk_matches import references
from verify import address_functions, compile_c, resolve_at

SOURCE = "mw_calls_imenu_destructors_arm.cpp"
# In the Itanium C++ ABI the deleting and complete destructor are D0 and D1.
TARGETS = {
    "_ZThn56_N9IMenuBaseD0Ev": ("_ZN9IMenuBaseD0Ev", 0x020353fc),
    "_ZThn56_N9IMenuBaseD1Ev": ("_ZN9IMenuBaseD1Ev", 0x020352c4),
}

def bind(name, obj):
    target, address = TARGETS[name]
    data, relocs = obj
    if len(relocs) != 1 or relocs[0][2] != target:
        raise ValueError(f"Unexpected destructor relocation for {name}: {relocs}")
    off, kind, _, addend = relocs[0]
    return data, [(off, kind, f"target_{address:08x}", addend)]

def discover():
    part = next(m for m in modules("usa") if m.name=="main")
    classes = json.loads((ROOT/"build/classes-usa.json").read_text())["main"]
    # Both tables and the actual tail-call relocation must independently agree.
    tables = {t["top_offset"]: t["methods"] for t in classes["tables"] if t["owner"]=="IMenuBase"}
    source = ROOT/"src/adjusting_destructors/usa"/SOURCE
    work = ROOT/"build/adjust-thunks"
    work.mkdir(exist_ok=True)
    obj = address_functions(compile_c(source,"arm",work/(source.stem+".o")))
    symbols = {a:(sym,mode,n) for sym,mode,n,a in part.symbols}
    refs = references("usa","main")
    rows=[]
    for name, (_, target) in TARGETS.items():
        slot = 1 if name.endswith("D0Ev") else 0
        if tables[0][slot] != target:
            raise ValueError("Primary destructor slot differs")
        entry = tables[-56][slot]
        sym,mode,n = symbols[entry]
        if refs.get(entry+8, ())[:2] != ("arm_branch",target):
            raise ValueError("Secondary destructor branches to a different method")
        code = resolve_at(bind(name,obj[name]),entry)
        if code != part.data[entry-part.base:entry-part.base+n]:
            raise ValueError("Secondary destructor differs from the ROM")
        rows.append(("usa","main",sym,hex(entry),mode,n,name))
    path = ROOT/"data/matches"/"adjusting_destructors_usa_matches.tsv"
    with path.with_suffix(".tmp").open("w",newline="") as stream:
        w=csv.writer(stream,delimiter="\t");w.writerow(COLUMNS);w.writerows(rows)
    path.with_suffix(".tmp").replace(path)
    print(len(rows),"native C++ destructor thunks verified")

if __name__=="__main__":
    discover()
