"""Try local C type, expression and scheduling changes on the closest compiler outputs."""
import argparse
import csv
import json
import re
import zlib
from concurrent.futures import ThreadPoolExecutor
from modules import ROOT,modules
from m2c_matches import COLUMNS,emit
from refine_matches import score_batch
from verify import match_rows
from compiler_feedback import opt_tag
from word_objects import call_args
from bulk_arguments import TARGET

def prototype_forms(body,decls):
    signatures={}
    for decl in decls:
        match=re.fullmatch(r"(.+?)\b(target_[a-f0-9]{8}(?:_a\d+)?)\(([^;]*)\);",decl)
        if match:
            signatures[match[2]]=match[1].strip(),match[3].split(", ")
    for call in TARGET.finditer(body):
        if call[1] not in signatures:continue
        ret,params=signatures[call[1]]
        args,end=call_args(body,call.end())
        if len(params)!=len(args):continue
        for i,t in enumerate(params):
            if t not in ("s8","u8","s16","u16"):continue
            for replacement in (("u" if t[0]=="s" else "s")+t[1:],"s32"):
                sig=params.copy();sig[i]=replacement
                sig=", ".join(sig)
                alias=f"target_{call[2]}_a{zlib.crc32((ret+sig).encode())}"
                fixed=args.copy()
                fixed[i]=re.sub(r"^\([su](?:8|16)\)\s*","",fixed[i])
                expr=alias+"("+", ".join(fixed)+")"
                out=body[:call.start()]+expr+body[end:]
                yield out.replace("{",f"{{\n    extern {ret} {alias}({sig});",1)

SCALAR_PARAMETER=re.compile(r"\b((?:unsigned |signed )?(?:char|short|int)|[us](?:8|16|32)|undefined[124]|byte|ushort|uint|schar)\s+(arg\d+|a[1-9]\d*|param_[1-9]\d*)\b")

def parameter_forms(body):
    head,_,tail=body.partition("{")
    sets={"byte":("s8","u8","int"),"half":("s16","u16","int"),"word":("s8","u8","s16","u16")}
    for m in SCALAR_PARAMETER.finditer(head):
        kind=m[1]
        width="byte" if kind in ("char","unsigned char","signed char","byte","schar","undefined1","s8","u8") else "half" if kind in ("short","unsigned short","signed short","ushort","undefined2","s16","u16") else "word"
        for typ in sets[width]:
            if typ!=kind:yield head[:m.start(1)]+typ+head[m.end(1):]+"{"+tail

def forms(body):
    for m in re.finditer(r"\(([su](?:8|16))\)\s*",body):
        t=m[1]
        opposite=("u" if t[0]=="s" else "s")+t[1:]
        for cast in ("",f"({opposite}) "):
            yield body[:m.start()]+cast+body[m.end():]
    atom=r"(?:arg\d+|(?:temp|var)_\w+|target_[a-f0-9]{8}|\(\w+ \* (?:0x[0-9A-F]+|\d+)\))"
    for m in re.finditer(r"("+atom+r") (\+|\*|\||&|\^) ("+atom+r")(?!\w)",body):
        yield body[:m.start()]+m[3]+" "+m[2]+" "+m[1]+body[m.end():]
    for m in re.finditer(r"(?m)^( +)([su](?:8|16|32)) ((?:temp|var)_\w+);",body):
        for typ in ("u8","s8","u16","s16","u32","s32"):
            if typ!=m[2]:
                yield body[:m.start(2)]+typ+body[m.end(2):]
    for m in re.finditer(r"(?m)^( +)((?:var|temp)_\w+) = ([\w +*()-]+);\n\1((?:var|temp)_\w+) = ([\w +*()-]+);",body):
        if m[2]==m[4] or re.search(r"\b"+m[2]+r"\b",m[5]) or re.search(r"\b"+m[4]+r"\b",m[3]):
            continue
        yield body[:m.start()]+m[1]+m[4]+" = "+m[5]+";\n"+m[1]+m[2]+" = "+m[3]+";"+body[m.end():]
    for m in re.finditer(r"\b(var_\w+|temp_\w+|arg\d+) (==|!=) (0U?)\b",body):
        op="<=" if m[2]=="==" else ">"
        yield body[:m.start()]+f"(u32) {m[1]} {op} {m[3]}"+body[m.end():]
    for m in re.finditer(r"\(u32\) (\w+) > 0U",body):
        for zero in re.finditer(r"(?m)^\s*(var_\w+) = 0;\s*$",body[:m.start()]):
            yield body[:m.start()]+f"(u32) {m[1]} > (u32) {zero[1]}"+body[m.end():]

