"""Export overlay pseudocode with the ARM9 main program loaded at its real address."""
import json
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from analysis_elf import make_elf
from modules import ROOT, Module, modules

TYPES={"s8":"signed char","u8":"unsigned char","s16":"short","u16":"unsigned short",
       "s32":"int","u32":"unsigned int","s64":"long long","u64":"unsigned long long","f32":"float","f64":"double",
       "M2C_UNK":"int","M2C_UNK8":"char","M2C_UNK16":"short","M2C_UNK32":"int","M2C_UNK64":"long long"}

def split(region,m):
    c=ROOT/"config"/region/"arm9"
    if m.name.startswith("ov"):
        c=c/"overlays"/m.name
    elif m.name!="main":
        c=c/m.name
    parts=[]
    for name,first,last,kind in re.findall(r"^\s+\.(\w+)\s+start:(0x\w+) end:(0x\w+) kind:(\w+)",(c/"delinks.txt").read_text(),re.M):
        a,b=int(first,16),int(last,16)
        if a==b:
            continue
        blob=m.data[a-m.base:b-m.base] if kind!="bss" else b""
        functions=[row for row in m.symbols if a<=row[3]<b]
        flags=5 if kind=="code" else 4 if kind=="rodata" else 6
        parts.append(Module(m.name+"_"+name,a,blob,b-a-len(blob),functions,flags))
    return parts

def export(region,prepare_only=False):
    dest=ROOT/"build/ida-combined"/region
    dest.mkdir(exist_ok=True,parents=True)
    parts=list(modules(region))
    shared=[s for m in parts[:3] for s in split(region,m)]
    contexts=ROOT/"build/m2c-context"/region
    def context(name):
        path=contexts/(name+".json")
        return json.loads(path.read_text()) if path.is_file() else {}
    common=context("shared")
    def one(module):
        base=dest/module.name
        if base.with_suffix(".c").exists():
            return
        if prepare_only and all(base.with_suffix(ext).is_file() for ext in (".elf",".json")):
            return
        segments=shared if module.name=="main" else shared+split(region,module)
        targets=[s for m in (parts[:3] if module.name=="main" else [module]) for s in m.symbols]
        decls=common|context(module.name)
        all_symbols=[row for seg in segments for row in seg.symbols]
        signatures={}
        for name,mode,size,a in all_symbols:
            if name not in decls or size<=4:
                continue
            signatures[a]=re.sub(r"\b("+"|".join(TYPES)+r")\b",lambda m:TYPES[m[1]],decls[name])
        # Preserve secure-area system-call analysis from the original database.
        job=dict(signatures=signatures,export=sorted({a for _,_,_,a in targets if a>=0x02000800 or a<0x02000000}))
        base.with_suffix(".json").write_text(json.dumps(job))
        elf=base.with_suffix(".elf")
        make_elf(elf,segments,0x02000800)
        if prepare_only:
            return
        exe=r"C:\Program Files\IDA Professional 9.5\idat.exe"
        subprocess.run([exe,"-A","-c","-L"+str(base.with_suffix(".log")),"-o"+str(base.with_suffix(".i64")),
                        "-S"+str(ROOT/"scripts/ida_typed_export.py"),str(elf)],
                       env=dict(os.environ,WWDIY_EXPORT=str(base)),check=True)
        if not base.with_suffix(".c").exists():
            raise RuntimeError("IDA export failed for "+module.name)
        print(module.name,flush=True)
    with ThreadPoolExecutor(3) as pool:
        list(pool.map(one,[parts[0],*parts[3:]]))

if __name__=="__main__":
    export(sys.argv[1],"--prepare-only" in sys.argv[2:])
