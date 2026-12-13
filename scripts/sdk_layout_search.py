"""Try source-level member offset changes supported by the ARM code."""
import csv
import json
import os
import re
import subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import capstone
from aletheia_profiles import PROJECT, profiles
from modules import ROOT, modules
from sdk_matches import bind, references
from sdk_objects import build
from verify import address_functions, resolve_at

PADDING=re.compile(r"\b(?:unsigned char|u8|char|byte)\s+(?:pad\w*|unk\w*|reserved\w*)\s*\[([0-9a-fA-FxX \t()+*\-]+)\]",re.I)
MEMORY=re.compile(r"(\[\w+)(?:, #(-?(?:0x[0-9a-f]+|\d+)))?(\]!?)")

def differences(before,after):
    md=capstone.Cs(capstone.CS_ARCH_ARM,capstone.CS_MODE_ARM)
    offsets=set()
    for i in range(0,len(before),4):
        if before[i:i+4]==after[i:i+4]:continue
        a=next(md.disasm(before[i:i+4],i,count=1),None)
        b=next(md.disasm(after[i:i+4],i,count=1),None)
        if not a or not b or a.mnemonic!=b.mnemonic:continue
        x=MEMORY.search(a.op_str);y=MEMORY.search(b.op_str)
        if not x or not y or MEMORY.sub(r"\1\3",a.op_str)!=MEMORY.sub(r"\1\3",b.op_str):continue
        old,new=int(x[2] or 0,0),int(y[2] or 0,0)
        if new!=old and abs(new-old)<=0x400:offsets.add((old,new))
    return sorted(offsets)

def candidates(source,edits):
    for field in PADDING.finditer(source):
        try:size=eval(field[1],{"__builtins__":{}},{})
        except (ValueError,SyntaxError,NameError):continue
        for diff in sorted({new-old for old,new in edits}):
            if 0<size+diff<65536:
                yield source[:field.start(1)]+hex(size+diff)+source[field.end(1):]
    for old,new in edits:
        if old<4 or new<0:continue
        for m in re.finditer(r"(?:(?:\+|\[)\s*|#define\s+\w+\s+)("+hex(old)+r"|"+str(old)+r")\b",source,re.I):
            yield source[:m.start(1)]+hex(new)+source[m.end(1):]

def recover(row,raw):
    addr=int(row["address"],16);module=row["module"];name=row["name"]
    obj=ROOT/row["file"]
    unit=obj.relative_to(ROOT/"build/sdk/aletheia/arm/aletheia").with_suffix(".c")
    src=PROJECT/unit
    dest=ROOT/"sdk_layouts/aletheia"/unit
    if dest.is_file():return
    fn=address_functions(obj)[name]
    refs=references("usa",module)
    edits=differences(fn[0],raw)
    if not edits:return
    text=src.read_text()
    version,mode,flags=profiles()[unit.as_posix()]
    if version.startswith("dsi/dsi/"):version=version[4:]
    cw=ROOT/"tools/cw/mwccarm"
    folder=ROOT/"build/sdk-layout-search"/module/f"{addr:08x}"
    folder.mkdir(parents=True,exist_ok=True)
    c=folder/src.name;o=c.with_suffix(".o")
    command=[cw/version/"mwccarm.exe",*flags,"-nosyspath","-gccinc","-i",PROJECT/"src/matched/include","-i",ROOT/"scripts/sdk_include","-c",c,"-o",o]
    env=dict(os.environ,LM_LICENSE_FILE=str(cw/"license.dat"))
    for proposed in dict.fromkeys(candidates(text,edits)):
        c.write_text(proposed)
        res=subprocess.run(command,capture_output=True,env=env)
        if res.returncode:continue
        fn=address_functions(o).get(name)
        bound=bind(fn,addr,refs) if fn else None
        if bound and resolve_at(bound[0],addr)==raw:
            dest.parent.mkdir(parents=True,exist_ok=True);dest.write_text(proposed)
            if not build(src,mode,"aletheia-layout",True):raise RuntimeError(src)
            return f"{module} {addr:#x} {name} {len(raw)}"

def main():
    claimed=set()
    for f in (ROOT / "data/matches").glob("*_matches.tsv"):
        with f.open() as stream:
            for row in csv.DictReader(stream,delimiter="\t"):
                if row["region"]=="usa":claimed.add((row["module"],int(row["address"],16)))
    rows=json.loads((ROOT/"build/fingerprints-aletheia-usa.json").read_text())
    rows=[r for r in rows if r["compiled"]==r["size"] and (r["module"],int(r["address"],16)) not in claimed]
    mods={m.name:m for m in modules("usa")}
    def one(row):
        mod=mods[row["module"]];a=int(row["address"],16)-mod.base
        return recover(row,mod.data[a:a+row["size"]])
    with ThreadPoolExecutor(2) as pool:
        for result in pool.map(one,rows):
            if result:print(result,flush=True)
if __name__=="__main__":main()
