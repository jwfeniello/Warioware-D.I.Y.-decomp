"""Show instruction differences for the best recovered C candidate for an address."""
import argparse
import difflib
import json
import re
from pathlib import Path
import capstone
from modules import ROOT,modules
from m2c_matches import compile_subset
from m2c_sweep import EXTRA
from verify import resolve_at
from verify import mw_optimization
from compiler_feedback import opt_tag

def best_source(region,module,addr):
    best=None
    for path in (ROOT/"build/refine"/region).glob("*/"+module+"-*.json"):
        data=json.loads(path.read_text())
        for item in data["candidates"]:
            if int(item["row"][3],16)==addr and (best is None or item["score"]<best[0]["score"]):
                best=(item,data["structs"])
    if best is None:
        raise KeyError((module,hex(addr)))
    return best

def assemble(region,mod,seed,structs,body=None):
    row=tuple(seed["row"])
    addr=int(row[3],16);ident=row[-1]
    original=mod.data[addr-mod.base:addr-mod.base+row[5]]
    objdir=ROOT/"build/refine"/region/"manual"
    objdir.mkdir(exist_ok=True)
    opt=opt_tag(seed)
    file=objdir/("mw_calls_typed_"+opt+ident+"_"+row[4]+".c")
    group={ident:(row,body or seed["body"],set(seed["decls"]),original)}
    objects=compile_subset(file,structs,group,row[4],[mw_optimization(file.name),*EXTRA])
    binary=resolve_at(objects[ident],addr) if ident in objects else None
    return binary,original

def normalized_arm(data,addr):
    decoder=capstone.Cs(capstone.CS_ARCH_ARM,capstone.CS_MODE_ARM)
    decoded=[]
    for pos in range(0,len(data),4):
        ins=next(decoder.disasm(data[pos:pos+4],addr+pos,count=1),None)
        if not ins:
            decoded.append(data[pos:pos+4].hex());continue
        op=ins.op_str
        rel=re.fullmatch(r"([^,]+), \[pc(?:, #(-?(?:0x[0-9a-f]+|\d+)))?\]",op)
        if ins.mnemonic.startswith("ldr") and rel:
            index=pos+8+int(rel[2] or "0",0)
            if 0<=index<=len(data)-4:
                op=f"{rel[1]}, ={int.from_bytes(data[index:index+4],'little'):#x}"
        if ins.mnemonic.startswith("b") and re.fullmatch(r"#0x[0-9a-f]+",op) and addr<=int(op[1:],16)<addr+len(data):
            op="local"
        decoded.append(ins.mnemonic+" "+op)
    return decoded

def display(data,wanted,addr,mode,semantic=False):
    if data is None:
        print("Compilation or relocation failed")
        return
    width=4 if mode=="arm" else 2
    if semantic and mode=="arm":
        left,right=(normalized_arm(part,addr) for part in (data,wanted))
        for op,a,b,c,d in difflib.SequenceMatcher(None,left,right,autojunk=False).get_opcodes():
            if op!="equal":print(hex(a*4),left[a:b],"=>",hex(c*4),right[c:d])
        return
    md=capstone.Cs(capstone.CS_ARCH_ARM,capstone.CS_MODE_ARM if width==4 else capstone.CS_MODE_THUMB)
    def words(block):
        return [block[i:i+width] for i in range(0,len(block),width)]
    def describe(value,pc):
        ins=next(md.disasm(value,pc,count=1),None)
        return (ins.mnemonic+" "+ins.op_str) if ins else value.hex()
    left,right=words(data),words(wanted)
    print("Compiled",len(data),"original",len(wanted))
    diff=difflib.SequenceMatcher(None,left,right,autojunk=False)
    for op,a,b,c,d in diff.get_opcodes():
        if op!="equal":
            print(hex(a*width),[describe(i,addr+(a+k)*width) for k,i in enumerate(left[a:b])],
                  "=>",hex(c*width),[describe(i,addr+(c+k)*width) for k,i in enumerate(right[c:d])])

def main():
    p=argparse.ArgumentParser()
    p.add_argument("region");p.add_argument("module");p.add_argument("address",type=lambda s:int(s,16))
    p.add_argument("--body",action="store_true");p.add_argument("--semantic",action="store_true");args=p.parse_args()
    source,structs=best_source(args.region,args.module,args.address)
    mod=next(m for m in modules(args.region) if m.name==args.module)
    if args.body:
        print(source["body"])
    data,wanted=assemble(args.region,mod,source,structs)
    display(data,wanted,args.address,source["row"][4],args.semantic)

if __name__=="__main__":
    main()

