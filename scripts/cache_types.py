"""Use typed loads, stores, and expression differences to recover cached near matches."""
import argparse
import csv
import json
import os
import re
import struct
import subprocess
import sys
import threading
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor, as_completed
from difflib import SequenceMatcher
from pathlib import Path

from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM
from compiled_candidates import ADDRESS, extracts, recipe
from line_matches import mismatch_lines, source_lines
from modules import ROOT, modules
from refine_matches import arm_tokens
from runtime_calls import bind_runtime
from sdk_matches import COLUMNS, bind, other_claims, references
from verify import address_functions, backend_flags, compile_c, mw_optimization, mw_version, resolve_at

sys.path.insert(0,str(ROOT/"tools/decomp-permuter"))
from src import ast_util
from perm_pycparser import c_ast as ca

WIDTHS={"ldrb":"unsigned char","ldrsb":"signed char","strb":"unsigned char",
        "ldrh":"unsigned short","ldrsh":"short","strh":"unsigned short",
        "ldr":"unsigned int","str":"unsigned int"}
POINTER=re.compile(r"\b(?:M2C_UNK(?:8|16|32)?|undefined[124]?|void|(?:(?:signed|unsigned)\s+)?(?:int|char|short)|[us](?:8|16|32)|uint|sbyte|ushort|byte|uchar)\b(?=\s*\*)")
INT=re.compile(r"\b(?:0[xX][0-9a-fA-F]+|[0-9]+)[uUlL]*\b")
COST_LIMIT=12


def debug_compile(path, mode):
    cw=ROOT/"tools/cw/mwccarm";args=["-g","-proc","arm946e","-lang","c99","-enum","int","-interworking",mw_optimization(path.name)]
    if "_typed_" in path.name:args+=["-gccext,on","-char","signed","-inline","on,noauto"]
    args+=backend_flags(path.name)
    if mode=="thumb":args+=["-thumb"]
    subprocess.run([cw/mw_version(path.name)/"mwccarm.exe",*args,"-c",path,"-o",path.with_suffix(".o")],
                   capture_output=True,check=True,env={**os.environ,"LM_LICENSE_FILE":str(cw/"license.dat")})


def parse(path,head,body,ident):
    marker="typedef int Candidate_Header_End;"
    path.write_text(head.rstrip()+"\n"+marker+"\n"+body+"\n");cw=ROOT/"tools/cw/mwccarm";pre=path.with_suffix(".i")
    subprocess.run([cw/mw_version(path.name)/"mwccarm.exe","-E","-lang","c99","-gccext,on",path,"-o",pre],
                   capture_output=True,check=True,env={**os.environ,"LM_LICENSE_FILE":str(cw/"license.dat")})
    expanded=re.sub(r"^\s*#[^\n]*","",pre.read_text(),flags=re.M)
    ast=ast_util.parse_c(expanded);fn,_=ast_util.extract_fn(ast,ident)
    pretty=ast_util.to_c(fn)
    prefix=expanded.split(marker,1)[0]+marker+"\n"
    tree=ast_util.parse_c(prefix+pretty);fn,_=ast_util.extract_fn(tree,ident)
    return fn,pretty,prefix.count("\n")+1


def typed(node,typ):
    # Cast through byte pointers before adding raw byte offsets.
    source=ast_util.to_c_raw(node)
    return ca.ID("(("+typ+")("+source+"))")


