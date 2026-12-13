"""Recover native C++ member-pointer clears and null callback arguments."""
import argparse
import csv
import re
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor

from cpp_types import compile_cpp, cpp_types
from m2c_matches import COLUMNS, emit, prepare
from modules import ROOT, modules
from runtime_calls import HELPERS, bind_runtime
from sdk_matches import other_claims
from verify import address_functions, resolve_at

NUMBER = r"(?:0[xX][0-9a-fA-F]+|\d+)"
SLOT = re.compile(r"M2C_FIELD\((.+), [^,]+?, ("+NUMBER+r")\)")
RHS = re.compile(r"^(?P<pad>\s*)(?P<lhs>.*?) = (?:\([\w *]+\)\s*)?(?P<word>CALLBACK_LOW|CALLBACK_HIGH);$")
OWNER = "class CallbackOwner;\ntypedef void (CallbackOwner::*Callback)();"
PARAM = re.compile(r"\b(target_[a-f0-9]{8}(?:_a\d+)?)\(")

def split_args(args):
    depth = 0
    parts = []
    start = 0
    for i, c in enumerate(args):
        if c in "([":
            depth += 1
        elif c in ")]":
            depth -= 1
        elif c == "," and not depth:
            parts.append(args[start:i].strip())
            start = i+1
    parts.append(args[start:].strip())
    return parts

def null_args(line, edits):
    for m in reversed(list(PARAM.finditer(line))):
        depth = 1
        end = m.end()
        while depth and end < len(line):
            depth += (line[end]=="(") - (line[end]==")")
            end += 1
        if depth:
            continue
        args = split_args(line[m.end():end-1])
        for i, arg in enumerate(args):
            if not re.fullmatch(r"(?:\([\w *]+\)\s*)?CALLBACK_LOW", arg):
                continue
            paired = i+1<len(args) and "CALLBACK_HIGH" in args[i+1]
            nl = args[:i]+["static_cast<Callback>(0)"]+args[i+1+int(paired):]
            edits[m[1]] = (i,paired)
            line = line[:m.end()] + ", ".join(nl) + line[end-1:]
            break
    return line

def revise(cbody, decls, symbol):
    macro = re.compile(r"M2C_FIELD\(&?"+symbol+r",\s*[^;\n]*?,\s*(0|4)\)")
    marked = macro.sub(lambda m: "CALLBACK_LOW" if m[1]=="0" else "CALLBACK_HIGH", cbody)
    if marked==cbody:
        return
    ls = marked.splitlines()
    out = []
    edits = {}
    i = 0
    while i<len(ls):
        m = RHS.fullmatch(ls[i])
        n = RHS.fullmatch(ls[i+1]) if i+1<len(ls) else None
        if m and n and m["word"]=="CALLBACK_LOW" and n["word"]=="CALLBACK_HIGH":
            first, second = SLOT.fullmatch(m["lhs"]), SLOT.fullmatch(n["lhs"])
            if first and second and first[1]==second[1] and int(second[2],0)==int(first[2],0)+4:
                out.append(f"{m['pad']}M2C_FIELD({first[1]}, Callback *, {first[2]}) = 0;")
                i+=2
                continue
        out.append(null_args(ls[i],edits))
        i+=1
    result = "\n".join(out)
    if result==marked:
        return
    if "return CALLBACK_HIGH;" in result and all(re.fullmatch(r"(?:\([\w *]+\)\s*)?CALLBACK_HIGH",v.strip()) for v in re.findall(r"\breturn ([^;]+);",result)):
        result = re.sub(r"^[\w *]+?\b(?=(?:main|itcm|dtcm|ov\d+)_)", "void ", result)
        result = re.sub(r"return (?:\([\w *]+\)\s*)?CALLBACK_HIGH;","return;",result)
    # Every load of the ABI constant must be explained by a member-pointer operation.
    if "CALLBACK_LOW" in result or "CALLBACK_HIGH" in result:
        return
    revised = set()
    for d in decls:
        if symbol in d and symbol not in result:
            continue
        m = re.search(r"\b(target_[a-f0-9]{8}(?:_a\d+)?)\((.*)\);$",d)
        if m and m[1] in edits and m[2] not in ("", "..."):
            k,pair = edits[m[1]]
            types = split_args(m[2])
            if len(types)>k:
                types[k:k+1+int(pair)]=["Callback"]
                d=d[:m.start(2)]+", ".join(types)+d[m.end(2):]
        if d.startswith("extern "):
            d='extern "C" '+d[7:]
        elif m:
            d='extern "C" '+d
        revised.add(d.replace("();","(...);"))
    return result,revised

