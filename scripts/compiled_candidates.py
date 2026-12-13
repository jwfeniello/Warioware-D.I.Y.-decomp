"""Find complete compiled C candidates that also match another game function."""
import argparse
import bisect
import csv
import json
import re
import struct
import subprocess
from collections import defaultdict
from pathlib import Path

from modules import ROOT, modules
from runtime_calls import bind_runtime
from sdk_matches import COLUMNS, bind, other_claims, references
from verify import address_functions, compile_c, resolve_at

SECTION = struct.Struct("<10I")
SYMBOL = struct.Struct("<IIIBBH")
ID = re.compile(r"(?:main|[id]tcm|ov\d+)_[a-f0-9]{8}_(?:usa|eur)")
ADDRESS = re.compile(r"\btarget_[a-f0-9]{8}(?:_a\d+)?(?:_pair)?\b")
DEFINITION = re.compile(r"(?m)^[ \t]*(?:[A-Za-z_][\w \t*]*?)(\b(?:main|[id]tcm|ov\d+)_[0-9a-f]{8}_(?:usa|eur)\w*)\s*\([^;{}]*\)\s*\{")
LEX = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[{}]', re.S)
IGNORED = {"sdk","sdk-types","matching","static-tables","static-version-search","fingerprints",
           "sdk-source-search","sdk-layouts","compiler-attribution","ast-permuter","candidate-cross"}
PREFIX = ("m2c","ghidra","typed","sweep","refine","angr","linear")


def symbols(raw, sizes):
    if raw[:6]!=b"\x7fELF\x01\x01" or len(raw)<52 or struct.unpack_from("<H",raw,18)[0]!=40:
        return
    offset=struct.unpack_from("<I",raw,32)[0]
    step,total=struct.unpack_from("<HH",raw,46)
    if step!=SECTION.size or offset+step*total>len(raw):
        return
    sections=[SECTION.unpack_from(raw,offset+i*step) for i in range(total)]
    table=next((s for s in sections if s[1]==2),None)
    if table is None or table[9]!=SYMBOL.size:return
    strings=sections[table[6]]
    rels=defaultdict(list)
    for sec in sections:
        if sec[1] in (4,9) and sec[9]:
            rels[sec[7]].extend(struct.unpack_from("<I",raw,j)[0] for j in range(sec[4],sec[4]+sec[5],sec[9]))
    for offsets in rels.values():offsets.sort()
    for j in range(table[4],table[4]+table[5],table[9]):
        name,value,length,info,_,ix=SYMBOL.unpack_from(raw,j)
        if (info & 15)!=2 or length not in sizes or ix>=total:continue
        start=value&~1; data_at=sections[ix][4]+start
        if start+length>sections[ix][5]:continue
        offsets=rels.get(ix,())
        lo=bisect.bisect_left(offsets,start);hi=bisect.bisect_left(offsets,start+length)
        places=tuple(p-start for p in offsets[lo:hi])
        yield strings[4]+name, raw[data_at:data_at+length], places


def spans(size, places):
    start=0
    for off in places:
        if off>start:yield start,off
        start=off+4
    if start<size:yield start,size


def extracts(file, name):
    source=file.read_text(errors="replace")
    head=None
    for match in DEFINITION.finditer(source):
        if head is None:head=source[:match.start()]
        if match[1]!=name:continue
        depth=1
        for token in LEX.finditer(source,match.end()):
            if token[0]=="{":depth+=1
            elif token[0]=="}":
                depth-=1
                if not depth:
                    code=source[match.start():token.end()]
                    if re.search(r"\b(?:__asm__|__asm|asm|INCBIN)\b",code):return
                    return head,code