def edits(fn,hot,types,constants,commute,shifts):
    nodes=[]
    def walk(node):
        for field,child in node.children():
            if getattr(child,"coord",None):
                dist=min((abs(child.coord.line-n) for n in hot),default=999)
                nodes.append((dist,node,field,child))
            walk(child)
    walk(fn);nodes.sort(key=lambda x:x[0])
    def replace(parent,field,new):
        array=re.fullmatch(r"(\w+)\[(\d+)\]",field)
        if array:
            seq=getattr(parent,array[1]);i=int(array[2]);old=seq[i];seq[i]=new
            try:yield ast_util.to_c(fn)
            finally:seq[i]=old
        else:
            old=getattr(parent,field);setattr(parent,field,new)
            try:yield ast_util.to_c(fn)
            finally:setattr(parent,field,old)
    for dist,parent,field,n in nodes:
        if dist>3:break
        options=[]
        if isinstance(n,ca.BinaryOp):
            if n.op in ("+","*","|","&","^","==","!=") and commute:
                options.append(ca.BinaryOp(n.op,n.right,n.left))
            if n.op in ("+", "-") and types:
                for typ in types:
                    options.append(ca.BinaryOp(n.op,typed(n.left,typ+" *"),n.right))
                    options.append(ca.BinaryOp(n.op,n.left,typed(n.right,typ+" *")))
            if n.op==">>" and shifts:
                for typ in ("unsigned int","int"):options.append(ca.BinaryOp(n.op,typed(n.left,typ),n.right))
        if isinstance(n,ca.Cast):
            if types:
                for typ in types:
                    options.append(typed(n.expr,typ+" *") if isinstance(n.to_type.type,ca.PtrDecl) else typed(n.expr,typ))
            options.append(n.expr)
        if isinstance(n,ca.ArrayRef):
            for typ in types:
                options.append(ca.ArrayRef(typed(n.name,typ+" *"),n.subscript))
                options.append(ca.UnaryOp("*",typed(ca.BinaryOp("+",typed(n.name,"unsigned char *"),n.subscript),typ+" *")))
        if isinstance(n,ca.UnaryOp) and n.op=="*":
            for typ in types:
                options.append(ca.UnaryOp("*",typed(n.expr,typ+" *")))
                expr=n.expr.expr if isinstance(n.expr,ca.Cast) else n.expr
                if isinstance(expr,ca.BinaryOp) and expr.op=="+":
                    for pt in (typ,"unsigned char"):
                        inner=ca.BinaryOp("+",typed(expr.left,pt+" *"),expr.right)
                        options.append(ca.UnaryOp("*",typed(inner,typ+" *")))
                        inner=ca.BinaryOp("+",expr.left,typed(expr.right,pt+" *"))
                        options.append(ca.UnaryOp("*",typed(inner,typ+" *")))
        if isinstance(n,ca.Constant) and INT.fullmatch(n.value):
            old=int(n.value.rstrip("uUlL"),0)
            for a,b in constants:
                if old==a: options.append(ca.ID(str(b)))
        for candidate in options:
            yield from replace(parent,field,candidate)


def raw_forms(body,head,hot,types,constants):
    lines=body.splitlines(); hot=sorted(i for i in hot if 0<=i<len(lines))
    vars=set();fields=set()
    for i in hot:
        line=lines[i];vars.update(re.findall(r"\b[A-Za-z_]\w*\b",line))
        fields.update(re.findall(r"(?:\.|->)\s*(\w+)",line))
        for typ in types:
            for m in POINTER.finditer(line):
                yield head,"\n".join(lines[:i]+[line[:m.start()]+typ+line[m.end():]]+lines[i+1:])
            changed=POINTER.sub(typ,line)
            if changed!=line:yield head,"\n".join(lines[:i]+[changed]+lines[i+1:])
        for a,b in constants:
            for m in INT.finditer(line):
                if int(m[0].rstrip("uUlL"),0)==a:
                    yield head,"\n".join(lines[:i]+[line[:m.start()]+str(b)+line[m.end():]]+lines[i+1:])
    for typ in types:
        for i,line in enumerate(lines):
            for m in POINTER.finditer(line):
                var=re.match(r"\s*\*+\s*(\w+)",line[m.end():])
                if var and var[1] in vars:
                    yield head,"\n".join(lines[:i]+[line[:m.start()]+typ+line[m.end():]]+lines[i+1:])
        for fld in fields|{v for v in vars if v.startswith("target_")}:
            pat=re.compile(r"(?m)(\b(?:extern\s+)?)(M2C_UNK(?:8|16|32)?|undefined[124]?|u(?:8|16|32)|s(?:8|16|32)|uint|int|short|char|byte|unsigned int|unsigned char)(\s+[\s*]*"+re.escape(fld)+r"\b)")
            if pat.search(head):yield pat.sub(lambda m:m[1]+typ+m[3],head),body


