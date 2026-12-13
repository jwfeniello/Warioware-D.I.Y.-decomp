"""Try Hex-Rays routines with direct callees. Resolve ARM relocations at each ROM address."""
import csv
import hashlib
import re
import sys
from collections import defaultdict
from modules import ROOT, modules
from verify import HEADER, address_functions, resolve_at
from find_structured_matches import normalize, compile_candidates

TARGET = re.compile(r"\b(?:func_(?:ov\d+_)?|sub_)([0-9a-fA-F]{7,8})(?=\s*\()")
GLOBAL = re.compile(r"\b(byte|word|dword|off)_([0-9a-fA-F]{7,8})\b")
def declarations(bodies):
    names = sorted({n for b in bodies for n in re.findall(r"\btarget_[0-9a-f]{8}\b",b)})
    return HEADER + "".join("extern int "+n+"();\n" for n in names) + "\n"

def main():
    size_opt = "--size" in sys.argv
    extended = "--extended" in sys.argv or size_opt
    known = set()
    for file in ["leaf_matches.tsv","structured_matches.tsv"] + (["call_matches.tsv"] if extended else []) + (["extended_matches.tsv"] if size_opt else []):
        with (ROOT/"data/matches"/file).open() as f:
            known.update((r["region"],r["module"],int(r["address"],16)) for r in csv.DictReader(f,delimiter="\t"))
    defs,targets = {},defaultdict(list)
    for region in ("usa","eur"):
        parts = list(modules(region))
        main_symbols = {a:mode for m in parts[:3] for _,mode,_,a in m.symbols}
        for m in parts:
            modes = main_symbols | {a:mode for _,mode,_,a in m.symbols}
            db = m.name if m.name.startswith("ov") else "arm9"
            text = (ROOT/"ida/databases"/region/(db+".pseudocode.c")).read_text(encoding="utf8")
            blocks = {int(a,16):b for a,b in re.findall(r"^// ([0-9a-f]{8})\n(.*?)(?=^// [0-9a-f]{8}\n|\Z)",text,re.M|re.S)}
            for sym,mode,size,addr in m.symbols:
                key = region,m.name,addr
                if mode != "arm" or key in known or addr not in blocks or size > 6000:
                    continue
                head,sep,body = blocks[addr].partition("{")
                def call(match):
                    a = int(match[1],16)
                    return f"target_{a:08x}" if modes.get(a)=="arm" else "unresolved_callee"
                body = TARGET.sub(call,body)
                body = re.sub(r"MEMORY\[(0x[0-9A-Fa-f]+)\](?=\s*\()",call,body)
                body = re.sub(r"(?<=[(, ])\w+: (?=[^\n])","",body)
                if extended:
                    body = re.sub(r"&(?:unk|byte|word|dword|off)_([0-9A-Fa-f]{7,8})\b",r"((void *)0x\1u)",body)
                    body = re.sub(r"\b(off_[0-9A-Fa-f]{7,8})(?=\[)",r"((u32 *)\1)",body)
                    body = re.sub(r"\*\s*(off_[0-9A-Fa-f]{7,8})\b",r"*(u32 *)\1",body)
                def glob(match):
                    if match[1]=="off" and not extended:
                        return match[0]
                    typ = {"byte":"u8","word":"u16","dword":"u32","off":"u32"}[match[1]]
                    value = int(match[2],16)
                    width = {"u8":1,"u16":2,"u32":4}[typ]
                    if addr <= value and value+width <= addr+size:
                        off = value-m.base
                        return hex(int.from_bytes(m.data[off:off+width],"little"))+"u"
                    return f"(*(volatile {typ} *)0x{value:08x}u)"
                body = GLOBAL.sub(glob,body)
                normalized = normalize(head+sep+body)
                if not normalized:
                    continue
                name = "f_"+hashlib.sha256(normalized.encode()).hexdigest()[:16]
                defs[name] = normalized
                off = addr-m.base
                targets[name].append((key,sym,m.data[off:off+size]))
    out = ROOT/"src"/("mw_calls_size_arm.c" if size_opt else "mw_calls_extended_arm.c" if extended else "mw_calls_arm.c")
    accepted,rows = {},[]
    items = list(defs.items())
    print(len(items),"distinct C candidates",flush=True)
    tmp = ROOT/"build"/("size" if size_opt else "calls")
    tmp.mkdir(exist_ok=True)
    for i in range(0,len(items),350):
        chunk = dict(items[i:i+350])
        objs = compile_candidates(chunk,"arm",True,tmp,declarations(chunk.values()),address_functions)
        for n,obj in objs.items():
            for key,sym,expected in targets.get(n,[]):
                region,module,addr = key
                if key not in known and resolve_at(obj,addr)==expected:
                    known.add(key)
                    impl = accepted.setdefault(n,f"{module}_{addr:08x}_{region}_call")
                    rows.append((region,module,sym,hex(addr),"arm",len(expected),impl))
        print(i,"batch done",len(rows),"exact matches",flush=True)
    out.write_text(declarations(defs[n] for n in accepted)+"\n\n".join(defs[n].replace("NAME",impl) for n,impl in accepted.items())+"\n")
    with (ROOT/"data/matches"/("size_matches.tsv" if size_opt else "extended_matches.tsv" if extended else "call_matches.tsv")).open("w",newline="") as f:
        w=csv.writer(f,delimiter="\t")
        w.writerow(("region","module","symbol","address","mode","size","implementation"))
        w.writerows(rows)

if __name__ == "__main__":
    main()
