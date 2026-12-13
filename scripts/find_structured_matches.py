"""Compile structured, self-contained Hex-Rays candidates with two ARM compilers."""
from collections import defaultdict
import csv
import hashlib
import re
import subprocess
from modules import ROOT, modules
from verify import HEADER, compile_c, functions_in_object
from find_leaf_matches import lift, Unsupported

TYPES = {"_DWORD":"u32", "_WORD":"u16", "_BYTE":"u8", "_QWORD":"unsigned long long",
         "_BOOL4":"int", "_BOOL1":"u8", "__int64":"long long", "__int32":"int",
         "__int16":"short", "__int8":"char", "__fastcall":"", "__cdecl":"", "bool":"_Bool"}
BUILTINS = {"if","for","while","switch","return","sizeof","void","int","short","long","char",
            "unsigned","signed","s32","u32","s8","u8","s16","u16","_Bool"}
def normalize(text):
    text = re.sub(r"//[^\n]*", "", text).strip()
    if len(text) > 18000 or re.search(r"__asm|__user|JUMPOUT|\bMEMORY\b|\b(?:off|dword|sub|func|byte|word|unk|qword)_[0-9a-z_]+\b", text.partition("{")[2], re.I):
        return
    head, brace, body = text.partition("{")
    m = re.search(r"\b(\w+)\s*\(", head)
    if not brace or not m or "@" in head:
        return
    head = head[:m.start(1)] + "NAME" + head[m.end(1):]
    text = head + brace + body
    text = re.sub(r"\b(" + "|".join(TYPES) + r")\b", lambda m:TYPES[m[1]], text)
    if re.search(r"\b[A-Za-z_]\w*\s*\(", body):
        for call in re.findall(r"\b([A-Za-z_]\w*)\s*\(", body):
            if call not in BUILTINS and call not in TYPES and not re.fullmatch(r"target_[0-9a-f]{8}",call):
                return
    if re.search(r"\b(?:_[A-Z]|__|[A-Z][A-Z_]+\b)", text.replace("NAME", "").replace("_Bool","")):
        return
    return "\n".join(l.rstrip() for l in text.splitlines()).strip()

def compile_candidates(defs, mode, mw, tmp, header=HEADER, reader=functions_in_object):
    path = tmp / (("mw_" if mw else "") + ("size_" if tmp.name=="size" else "") + "structured_" + mode + ".c")
    viable = dict(defs)
    # Isolate malformed decompiler output without weakening the final build.
    while viable:
        path.write_text(header + "\n".join(f'#line 1 "{n}"\n' + body.replace("NAME",n) for n,body in viable.items()))
        checker = ROOT / "tools/python/ziglang/zig.exe"
        result = subprocess.run([checker,"cc","-target","arm-freestanding-eabi","-std=c99","-c","-o",str(tmp/"syntax.o"),
                                 "-Wall","-Werror=uninitialized","-Werror=return-type","-Werror=int-conversion",
                                 "-Werror=incompatible-pointer-types","-Werror=pointer-sign",
                                 "-ferror-limit=0",str(path)], capture_output=True, text=True)
        bad = set(re.findall(r"^(\w+):\d+:\d+: (?:fatal )?error:", result.stderr, re.M))
        if not result.returncode or (not bad and "warnings generated." in result.stderr and result.stderr.count("error:") == 1 and "error: FileNotFound" in result.stderr):
            break
        if not bad.intersection(viable):
            raise RuntimeError(result.stderr[-2000:])
        for name in bad:
            viable.pop(name,None)
    if not viable:
        return {}
    # CW accepts the common C subset. Drop only specifically diagnosed routines.
    while True:
        source = header
        owner = {}
        start = source.count("\n") + 1
        for name, body in viable.items():
            block = body.replace("NAME",name) + "\n"
            owner.update(dict.fromkeys(range(start,start+block.count("\n")),name))
            source += block
            start += block.count("\n")
        path.write_text(source)
        try:
            return reader(compile_c(path,mode,path.with_suffix(".o")))
        except subprocess.CalledProcessError:
            if not mw:
                raise
            import os
            cw = ROOT / "tools/cw/mwccarm"
            args = [cw / "2.0/sp2p4/mwccarm.exe","-proc","arm946e","-lang","c99","-interworking","-O4,s" if tmp.name=="size" else "-O4,p",
                    *(["-thumb"] if mode=="thumb" else []),"-c",path,"-o",path.with_suffix(".o")]
            res = subprocess.run(args,env=dict(os.environ,LM_LICENSE_FILE=str(cw/"license.dat")),capture_output=True,text=True)
            bad = {owner.get(int(n)) for n in re.findall(r"^#\s+(\d+):",res.stdout+res.stderr,re.M)}
            if not bad.intersection(viable):
                return {}
            for name in bad:
                viable.pop(name,None)
            path.write_text(HEADER+"\n".join(f'#line 1 "{n}"\n'+b.replace("NAME",n) for n,b in viable.items()))

def main():
    with (ROOT / "data/matches" / "leaf_matches.tsv").open() as f:
        existing = {(r["region"],r["module"],int(r["address"],16)) for r in csv.DictReader(f,delimiter="\t")}
    defs = defaultdict(dict)
    targets = defaultdict(list)
    for region in ("usa","eur"):
        for module in modules(region):
            db = module.name if module.name.startswith("ov") else "arm9"
            path = ROOT / "ida/databases" / region / (db+".pseudocode.c")
            blocks = dict((int(a,16),b) for a,b in re.findall(r"^// ([0-9a-f]{8})\n(.*?)(?=^// [0-9a-f]{8}\n|\Z)",path.read_text(encoding="utf-8"), re.M|re.S))
            for sym, mode, size, addr in module.symbols:
                key = region,module.name,addr
                if key in existing:
                    continue
                options = [normalize(blocks[addr])] if addr in blocks else []
                try:
                    options.append(lift(module,mode,size,addr))
                except (Unsupported,ValueError):
                    pass
                for body in filter(None,options):
                    n = "f_"+hashlib.sha256(body.encode()).hexdigest()[:16]
                    defs[mode][n] = body
                    start = addr-module.base
                    targets[mode,n].append((key,sym,module.data[start:start+size]))
    tmp = ROOT/"build/candidates"
    rows = []
    for mode,bodies in defs.items():
        for mw in (True,False):
            print("compiling",mode,"Metrowerks" if mw else "Clang",len(bodies),flush=True)
            compiled = compile_candidates(bodies,mode,mw,tmp)
            accepted = {}
            for name,code in compiled.items():
                for key,sym,expected in targets.get((mode,name),[]):
                    if key not in existing and code == expected:
                        existing.add(key)
                        region,module,addr = key
                        impl = accepted.setdefault(name, f"{module}_{addr:08x}_{region}_body")
                        rows.append((region,module,sym,hex(addr),mode,len(code),impl))
            out = ROOT/"src"/(("mw_" if mw else "")+"structured_"+mode+".c")
            out.write_text(HEADER+"\n\n".join(bodies[n].replace("NAME",impl) for n,impl in accepted.items())+"\n")
            print("accepted",len(accepted),flush=True)
    with (ROOT/"data/matches"/"structured_matches.tsv").open("w",newline="") as f:
        w=csv.writer(f,delimiter="\t")
        w.writerow(("region","module","symbol","address","mode","size","implementation"))
        w.writerows(rows)
    print(len(rows),"additional regional instances")

if __name__ == "__main__":
    main()