def observed(code,want,addr,aligned=False):
    dis=Cs(CS_ARCH_ARM,CS_MODE_ARM);types=[];constants=set();commute=shifts=False;count=0
    extra_cases=set();pairs=[]
    if aligned:
        left=arm_tokens(code,addr);right=arm_tokens(want,addr)
        for op,a,b,c,d in SequenceMatcher(None,left,right,autojunk=False).get_opcodes():
            if op=="equal":continue
            count+=max(b-a,d-c)
            for i in range(max(b-a,d-c)):
                pairs.append(((a+i)*4 if a+i<b else None,(c+i)*4 if c+i<d else None))
        if code!=want and count==0:
            pairs=[(i,i) for i in range(0,len(code),4) if code[i:i+4]!=want[i:i+4]];count=len(pairs)
    else:
        pairs=[(i,i) for i in range(0,len(code),4) if code[i:i+4]!=want[i:i+4]];count=len(pairs)
    for i,j in pairs:
        old=next(dis.disasm(code[i:i+4],addr+i),None) if i is not None else None
        new=next(dis.disasm(want[j:j+4],addr+j),None) if j is not None else None
        if new and new.mnemonic.startswith("cmp"):
            c=re.search(r", #([0-9]+)$",new.op_str)
            if c and int(c[1])<=10:extra_cases.add(int(c[1]))
        if old and old.mnemonic in ("asr","lsr","lsl","and") and not new:
            types+=["int","unsigned int"]
        if new and new.mnemonic in ("asr","lsr","lsl") and not old:
            types+=["short","unsigned short"]
        if not old or not new:continue
        if old.mnemonic in WIDTHS and new.mnemonic in WIDTHS and (old.mnemonic!=new.mnemonic or old.op_str!=new.op_str):
            types.append(WIDTHS[new.mnemonic])
        if old.mnemonic==new.mnemonic and new.mnemonic.startswith(("add","mul","and","orr","eor","cmp")):commute=True
        if "asr" in old.op_str+new.op_str+old.mnemonic+new.mnemonic or "lsr" in new.op_str+old.op_str:shifts=True
        if old.mnemonic=="and" and new.mnemonic=="mov":types+=["unsigned int","int"]
        def literal(ins):
            match=re.fullmatch(r"(?:r\d+|sb|sl|fp|ip|lr), #(-?(?:0x[0-9a-f]+|\d+))",ins.op_str)
            if ins.mnemonic not in ("mov","mvn") or not match:return None
            v=int(match[1],0);return ~v if ins.mnemonic=="mvn" else v
        x,y=literal(old),literal(new)
        if x is not None and y is not None:
            constants.add((x,y))
            if 0<=x<=255 and -128<=y<0:types+=["signed char"]
        if old.mnemonic==new.mnemonic:
            xs=re.findall(r"#(-?(?:0x[0-9a-f]+|\d+))",old.op_str);ys=re.findall(r"#(-?(?:0x[0-9a-f]+|\d+))",new.op_str)
            if len(xs)==len(ys):
                for x,y in zip(xs,ys):
                    x,y=int(x,0),int(y,0)
                    if x!=y:constants.add((x,y))
    return count,list(dict.fromkeys(types)),constants,commute,shifts,extra_cases


def compile_group(path,head,named):
    path.write_text(head.rstrip()+"\n\n"+"\n\n".join(named.values())+"\n")
    try:return address_functions(compile_c(path,"arm",path.with_suffix(".o"),True))
    except subprocess.CalledProcessError:
        if len(named)<2:return {}
        keys=list(named);split=len(keys)//2
        return compile_group(path,head,{k:named[k] for k in keys[:split]})|compile_group(path,head,{k:named[k] for k in keys[split:]})