def sources(region, parts, known, styles):
    address=HELPERS["__ptmf_null"][region=="eur"]
    symbol=f"target_{address:08x}"
    modes={a:mode for key in ("main","itcm","dtcm") for _,mode,_,a in parts[key].symbols}
    candidates=defaultdict(list)
    seen=defaultdict(set)
    for style in styles:
        for path in sorted((ROOT/"build"/style/region).glob("*.c")):
            if f"{address:08x}" not in path.read_text(errors="replace"):
                continue
            module=parts.get(path.stem.partition("-")[0])
            if not module:continue
            headers,items=prepare(path,module,modes,known,region)
            for old,(row,body,ds,wanted) in items.items():
                if symbol not in body:
                    continue
                changed=revise(body,ds,symbol)
                if not changed:continue
                b,decls=changed
                region,mod,sym,at,mode,n,_=row
                a=int(at,16)
                ident=f"{mod}_{a:08x}_{region}_native_null"
                row=(region,mod,sym,at,mode,n,ident)
                body='extern "C" '+b.replace(old+"(",ident+"(",1)
                text=cpp_types(emit([*headers,OWNER],{ident:(row,body,decls,wanted)})[0])
                key=(mod,a)
                if text not in seen[key]:
                    candidates[key].append((row,text,wanted))
                    seen[key].add(text)
    return candidates

def work(task):
    options,dest,work=task
    for row,txt,wanted in options:
        region,mod,sym,at,mode,n,ident=row
        for level in ("size_","","o2p_","o2s_"):
            path=work/f"mw_calls_typed_{level}{ident}_{mode}.cpp"
            res=compile_cpp(path,txt,mode)
            if not res:continue
            obj,final=res
            fn=address_functions(obj).get(ident)
            if fn and resolve_at(bind_runtime(ident,fn),int(at,16))==wanted:
                return row,path.name,final

def publish(result,dest,manifest,rows):
    if not result:return
    row,filename,source=result
    if (row[0],row[1],int(row[3],16)) in other_claims(manifest.name):return
    (dest/filename).write_text(source)
    rows.append(row)
    with manifest.with_suffix(".tmp").open("w",newline="") as h:
        writer=csv.writer(h,delimiter="\t");writer.writerow(COLUMNS);writer.writerows(rows)
    manifest.with_suffix(".tmp").replace(manifest)

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument("region",choices=("usa","eur"))
    ap.add_argument("--jobs",type=int,default=4)
    args=ap.parse_args();reg=args.region
    parts={m.name:m for m in modules(reg)}
    manifest=ROOT/"data/matches"/f"native_null_{reg}_matches.tsv"
    rows=list(csv.reader(manifest.open(),delimiter="\t"))[1:] if manifest.is_file() else []
    styles=("m2c-stackargs","m2c-callsite","m2c","m2c-context","m2c-records","m2c-records-members","m2c-verified","m2c-arity-frames")
    candidates=sources(reg,parts,other_claims(""),styles)
    print(len(candidates),"functions with native null callbacks,",sum(map(len,candidates.values())),"source forms",flush=True)
    workdir=ROOT/"build/native-null"/reg;dest=ROOT/"src/null_callbacks"/reg
    for d in (workdir,dest):d.mkdir(parents=True,exist_ok=True)
    tasks=[(v,dest,workdir) for v in candidates.values()]
    with ThreadPoolExecutor(args.jobs) as pool:
        for i,row in enumerate(pool.map(work,tasks),1):
            publish(row,dest,manifest,rows)
            if i%25==0 or row or i==len(tasks):
                print(i,"/",len(tasks),len(rows),"exact",sum(int(r[5]) for r in rows),"bytes",flush=True)
if __name__=="__main__":main()
