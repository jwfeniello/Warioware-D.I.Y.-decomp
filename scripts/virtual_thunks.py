"""Recover virtual-base adjusting tail calls and check the compiler's complete symbol."""
import csv
import struct
from collections import defaultdict
from modules import ROOT,modules
from m2c_matches import COLUMNS
from sdk_matches import references
from verify import address_functions,compile_c,resolve_at

def main():
    manifest=ROOT/"data/matches"/"virtual_thunk_matches.tsv"
    known=set()
    for p in (ROOT / "data/matches").glob("*_matches.tsv"):
        if p!=manifest:
            for r in csv.DictReader(p.open(),delimiter="\t"):
                known.add((r["region"],r["module"],int(r["address"],16)))
    root=ROOT/"src/thunks"
    root.mkdir(exist_ok=True)
    temp=ROOT/"build/thunks"
    temp.mkdir(exist_ok=True)
    rows=[]
    for region in ("usa","eur"):
        candidates={}
        for m in modules(region):
            refs=references(region,m.name)
            for name,mode,size,a in m.symbols:
                if (region,m.name,a) in known or mode!="arm" or size!=16:
                    continue
                code=m.data[a-m.base:a-m.base+size]
                load,offset,add,jump=struct.unpack("<4I",code)
                if load!=0xe590c000 or offset & 0xff7ff000!=0xe51cc000 or add!=0xe080000c or jump>>24!=0xea:
                    continue
                ref=refs.get(a+12)
                displacement=(offset&4095)*(1 if offset&0x800000 else -1)
                if not ref or ref[0]!="arm_branch" or displacement%4:
                    continue
                impl=f"{m.name}_{a:08x}_{region}_virtual_thunk"
                target=f"target_{ref[1]:08x}"
                row=(region,m.name,name,hex(a),mode,size,impl)
                candidates[impl]=(row,target,displacement//4,code)
        def render(items):
            lines=["/* Dispatch through the signed virtual-base adjustment stored before the vtable. */",
                   "typedef unsigned int u32;","typedef int s32;",""]
            for target in sorted({v[1] for v in items.values()}):
                lines.append(f"extern u32 {target}(void *, u32, u32, u32);")
            for impl,(_,target,slot,_) in items.items():
                lines.extend(["",f"u32 {impl}(void *object, u32 arg1, u32 arg2, u32 arg3) {{",
                    "    const s32 *vtable = *(const s32 *const *)object;",
                    f"    char *adjusted = (char *)object + vtable[{slot}];",
                    f"    return {target}(adjusted, arg1, arg2, arg3);","}"])
            return "\n".join(lines)+"\n"
        path=temp/f"clang_calls_thunks_{region}_arm.c"
        path.write_text(render(candidates))
        obj=address_functions(compile_c(path,"arm",path.with_suffix(".o")))
        exact={n:v for n,v in candidates.items() if n in obj and resolve_at(obj[n],int(v[0][3],16))==v[3]}
        if exact:
            (root/path.name).write_text(render(exact))
        rows.extend(v[0] for v in exact.values())
        print(region,len(exact),"virtual thunks",16*len(exact),"bytes")
    with manifest.open("w",newline="") as f:
        writer=csv.writer(f,delimiter="\t")
        writer.writerow(COLUMNS)
        writer.writerows(rows)

if __name__=="__main__":
    main()

