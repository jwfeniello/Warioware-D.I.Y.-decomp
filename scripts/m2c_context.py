"""Infer ARM argument registers at module boundaries for the m2c context."""
import collections
import json
import re
import sys
import capstone as cs
from capstone.arm import ARM_CC_AL, ARM_CC_INVALID, ARM_REG_R0, ARM_REG_R1, ARM_REG_R2, ARM_REG_R3, ARM_REG_PC
from modules import ROOT, modules
from m2c_matches import BODY, PREAMBLE

ARG = {reg:1<<i for i,reg in enumerate((ARM_REG_R0,ARM_REG_R1,ARM_REG_R2,ARM_REG_R3))}
def mask(regs):
    return sum(ARG.get(reg,0) for reg in set(regs))

def infer(region):
    parts = list(modules(region))
    shared={a:(m.name,a) for m in parts[:3] for _,_,_,a in m.symbols}
    engines={mode:cs.Cs(cs.CS_ARCH_ARM,flag) for mode,flag in (("arm",cs.CS_MODE_ARM),("thumb",cs.CS_MODE_THUMB))}
    for engine in engines.values():
        engine.detail=True
    needs,forward={},{}
    for module in parts:
        names=shared|{a:(module.name,a) for _,_,_,a in module.symbols}
        for _,mode,size,addr in module.symbols:
            key=(module.name,addr)
            offset=addr-module.base
            data=module.data[offset:offset+size]
            pending=[(addr,15)]
            seen={}
            reads=0
            edges=collections.defaultdict(int)
            # Decode reachable blocks only. A bit means the register still carries its entry value.
            while pending:
                pc,live=pending.pop()
                while live and addr<=pc<addr+size:
                    if live & ~seen.get(pc,0)==0:
                        break
                    seen[pc]=seen.get(pc,0)|live
                    at=pc-addr
                    ins=next(engines[mode].disasm(data[at:at+4],pc,1),None)
                    if ins is None:
                        break
                    try:
                        uses,defs=ins.regs_access()
                    except cs.CsError:
                        break
                    cond=ins.cc not in (ARM_CC_AL,ARM_CC_INVALID)
                    is_call=ins.id in (cs.arm.ARM_INS_BL,cs.arm.ARM_INS_BLX)
                    is_branch=ins.id==cs.arm.ARM_INS_B
                    target=None
                    if (is_call or is_branch) and ins.operands and ins.operands[0].type==cs.arm.ARM_OP_IMM:
                        target=ins.operands[0].imm & 0xfffffffe
                    if ins.mnemonic!="push":
                        reads|=live & mask(uses)
                    if target in names and (is_call or target<addr or target>=addr+size):
                        edges[names[target]]|=live
                    if is_call:
                        if not cond:
                            live=0
                    elif is_branch:
                        if target is not None and addr<=target<addr+size:
                            pending.append((target,live))
                        if not cond:
                            break
                    elif ARM_REG_PC in defs and not cond:
                        break
                    elif not cond:
                        live &= ~mask(defs)
                    pc+=ins.size
            needs[key]=reads
            forward[key]=edges
    changed=True
    while changed:
        changed=False
        for key,edges in forward.items():
            inputs=needs[key]
            for callee,live in edges.items():
                inputs |= needs.get(callee,0)&live
            if inputs!=needs[key]:
                needs[key]=inputs
                changed=True
    return parts,needs

def usable_type(text):
    text=re.sub(r"\b(arg\d+|unused\d+)\b","",text).strip()
    if "*" in text or "[" in text:
        # Keep primitive pointer types when identified, collapse incomplete structures.
        if "struct" in text or "(" in text or "[" in text:
            return "void *"
    if re.fullmatch(r"(?:void|[suf](?:8|16|32|64)|M2C_UNK(?:8|16|32|64)?|char|int)(?:\s*\*)*",text):
        return text.replace("M2C_UNK","s32") if text=="M2C_UNK" else text
    return "s32"

def build(region):
    parts,needs=infer(region)
    listings=ROOT/"build/m2c"/region
    out=ROOT/"build/m2c-context"/region
    out.mkdir(parents=True,exist_ok=True)
    pseudo={}
    for path in listings.glob("*.c"):
        if "-" not in path.stem or path.name.startswith("mw_"):
            continue
        for m in BODY.finditer(path.read_text(errors="replace")):
            ret,name,params,_=m.groups()
            args=[] if params in ("","void") else [usable_type(p) for p in params.split(",")]
            pseudo[name]=(usable_type(ret),args)
    shared={}
    for module in parts:
        decls={}
        for n,_,_,a in module.symbols:
            if not re.fullmatch(r"[a-zA-Z_]\w*",n):
                continue
            inputs=needs[module.name,a].bit_length()
            ret,args=pseudo.get(n,("s32",[]))
            # Dead trailing arguments can still participate in direct forwarding and stack calls.
            args=args+["s32"]*max(0,inputs-len(args))
            decls[n]=ret+" "+n+"("+(", ".join(args) or "void")+");"
        if module.name in ("main","itcm","dtcm"):
            shared.update(decls)
        (out/(module.name+".json")).write_text(json.dumps(decls))
    with (out/"shared.json").open("w") as f:
        json.dump(shared,f)
    for listing in listings.glob("*.s"):
        module=listing.stem.split("-")[0]
        all_decls=shared|json.loads((out/(module+".json")).read_text())
        refs=set(re.findall(r"\b\w+\b",listing.read_text())) & all_decls.keys()
        header=PREAMBLE.partition("#define")[0]+"\n".join(all_decls[n] for n in sorted(refs))+"\n"
        (out/(listing.stem+".h")).write_text(header)
    print(region,"inferred entry register use for",len(needs),"functions",flush=True)

if __name__=="__main__":
    build(sys.argv[1])
