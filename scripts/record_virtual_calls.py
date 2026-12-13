"""Recover virtual calls on embedded objects in typed decompiler output."""
import csv
import json
import os
import re
from pathlib import Path
from cache_align import Levenshtein
from compiled_candidates import extracts, recipe
from cpp_types import cpp_types, compile_cpp
from modules import ROOT, modules
from refine_matches import arm_tokens
from runtime_calls import bind_runtime
from sdk_matches import other_claims
from verify import address_functions, resolve_at

from word_objects import call_args
dispatch=re.compile(r"\(\((?:M2C_UNK|s32|u32|void|int) \(\*\)\([^()]*\)\) (\w+)->field_([0-9a-f]+)->field_([0-9a-f]+)\)\(")
def nested_calls(body):
    from virtual_dispatch import m2c_calls
    if "M2C_FIELD(" not in body or "(**)" not in body:return
    return m2c_calls(body,"implicit")

def convert(head,body,shift):
    tables={}
    for m in reversed(list(dispatch.finditer(body))):
        parent=m[1];offset,slot=(int(x,16) for x in m.groups()[1:]);index=slot//4-shift
        if index<0 or slot%4 or index>160:continue
        args,end=call_args(body,m.end())
        if args==[""]:args=[]
        if args and re.search(r"\b"+parent+r"\b",args[0]):
            expr=re.sub(r"\((?:(?:struct\s+\w+)|(?:void|u8|s32|int))\s*\*\)", "",args[0])
            fields=re.findall(r"padding_([0-9a-f]+)|\b(0x[0-9a-fA-F]+|[0-9]+)\b",expr)
            if sum(int(x,16) if x else int(y,0) for x,y in fields)==offset:args=args[1:]
        kind="CallTable"+str(index)
        tables[kind]="struct "+kind+" { "+" ".join(f"virtual int method{i}();" for i in range(index)) +f" virtual int method{index}(...); "+"};"
        call=f"(({kind} *)((u8 *){parent} + {hex(offset)}))->method{index}("+", ".join(args)+")"
        body=body[:m.start()]+call+body[end:]
    nested=nested_calls(body)
    if nested:
        body,types=nested
        tables.update({str(i):value for i,value in enumerate(types)})
    if not nested and not tables and "(**" in body:
        from virtual_dispatch import calls
        converted=calls(body,"explicit")
        if converted:
            body,types=converted
            tables.update({str(i):value for i,value in enumerate(types)})
    if not tables:return
    head=re.sub(r"(?m)^typedef (?:_Bool|int) bool;\s*","",head)
    head=head.replace("#define true 1","").replace("#define false 0","")
    return cpp_types(head+"\n"+"\n".join(tables.values())+'\nextern "C" '+body)

def candidates(known,seeds):
    if seeds:
        from m2c_matches import emit
        from compiler_feedback import opt_tag
        for file in (ROOT/"build/refine/usa").rglob("*.json"):
            raw=file.read_text()
            if ("->field_" not in raw or "(*)" not in raw) and "(**)" not in raw:continue
            unit=json.loads(raw)
            for item in unit["candidates"]:
                row=item["row"];mod=row[1];a=int(row[3],16);name=row[-1];b=item["body"]
                if row[4]!="arm" or ("usa",mod,a) in known or not (dispatch.search(b) or "(**)" in b):continue
                src=emit(unit["structs"],{name:(row,b,item["decls"],b"")})[0]
                yield mod,a,row[5],name,src[:src.rindex(b)],b,"typed_"+opt_tag(item)
        return
    files=["usa-large-instruction-shapes","usa-medium-instruction-shapes","usa-small-instruction-shapes","usa-medium-wide-aligned","compiled-aligned-usa"]
    jobs=[item for file in files if (ROOT/"build"/(file+".json")).exists() for item in json.loads((ROOT/"build"/(file+".json")).read_text())]
    jobs.sort(key=lambda item:(item["diffs"],-item["size"]))
    for e in jobs:
        mod,a=e["mod"],e["addr"]
        if ("usa",mod,a) in known:continue
        f=ROOT/e["file"];donor=extracts(f.with_suffix(".c"),e["name"])
        if donor:yield mod,a,e["size"],e["name"],*donor,recipe(f.stem)

def run(seeds):
    parts={m.name:m for m in modules("usa")};known=other_claims("");seen=set()
    out=ROOT/"build"/("record-virtual-seeds" if seeds else "record-virtual-calls")/str(os.getpid());out.mkdir(parents=True,exist_ok=True)
    for mod,a,size,old,h,b,opts in candidates(known,seeds):
        key=("usa",mod,a);m=parts[mod]
        name=f"{mod}_{a:08x}_usa_embedded_dispatch"
        b=b.replace(old+"(",name+"(",1)
        if (not dispatch.search(b) and "(**" not in b and not nested_calls(b)) or (opts,b,h) in seen:continue
        seen.add((opts,b,h))
        wanted=m.data[a-m.base:a-m.base+size]
        from byte_displacements import byte_address_forms
        choices=[b]+[revised for _,revised in byte_address_forms(h,b)]
        for shift,variant in [(0,v) for v in dict.fromkeys(choices)]+[(2,b),(1,b)]:

            src=convert(h,variant,shift)
            if not src:continue
            path=out/f"mw_calls_{opts}{name}_arm.cpp";built=compile_cpp(path,src,"arm")
            if not built:continue
            obj=address_functions(built[0]).get(name)
            raw=resolve_at(bind_runtime(name,obj),a) if obj else None
            if raw is None:continue
            score=Levenshtein.distance(list(arm_tokens(raw,a)),list(arm_tokens(wanted,a)))
            if score<=12:print(mod,hex(a),score,flush=True)
            if raw!=wanted:continue
            if key not in other_claims(""):
                (ROOT/"src/guided_codegen/usa"/path.name).write_text(built[1])
                sym=next(s[0] for s in m.symbols if s[3]==a)
                with (ROOT/"data/matches"/"guided_codegen_usa_matches.tsv").open("a",newline="") as f:
                    csv.writer(f,delimiter="\t",lineterminator="\n").writerow(("usa",mod,sym,hex(a),"arm",len(raw),name))
                print("match",mod,hex(a),len(raw),flush=True)
            known.add(key);break
if __name__=="__main__":
    import sys
    run("--seeds" in sys.argv)