def publish(file, obj, source_name, row, wanted, opts, refmap, written):
    region,module,sym,addr,mode,size=row
    key=region,module,addr
    bound=bind(obj,addr,refmap) if obj[1] else (obj,{})
    if not bound or resolve_at(bound[0],addr)!=wanted:return False
    source=extracts(file,source_name)
    if not source:return False
    head,code=source
    ident=f"{module}_{addr:08x}_{region}_compiled_candidate"
    # A decompiler may use the same external function with several call-site
    # prototypes. Keep the suffix so that those declarations remain distinct.
    names={name:re.sub(r"(?<=target_)[0-9a-f]{8}",f"{address:08x}",name)
           for name,address in bound[1].items() if ADDRESS.fullmatch(name)}
    next_name=lambda m:names.get(m[0],m[0])
    code=ADDRESS.sub(next_name,code.replace(source_name,ident))
    head=ADDRESS.sub(next_name,head)
    updated=head.rstrip()+"\n\n"+code.strip()+"\n"
    work=ROOT/"build/candidate-cross";work.mkdir(exist_ok=True)
    out=ROOT/"src/compiled_candidates"/region;out.mkdir(parents=True,exist_ok=True)
    for flags in dict.fromkeys([opts, "typed_"+opts if "typed_" not in opts else opts.removeprefix("typed_")]):
        trial=work/f"mw_calls_{flags}{ident}_{mode}.c"
        trial.write_text(updated)
        try: fresh=address_functions(compile_c(trial,mode,trial.with_suffix(".o"),True)).get(ident)
        except subprocess.CalledProcessError:continue
        if not fresh or resolve_at(bind_runtime(ident,fresh),addr)!=wanted:continue
        if key in other_claims(""):return False
        (out/trial.name).write_text(updated)
        manifest=ROOT/"data/matches"/f"compiled_candidates_{region}_matches.tsv";new=not manifest.exists()
        with manifest.open("a",newline="") as stream:
            w=csv.writer(stream,delimiter="\t",lineterminator="\n")
            if new:w.writerow(COLUMNS)
            w.writerow((region,module,sym,hex(addr),mode,size,ident))
        written.add(key)
        return True
    return False


def recipe(stem):
    keep=("typed","sp1p5","dsi12","cw12","size","o2p","o3p","o1p","o2s")
    result="".join(p+"_" for p in stem.split("_") if p in keep)
    backend=re.search(r"_backend_([a-z0-9]+)_",stem)
    return result+("backend_"+backend[1]+"_" if backend else "")


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--regions",nargs="+",choices=["usa","eur"],default=["usa"])
    ap.add_argument("--folders",nargs="+");ap.add_argument("--minimum",type=int,default=32)
    args=ap.parse_args()
    known=other_claims(""); refs={}; targets=defaultdict(list)
    for region in args.regions:
        for m in modules(region):
            refs[region,m.name]=references(region,m.name)
            for sym,mode,n,a in m.symbols:
                if n>=args.minimum and (region,m.name,a) not in known:
                    targets[mode,n].append(((region,m.name,sym,a,mode,n),m.data[a-m.base:a-m.base+n]))
    paths=subprocess.run(["rg","--files","--no-ignore","-g","*.o","build"],cwd=ROOT,capture_output=True,check=True)
    files=[]
    for line in paths.stdout.decode().splitlines():
        relative=Path(line)
        if len(relative.parts)<3:continue
        folder=relative.parts[1]
        if folder in IGNORED or args.folders and folder not in args.folders:continue
        if not relative.stem.startswith("mw_calls_") or not relative.stem.endswith(("_arm","_thumb")):continue
        files.append((folder,relative))
    files.sort(key=lambda v:(next((i for i,k in enumerate(PREFIX) if v[0].startswith(k)),99),str(v[1])))
    sizes={mode:{size for typ,size in targets if typ==mode} for mode in ("arm","thumb")}
    misses=set(); attempts=set(); written=set(); count=hits=0
    print(len(files),"objects",sum(map(len,targets.values())),"unmatched targets",flush=True)
    for number,(folder,relative) in enumerate(files,1):
        objfile=ROOT/relative;source=objfile.with_suffix(".c")
        if not source.is_file():continue
        mode=objfile.stem.rsplit("_",1)[-1]
        try:raw=objfile.read_bytes()
        except OSError:continue
        complete=None
        for name_at,data,places in symbols(raw,sizes[mode]):
            count+=1
            signature=hash((data,places,mode))
            if signature in misses:continue
            chunks=sorted(spans(len(data),places),key=lambda v:v[0]-v[1])
            if not chunks:continue
            i,j=chunks[0];sample=data[i:j]
            possible=[]
            for row,wanted in targets[mode,len(data)]:
                if wanted[i:j]==sample and all(wanted[p:q]==data[p:q] for p,q in chunks[1:]):
                    possible.append((row,wanted))
            if not possible:misses.add(signature);continue
            name=raw[name_at:raw.index(0,name_at)].decode(errors="replace")
            if not ID.match(name):continue
            for row,wanted in possible:
                region,module,_,addr,_,_=row;key=region,module,addr
                if key in written:continue
                attempt=(name,key,signature,recipe(objfile.stem))
                if attempt in attempts:continue
                attempts.add(attempt);hits+=1
                if complete is None:complete=address_functions(objfile)
                candidate=complete.get(name)
                if candidate and publish(source,candidate,name,row,wanted,recipe(objfile.stem),refs[region,module],written):
                    print("match",region,module,hex(addr),len(wanted),"from",relative,name,flush=True)
        if number%2500==0 or number==len(files):
            print(number,"/",len(files),count,"functions",hits,"candidates",len(written),"matches",flush=True)


if __name__=="__main__":main()