def search(task):
    seed,structs,want,region,dest,work,tag=task
    row=seed["row"]
    addr=int(row[3],16)
    ident=f"{row[1]}_{addr:08x}_{region}_{tag}"
    filename="mw_calls_typed_"+opt_tag(seed)+ident+"_"+row[4]+".c"
    tmp=work/filename
    original=seed["body"].replace(row[-1]+"(",ident+"(",1)
    row=tuple(row[:-1]+[ident]);decls=set(seed["decls"])
    def record(body):
        one={ident:(row,body,decls,want)}
        if dict(score_batch(tmp,structs,one,row[4])).get(ident)==0:
            (dest/filename).write_text(emit(structs,one)[0])
            return row
    seen={original}
    initial={ident:(row,original,decls,want)}
    best,rank=original,dict(score_batch(tmp,structs,initial,row[4])).get(ident,1)
    initial_score=rank
    for depth in range(2):
        trials=[]
        candidates=parameter_forms(best) if tag=="parameter_types" else prototype_forms(best,decls) if tag=="narrow_args" else forms(best)
        for text in candidates:
            if text not in seen:
                seen.add(text);trials.append(text)
        last=rank
        for i in range(0,len(trials),30):
            group={}
            bodies={}
            for j,src in enumerate(trials[i:i+30]):
                key=ident+"_v"+str(j)
                bodies[key]=src
                group[key]=(row,src.replace(ident+"(",key+"(",1),decls,want)
            for key,score in score_batch(tmp,structs,group,row[4]):
                if score==0:
                    result=record(bodies[key])
                    if result:return result
                if score<rank:
                    best,rank=bodies[key],score
        if rank>=last:break
    if rank<initial_score:
        from compiler_feedback import save
        save(tag,seed,structs,best.replace(ident+"(",seed["row"][-1]+"(",1),decls,rank)

def main():
    p=argparse.ArgumentParser()
    p.add_argument("region")
    p.add_argument("--threshold",type=float,default=.22)
    p.add_argument("--jobs",type=int,default=3)
    p.add_argument("--prototypes",action="store_true")
    p.add_argument("--parameters",action="store_true")
    p.add_argument("--seed-style",nargs="+")
    args=p.parse_args()
    region=args.region
    tag="parameter_types" if args.parameters else "narrow_args" if args.prototypes else "local"
    dest=ROOT/"src"/tag/region;work=ROOT/"build"/tag/region
    dest.mkdir(exist_ok=True,parents=True);work.mkdir(exist_ok=True,parents=True)
    claimed={(r["module"],int(r["address"],16)) for r in match_rows() if r["region"]==region}
    mods={m.name:m for m in modules(region)}
    candidates={}
    for path in (ROOT/"build/refine"/region).glob("m2c*/*.json"):
        if args.seed_style and path.parent.name not in args.seed_style:continue
        data=json.loads(path.read_text())
        for seed in data["candidates"]:
            row=seed["row"];mod=mods[row[1]];a=int(row[3],16);key=mod.name,a
            if key in claimed or seed["score"]>args.threshold:continue
            if args.parameters and not SCALAR_PARAMETER.search(seed["body"].partition("{")[0]):continue
            if key not in candidates or seed["score"]<candidates[key][0]["score"]:
                want=mod.data[a-mod.base:a-mod.base+row[5]]
                candidates[key]=seed,data["structs"],want,region,dest,work,tag
    manifest=ROOT/"data/matches"/f"{tag}_{region}_matches.tsv"
    rows=[]
    if manifest.exists():
        with manifest.open() as f:rows=list(csv.reader(f,delimiter="\t"))[1:]
    tasks=sorted(candidates.values(),key=lambda v:v[0]["score"])
    with ThreadPoolExecutor(args.jobs) as pool:
        for i,result in enumerate(pool.map(search,tasks),1):
            if result:
                from sdk_matches import other_claims
                taken=other_claims(manifest.name)
                rows=[r for r in [*rows,result] if (r[0],r[1],int(r[3],16)) not in taken]
                with manifest.with_suffix(".tmp").open("w",newline="") as f:
                    w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerows(rows)
                manifest.with_suffix(".tmp").replace(manifest)
            if result or i%50==0:
                print(i,"/",len(tasks),len(rows),"functions",sum(int(r[5]) for r in rows),"bytes",flush=True)
if __name__=="__main__":
    main()
