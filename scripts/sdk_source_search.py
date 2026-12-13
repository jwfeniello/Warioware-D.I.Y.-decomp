"""Compile alternate C spellings of library functions already close to retail."""
import csv
import json
import re
import subprocess
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from modules import ROOT,modules
from sdk_matches import bind,references
from sdk_objects import build
from verify import address_functions,resolve_at

def local_forms(body):
    # Local declaration order and loop-variable lifetime affect ARM register allocation.
    declarations=list(re.finditer(r"(?m)^    (?:const |unsigned |signed )?(?:int|long|short|u8|u16|u32|s8|s16|s32|BOOL|char)\s+\**\w+(?:\[\w+\])?;\s*?$",body))
    for i,left in enumerate(declarations):
        for right in declarations[i+1:]:
            yield body[:left.start()]+right[0]+body[left.end():right.start()]+left[0]+body[right.end():]
    for m in re.finditer(r"(?m)^(\s*)(\w+) = (\w+);\s*\n\1if \(\2 ([<>]) (\d+)\) \{\s*\n\s*\2 = \5;\s*\n\1\}",body):
        pad,out,inp,op,limit=m.groups()
        sign="<=" if op==">" else ">="
        for new in (f"{out} = {limit};\n{pad}if ({inp} {sign} {limit}) {{\n{pad}    {out} = {inp};\n{pad}}}",
                    f"{out} = {inp} {sign} {limit} ? {inp} : {limit};",
                    f"{out} = {inp} {op} {limit} ? {limit} : {inp};"):
            yield body[:m.start()]+pad+new+body[m.end():]
    for m in re.finditer(r"(?m)^(\s*)(\w+) = (.*?[^|]) \| ([^|;]+);$",body):
        yield body[:m.start()]+f"{m[1]}{m[2]} = {m[4]} | {m[3]};"+body[m.end():]
    for m in re.finditer(r"(?m)^(\s*)(\w+) \|= (.+);$",body):
        yield body[:m.start()]+f"{m[1]}{m[2]} = ({m[3]}) | {m[2]};"+body[m.end():]
    for m in re.finditer(r"\bfor \((\w+) = 0; \1 < ([^;]+); \1\+\+\)",body):
        for name in ("i","j","k"):
            if name==m[1] or not re.search(r"\bint "+name+";",body):continue
            end=body.find("{",m.end())
            if end<0 or body[m.end():end].strip():continue
            depth=1;i=end+1
            while i<len(body) and depth:
                depth+=(body[i]=="{")-(body[i]=="}");i+=1
            loop=body[m.start():i]
            if re.search(r"\b"+name+r"\b",loop):continue
            yield body[:m.start()]+re.sub(r"\b"+m[1]+r"\b",name,loop)+body[i:]
    for m in re.finditer(r"(\b(?:u8|char|unsigned char)\s+\w+\[)(0x[0-9a-fA-F]+|\d+)(\])",body):
        size=int(m[2],0)
        if size>=32:
            for delta in (-4,4):
                yield body[:m.start(2)]+hex(size+delta)+body[m.end(2):]

def recover(item):
    src,rows=item
    dest=ROOT/"sdk_layouts/ds-source"/src.relative_to(ROOT/"tools")
    text=(dest if dest.is_file() else src).read_text(encoding="latin1")
    args,env=build(src,command_only=True)
    work=ROOT/"build/library-source-search"/src.relative_to(ROOT/"tools")
    work.parent.mkdir(parents=True,exist_ok=True);obj=work.with_suffix(".o")
    args=[*args,"-i",src.parent,"-c",work,"-o",obj]
    results=[]
    for row,raw in rows:
        name=row["name"];addr=int(row["address"],16)
        m=re.search(r"\b"+re.escape(name)+r"\s*\([^;{}]*\)\s*\{",text)
        if not m:continue
        end=text.find("\n}",m.end())
        if end<0:continue
        body=text[m.start():end+2]
        for changed in dict.fromkeys(local_forms(body)):
            updated=text[:m.start()]+changed+text[end+2:]
            work.write_text(updated,encoding="latin1")
            if subprocess.run(args,capture_output=True,env=env).returncode:continue
            fn=address_functions(obj).get(name)
            if not fn or len(fn[0])!=len(raw):continue
            b=bind(fn,addr,references("usa",row["module"]))
            if b and resolve_at(b[0],addr)==raw:
                text=updated;dest.parent.mkdir(parents=True,exist_ok=True)
                dest.write_text(text,encoding="latin1")
                results.append((name,len(raw)))
                print(row["module"],hex(addr),name,len(raw),flush=True)
                break
    if results and not build(src,"arm","2.0/sp2p4+ds-source",True):raise RuntimeError(str(src))

def main():
    known=set()
    for f in (ROOT / "data/matches").glob("*_matches.tsv"):
        with f.open() as stream:
            for row in csv.DictReader(stream,delimiter="\t"):
                if row["region"]=="usa":known.add((row["module"],int(row["address"],16)))
    mods={m.name:m for m in modules("usa")};groups=defaultdict(list)
    for lib in ("pokebw2","NitroDWC","GameSpy","NitroSDK","NitroSystem"):
        rows=json.loads((ROOT/"build"/f"fingerprints-{lib}-usa.json").read_text())
        for r in rows:
            mod=r["module"];addr=int(r["address"],16)
            if r["score"]<.85 or (mod,addr) in known:continue
            f=Path(r["file"])
            if f.parts[2]!="2.0_sp2p4":continue
            source=(ROOT/"tools"/Path(*f.parts[4:])).with_suffix(".c")
            a=addr-mods[mod].base
            groups[source].append((r,mods[mod].data[a:a+r["size"]]))
    with ThreadPoolExecutor(3) as pool:list(pool.map(recover,groups.items()))
if __name__=="__main__":main()
