"""Re-decompile callers after correcting signatures from failed argument and return reads."""
import argparse
import re
import zlib
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from m2c_listings import FUNCTION,decompile
from m2c_matches import BODY
from modules import ROOT
from verify import match_rows
from word_objects import call_args

CALL=re.compile(r"\b(func_(?:ov\d+_)?[a-f0-9]{8}(?:_a\d+)?)\(")
BRANCH=re.compile(r"^(\s*blx? )(func_(?:ov\d+_)?[a-f0-9]{8}(?:_a\d+)?)\s*$")
PROTO=re.compile(r"^(.+?)\b(func_\w+)\(([^;()]*)\);$")
ERROR=re.compile(r"(?:\([\w *]+\)\s*)*M2C_ERROR\(/\* (?:Read from unset register \$r\d+|Unable to find stack arg 0x[0-9a-f]+ in block) \*/\)")

def input_counts(body):
    observations=defaultdict(set)
    for m in CALL.finditer(body):
        args,_=call_args(body,m.end())
        if args==[""]:args=[]
        count=len(args)
        while count and ERROR.fullmatch(args[count-1]):
            count-=1
        if not any("M2C_ERROR" in a for a in args[:count]):
            observations[m[1]].add((count,count!=len(args)))
    changes={}
    for name,sites in observations.items():
        lengths={count for count,_ in sites}
        if len(lengths)==1 and any(err for _,err in sites):
            changes[name]=lengths.pop()
    return changes

def reads_result(lines):
    for line in lines:
        ins=line.strip().split(" ;",1)[0]
        if not ins:continue
        if ins.startswith(".") or ":" in ins:return False
        op,_,args=ins.partition(" ")
        if op.startswith(("bl","pop","bx")) or op=="b":return False
        if not re.search(r"\br0\b",args):continue
        if op.startswith(("cmp","cmn","tst","teq","str","stm","push")):return True
        dest,_,values=args.partition(",")
        if not re.search(r"\br0\b",dest):return True
        return bool(re.search(r"\br0\b",values))
    return False

def make_listing(path,out,claimed):
    module=path.stem.split("-")[0]
    header=path.with_suffix(".h").read_text()
    protos={m[2]:(m[1].strip(),[] if m[3] in ("","void") else m[3].split(", "))
            for line in header.splitlines() if (m:=PROTO.match(line))}
    current={m[2]:m[4] for m in BODY.finditer(path.with_suffix(".c").read_text(errors="replace"))}
    blocks=[];extra={}
    for fn in FUNCTION.finditer(path.read_text()):
        sym=fn[1];body=current.get(sym)
        if body is None or (module,sym) in claimed:continue
        counts=input_counts(body)
        lines=fn[0].splitlines()
        changed=False
        for i,line in enumerate(lines):
            call=BRANCH.fullmatch(line)
            if not call or call[2] not in protos:continue
            name=call[2];ret,params=protos[name]
            keep=counts.get(name,len(params))
            if keep>len(params):continue
            if keep<len(params) and any(t in ("u64","s64","f64","...") for t in params):
                continue
            needs_result=ret=="void" and reads_result(lines[i+1:i+14])
            if not needs_result and keep==len(params):continue
            if needs_result:ret="s32"
            args=", ".join(params[:keep]) or "void"
            original=name.split("_a")[0] if re.search(r"_a\d+$",name) else name
            alias=original+"_a"+str(zlib.crc32((ret+"/"+args).encode()))
            extra[alias]=f"{ret} {alias}({args});"
            lines[i]=call[1]+alias;changed=True
        if changed:blocks.append("\n".join(lines))
    if not blocks:return None
    target=out/path.name
    asm=".syntax unified\n.text\n"+"\n".join(blocks)+"\n"
    header+="\n"+"\n".join(extra.values())+"\n"
    if not target.exists() or target.read_text()!=asm or not target.with_suffix(".h").exists() or target.with_suffix(".h").read_text()!=header:
        target.write_text(asm);target.with_suffix(".h").write_text(header)
        target.with_suffix(".c").unlink(missing_ok=True)
    return target,len(blocks)

def main():
    p=argparse.ArgumentParser()
    p.add_argument("region");p.add_argument("--jobs",type=int,default=4)
    args=p.parse_args();region=args.region
    claimed={(r["module"],r["symbol"]) for r in match_rows() if r["region"]==region}
    base=ROOT/"build/m2c-callsite"/region;out=ROOT/"build/m2c-repaired"/region
    out.mkdir(exist_ok=True,parents=True)
    tasks=[result for path in sorted(base.glob("*.s")) if (result:=make_listing(path,out,claimed))]
    print(len(tasks),"listings",sum(n for _,n in tasks),"functions with revised calls",flush=True)
    with ThreadPoolExecutor(args.jobs) as pool:
        for i,_ in enumerate(pool.map(decompile,[p for p,_ in tasks]),1):
            if i%25==0 or i==len(tasks):print(i,"/",len(tasks),flush=True)
if __name__=="__main__":
    main()