def seek(entry,want,refmap,region,limit,aligned):
    addr=entry["addr"];mod=entry["mod"];old=entry["name"];file=ROOT/entry["file"]
    original=address_functions(file).get(old)
    if not original:return
    own=old.startswith(f"{mod}_{addr:08x}_{region}_")
    found=(bind(original,addr,refmap) if original[1] else (original,{})) if not own or not aligned else None
    if not found and not own:return
    parts=extracts(file.with_suffix(".c"),old)
    if not parts:return
    head,body=parts
    mapping={k:re.sub(r"(?<=target_)[a-f0-9]{8}",f"{v:08x}",k) for k,v in (found[1] if found else {}).items() if ADDRESS.fullmatch(k)}
    ident=f"{mod}_{addr:08x}_{region}_cache_types"
    rewrite=lambda m:mapping.get(m[0],m[0])
    head=ADDRESS.sub(rewrite,head);body=ADDRESS.sub(rewrite,body.replace(old,ident))
    opts=recipe(file.stem);work=ROOT/"build/cache-types"/str(threading.get_ident());work.mkdir(parents=True,exist_ok=True)
    filename=f"mw_calls_{opts}{ident}_arm.c";path=work/f"mw_calls_{opts}trial_arm.c"
    def baseline(code):
        path.write_text(head.rstrip()+"\n\n"+code+"\n")
        try:debug_compile(path,"arm");obj=address_functions(path.with_suffix(".o"))[ident]
        except (subprocess.CalledProcessError,KeyError):return
        raw=resolve_at(bind_runtime(ident,obj),addr)
        if not raw or len(raw)%4 or (len(raw)!=len(want) and not aligned):return
        diag=observed(raw,want,addr,aligned)
        if diag[0]>(max(COST_LIMIT,entry["diffs"]+4) if aligned else COST_LIMIT):return
        lines=source_lines(path.with_suffix(".o"),ident)
        begin=head.rstrip().count("\n")+3
        _,hot=mismatch_lines(raw,want,"arm",lines,begin,addr)
        return diag,hot
    info=baseline(body)
    if not info:return
    (n,types,constants,commute,shifts,cases),hot=info
    choices=defaultdict(list);choices[head].append(body)
    if n:
        for h,b in raw_forms(body,head,hot,types,constants):choices[h].append(b)
        if aligned:
            from cache_control import control_edits, signature_edits
            for b in control_edits(body,hot,cases):choices[head].append(b)
            for h,b in signature_edits(head,body,hot,types):choices[h].append(b)
        try:fn,pretty,start=parse(path,head,body,ident);pi=baseline(pretty)
        except Exception:pi=None
        if pi:
            (nd,ts,cs,flip,shift,_),ph=pi
            if nd<=n+1:
                choices[head].append(pretty)
                for i,b in enumerate(edits(fn,[start+j for j in ph],ts,cs,flip,shift)):
                    choices[head].append(b)
                    if i>=limit*2:break
    total=0
    for index,(h,bs) in enumerate(choices.items()):
        if aligned and index>48:break
        unique=list(dict.fromkeys(bs))
        for i in range(0,min(len(unique),limit),24):
            block=unique[i:i+24]
            group={f"{ident}_v{k}":b.replace(ident+"(",f"{ident}_v{k}(",1) for k,b in enumerate(block)}
            objects=compile_group(path,h,group);total+=len(objects)
            for k,obj in objects.items():
                if k not in group or resolve_at(bind_runtime(k,obj),addr)!=want:continue
                final=group[k].replace(k+"(",ident+"(",1);one=compile_group(path,h,{ident:final}).get(ident)
                if one and resolve_at(bind_runtime(ident,one),addr)==want:return filename,h.rstrip()+"\n\n"+final.strip()+"\n",ident


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--region",default="usa");p.add_argument("--jobs",type=int,default=3);p.add_argument("--trials",type=int,default=128)
    p.add_argument("--aligned",action="store_true");p.add_argument("--limit",type=int)
    p.add_argument("--index",type=Path)
    p.add_argument("--skip",type=int,default=0)
    args=p.parse_args();region=args.region;known=other_claims("")
    kind="aligned" if args.aligned else "near"
    data=json.loads((args.index or ROOT/f"build/compiled-{kind}-{region}.json").read_text())
    mods={m.name:m for m in modules(region)}
    refs={m:references(region,m) for m in mods};tasks=defaultdict(list)
    for r in data:
        if (region,r["mod"],r["addr"]) not in known:tasks[r["mod"],r["addr"]].append(r)
    keys=sorted(tasks,key=lambda k:(tasks[k][0]["diffs"],-tasks[k][0]["size"]))
    keys=keys[args.skip:args.skip+args.limit if args.limit else None]
    def worker(key):
        mod,addr=key;m=mods[mod];size=tasks[key][0]["size"];want=m.data[addr-m.base:addr-m.base+size]
        for ent in tasks[key]:
            hit=seek(ent,want,refs[mod],region,args.trials,args.aligned)
            if hit:return hit
    dest=ROOT/"src/cache_types"/region;dest.mkdir(parents=True,exist_ok=True)
    manifest=ROOT/"data/matches"/f"cache_types_{region}_matches.tsv";matched=0
    with ThreadPoolExecutor(args.jobs) as pool:
        jobs={pool.submit(worker,key):key for key in keys}
        for i,future in enumerate(as_completed(jobs),1):
            key=jobs[future];hit=future.result()
            mod,addr=key
            if hit and (region,mod,addr) not in other_claims(""):
                name,source,ident=hit;(dest/name).write_text(source)
                sym,mode,size,_=next(s for s in mods[mod].symbols if s[3]==addr);new=not manifest.exists()
                with manifest.open("a",newline="") as stream:
                    w=csv.writer(stream,delimiter="\t",lineterminator="\n")
                    if new:w.writerow(COLUMNS)
                    w.writerow((region,mod,sym,hex(addr),mode,size,ident))
                print("match",mod,hex(addr),size,flush=True);matched+=1
            if i%10==0 or i==len(keys):print(i,"/",len(keys),matched,"matches",flush=True)


if __name__=="__main__":main()
