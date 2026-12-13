"""Compile class-field and array expressions recovered from Ghidra and m2c."""
import argparse
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import csv
import json
import re
from m2c_matches import COLUMNS,compile_subset,emit
from m2c_sweep import EXTRA
from modules import ROOT,modules
from sdk_matches import other_claims
from verify import resolve_at,mw_optimization
from compiler_feedback import opt_tag
import packed_fields
import structured_fields
import indexed_members
import retail_access
import global_loads
import affine_fields
import paired_fields
import table_loops
import loop_entries
import nested_offsets
import branch_members
import pointee_arithmetic
import embedded_receivers
import object_array_types
import stack_objects
import store_expressions
import loop_counters
import aggregate_calls

INDEX=re.compile(r"\b(arg\d+|[puic]Var\d+) \+ (\w+) \* (0x[0-9a-f]+|\d+) \+ (0x[0-9a-f]+|\d+)")
VBASE=re.compile(r"(?m)^([ \t]*)(\*\([^()]+\*\)\([^\n;]*?)(\*\(int \*\)\((\w+) \+ (-0x[0-9a-f]+)\))(\)\s*=\s*)([^;\n]+);")

def variants(body):
    indexed=list(INDEX.finditer(body))
    for match in indexed:
        p,i,size,off=match.groups()
        for value in (f"(({p} + {off}) + {i} * {size})",
                      f"({i} * {size} + ({p} + {off}))",
                      f"((unsigned char (*)[{size}])({p} + {off}))[{i}]"):
            yield body[:match.start()]+value+body[match.end():]
    if len(indexed)>1:
        yield INDEX.sub(lambda m:f"(({m[1]} + {m[4]}) + {m[2]} * {m[3]})",body)
    for match in VBASE.finditer(body):
        pad,left,access,tab,off,assign,right=match.groups()
        # VTT code can reload the installed virtual table through the object.
        store=re.search(r"\*\(int \*\)(arg\d+) = "+re.escape(tab)+r";",body[:match.start()])
        if store:
            this=store[1]
            for table in (f"*(int *){this}",tab):
                for vt_type in ("int","const int","volatile int"):
                    base=f"*({vt_type} *)({table} + {off})"
                    for rhs in (right,right.replace("*(undefined4 *)","*(const unsigned *)"),right.replace("*(undefined4 *)","*(volatile unsigned *)")):
                        block=f"{{ int fieldOffset = {base}; unsigned fieldValue = {rhs}; {left}fieldOffset{assign}fieldValue; }}"
                        yield body[:match.start()]+pad+block+body[match.end():]
        for qual in ("","const ","volatile "):
            dst=f"{qual}int baseOffset = {access};"
            for statement in (dst+f"\n{pad}{left}baseOffset{assign}{right};",
                              dst+f"\n{pad}unsigned fieldValue = {right};\n{pad}{left}baseOffset{assign}fieldValue;"):
                yield body[:match.start()]+pad+"{\n"+pad+statement+"\n"+pad+"}"+body[match.end():]
        # Computing the field address before loading its initializer gives both
        # operations separate full expressions in source.
        star=left.find(")(")
        if star>=0:
            cast=left[2:star]
            ptr=left[star+2:]+access
            for typ in (cast,"volatile "+cast):
                yield body[:match.start()]+pad+"{ "+typ+" field = ("+cast+")("+ptr+"); *field = "+right+"; }"+body[match.end():]

ATOM=r"(?:\([^();\n]*\)|\b(?:target_[0-9a-f]{8}|temp_\w+|var_\w+|[ipsbc]Var\d+|arg\d+|0x[0-9a-fA-F]+|\d+)\b)"
ALG=re.compile(r"("+ATOM+r") (\+|\||\^) ("+ATOM+r")((?: \2 "+ATOM+r"){0,2})")
def arithmetic(body):
    from itertools import permutations
    for op in ALG.finditer(body):
        terms=[op[1],op[3]]+([x.strip() for x in op[4].split(op[2]) if x.strip()] if op[4] else [])
        if any(re.search(r"\+\+|--|(?<![=!<>])=(?!=)|,\s*",v) for v in terms):continue
        for order in dict.fromkeys(permutations(terms)):
            expr=(" "+op[2]+" ").join(order)
            if expr!=op[0]:yield body[:op.start()]+expr+body[op.end():]
            if len(order)==3:
                expr=order[0]+" "+op[2]+" ("+(" "+op[2]+" ").join(order[1:])+")"
                yield body[:op.start()]+expr+body[op.end():]
    lines=body.splitlines()
    def edit(i,segment):return "\n".join([*lines[:i],*segment,*lines[i+1:]])
    for i,line in enumerate(lines):
        # Keep the base and index as independent subexpressions for indexed field accesses.
        ix=re.search(r"\*\((\w+) \*\)\(\(int\)(arg\d+) \+ (\w+)(?: \* (\d+|0x[0-9a-f]+))? \+ (0x[0-9a-f]+)\)",line)
        if ix:
            typ,base,index,stride,displacement=ix.groups();scale=stride or "1"
            for expr in (f"*({typ} *)((int){base}+{displacement}+{index}*{scale})",
                         f"*({typ} *)({displacement}+((int){base}+{index}*{scale}))",
                         f"((struct Offset{i} *)((char*){base}+{index}*{scale}))->value"):
                out=[line[:ix.start()]+expr+line[ix.end():]]
                if "struct Offset" in expr:
                    out.insert(0,f"    struct Offset{i} {{ unsigned char prefix[{displacement}]; {typ} value; }};")
                yield edit(i,out)
            indent=line[:len(line)-len(line.lstrip())]
            for j in range(max(0,i-2),i+1):
                if any("{" in x or "}" in x or re.search(r"\b"+re.escape(index)+r"\s*=",x) for x in lines[j:i]):continue
                lhs=f"({typ} *)(void *)((char*){base}+{index}*{scale})"
                changed=lines.copy();changed[i]=line[:ix.start()]+f"*({typ} *)((char *)indexBase_{i}+{displacement})"+line[ix.end():]
                changed.insert(j,indent+f"{typ} *indexBase_{i} = {lhs};")
                yield "\n".join(changed)
        if i+1<len(lines):
            a=re.match(r"^(\s*)(\w+) = (0x[0-9a-fA-F]+|\d+);$",line)
            b=re.match(r"^\s*(\w+) = (arg\d+) \+ (0x[0-9a-fA-F]+|\d+);$",lines[i+1])
            if a and b and a[2]!=b[1]:
                yield "\n".join(lines[:i]+[lines[i+1],line]+lines[i+2:])
                rhs=b[2]+" + "+b[3]
                rest=lines[i+2:]
                for dummy in (rhs,"(s32)((char *)"+b[2]+" + "+b[3]+")"):
                    opts=[re.sub(r"\b"+b[1]+r"\b","("+dummy+")",r) for r in rest]
                    yield "\n".join(lines[:i]+[line]+opts)
    # The addresses for independent initialization stores can be formed before their values.
    tail=re.search(r"(?s)(?P<stores>(?:[ \t]*\*\(\w+ \*\)\((?:\(int\))?arg0 \+ 0x[\da-f]+\) = (?:0x[\da-f]+|\d+);[ \t]*\n){2,})[ \t]*return arg0;",body)
    if tail:
        stores=tail["stores"].splitlines()
        for count in range(1,min(4,len(stores))+1):
            prefix=[];suffix=[]
            for j,line in enumerate(stores[-count:]):
                m=re.search(r"\*\((\w+) \*\)\(([^)]+|.*)\) = ([^;]+);",line)
                if not m:break
                prefix.append(f"  {m[1]} *finalField{j}=({m[1]} *)({m[2]});")
                suffix.append(f"  *finalField{j}={m[3]};")
            else:
                for at in range(len(stores)-count+1):
                    text="\n".join(stores[:at]+prefix+stores[at:len(stores)-count]+suffix+["  return arg0;"])
                    yield body[:tail.start()]+text+body[tail.end():]

def recover(task):
    seed,structs,want,region,method=task
    row=tuple(seed["row"]);addr=int(row[3],16);name=row[-1];mode=row[4]
    ident=f"{row[1]}_{addr:08x}_{region}_"+method
    work=ROOT/"build/object-expressions"/region
    dest=ROOT/"src/object_expressions"/region
    work.mkdir(parents=True,exist_ok=True);dest.mkdir(parents=True,exist_ok=True)
    path=work/("mw_calls_typed_"+opt_tag(seed)+ident+"_"+mode+".c")
    flags=[mw_optimization(path.name),*EXTRA]
    generate={"fields":variants,"arithmetic":arithmetic,"packed":packed_fields.variants,"layout":structured_fields.variants,"arrays":indexed_members.variants,
              "receivers":lambda b:(v for _,v in aggregate_calls.receiver_variants(b)),
              "width":lambda b:retail_access.variants(b,want,addr,mode),
              "tables":lambda b:global_loads.variants(b,want,addr,mode),
              "relations":global_loads.relational,
              "affine":affine_fields.variants,
              "copies":paired_fields.variants,
              "entries":loop_entries.variants,
              "nested":lambda b:nested_offsets.variants(b,want,addr,mode),
              "branches":branch_members.variants,
              "pointees":pointee_arithmetic.variants,
              "embedded":embedded_receivers.variants,
              "boundedarrays":object_array_types.variants,
              "flowtables":lambda b:table_loops.variants(b,want,addr,mode),
              "stack":lambda b:stack_objects.variants(b,want,mode),
              "stores":store_expressions.variants,"loops":loop_counters.variants}[method]
    seq=list(dict.fromkeys(generate(seed["body"])))[:256]
    if not seq:return
    from refine_matches import reloc_distance
    from compiler_feedback import save
    base={name:(row,seed["body"],set(seed["decls"]),want)}
    original=compile_subset(path,structs,base,mode,flags).get(name)
    baseline=resolve_at(original,addr) if original else None
    best=reloc_distance(baseline,want,mode,addr) if baseline else 1
    best_body=None
    for k in range(0,len(seq),32):
        group={}
        for i,expr in enumerate(seq[k:k+32],k):
            symbol=ident+"_v"+str(i)
            group[symbol]=(row,expr.replace(name+"(",symbol+"(",1),set(seed["decls"]),want)
        for symbol,obj in compile_subset(path,structs,group,mode,flags).items():
            blob=resolve_at(obj,addr)
            if blob!=want:
                if blob and blob!=baseline:
                    score=reloc_distance(blob,want,mode,addr)
                    if score<best:
                        best=score;best_body=group[symbol][1].replace(symbol+"(",name+"(",1)
                continue
            old,body,decls,_=group[symbol];row=old[:-1]+(ident,)
            exact={ident:(row,body.replace(symbol+"(",ident+"(",1),decls,want)}
            compiled=compile_subset(path,structs,exact,mode,flags)
            if ident in compiled and resolve_at(compiled[ident],addr)==want:
                (dest/path.name).write_text(emit(structs,exact)[0]);return row
    if best_body:save(method,seed,structs,best_body,seed["decls"],best)

def main():
    p=argparse.ArgumentParser();p.add_argument("region");p.add_argument("--jobs",type=int,default=3)
    p.add_argument("--only",nargs="+");p.add_argument("--threshold",type=float,default=.24)
    p.add_argument("--seed-style",nargs="+",help="restrict input to these recovered source styles")
    group=p.add_mutually_exclusive_group()
    methods=("packed","layout","arrays","width","receivers","stack","stores","loops","tables","relations","affine","copies","flowtables","entries","nested","branches","pointees","embedded","boundedarrays")
    for name in ("algebra",*methods):group.add_argument("--"+name,action="store_true")
    args=p.parse_args();region=args.region
    method=next((k for k in methods if getattr(args,k)),"arithmetic" if args.algebra else "fields")
    names={"packed":"packed_fields","layout":"structured_fields","arrays":"indexed_members","width":"retail_width","receivers":"nested_receivers","stack":"stack_objects","stores":"store_expressions","loops":"loop_counters","arithmetic":"object_arithmetic","fields":"object_expressions","tables":"global_loads","relations":"relational","affine":"affine_fields","copies":"paired_fields"}
    names["flowtables"]="table_loops"
    names["entries"]="loop_entries"
    names["nested"]="nested_offsets"
    names["branches"]="branch_members"
    names["pointees"]="pointee_arithmetic"
    names["embedded"]="embedded_receivers"
    names["boundedarrays"]="bounded_arrays"
    manifest=ROOT/"data/matches"/f"{names[method]}_{region}_matches.tsv";known=other_claims("")
    rows=[]
    if manifest.exists():
        with manifest.open() as f:rows=list(csv.reader(f,delimiter="\t"))[1:]
    mods={m.name:m for m in modules(region)};candidates=defaultdict(list)
    for f in (ROOT/"build/refine"/region).glob("*/*.json"):
        if args.seed_style and f.parent.name not in args.seed_style:continue
        if args.only and not any(f.name.startswith(m+"-") for m in args.only):continue
        doc=json.loads(f.read_text())
        for seed in doc["candidates"]:
            row=seed["row"];a=int(row[3],16);key=region,row[1],a;b=seed["body"]
            if key in known or seed["score"]>args.threshold:continue
            if args.tables:applicable=global_loads.DEREF.search(b) or global_loads.SUBSCRIPT.search(b)
            elif args.relations:applicable=global_loads.PRED.search(b)
            elif args.affine:applicable=affine_fields.AFFINE.search(b) or affine_fields.CLEAR.search(b)
            elif args.flowtables:applicable=global_loads.DEREF.search(b) or global_loads.SUBSCRIPT.search(b) or table_loops.TOP.search(b)
            elif args.entries:applicable="for (;" in b and loop_entries.INITIAL.search(b)
            elif args.nested:applicable=nested_offsets.ADDRESS.search(b)
            elif args.branches:applicable="switch (" in b or ("else {" in b and ("M2C_FIELD" in b or "->field_" in b))
            elif args.pointees:applicable=pointee_arithmetic.OFFSET.search(b) or pointee_arithmetic.LOCAL.search(b)
            elif args.embedded:applicable=embedded_receivers.NESTED.search(b)
            elif args.boundedarrays:applicable=object_array_types.INDEXED.search(b)
            elif args.copies:applicable=any(p in b for p in ("M2C_FIELD(","->field_","*(undefined4 *)"))
            elif args.loops:applicable=loop_counters.LOOP.search(b)
            elif args.stores:applicable=any(p.search(b) for p in (store_expressions.END_IF,store_expressions.INDEXED_STORE,store_expressions.BIT)) or ("return arg0;" in b and store_expressions.FINAL_STORE.search(b))
            elif args.stack:applicable=re.search(r"&sp[0-9A-F]+\b|switch \(",b)
            elif args.width:applicable=retail_access.ABS.search(b)
            elif args.receivers:applicable=aggregate_calls.VCALL.search(b)
            elif args.layout:applicable=any(p.search(b) for p in (structured_fields.LOAD,structured_fields.M2C,structured_fields.ADDR))
            elif args.arrays:applicable=any(p.search(b) for p in (indexed_members.ARRAY,indexed_members.REVERSE,indexed_members.M2C))
            elif args.packed:applicable=next(packed_fields.changes(b),None)
            elif args.algebra:applicable=ALG.search(b)
            else:applicable=INDEX.search(b) or VBASE.search(b)
            if not applicable:continue
            choices=candidates[key]
            if any(b==t[0]["body"] and opt_tag(seed)==opt_tag(t[0]) for t in choices):continue
            off=a-mods[row[1]].base
            choices.append((seed,doc["structs"],mods[row[1]].data[off:off+row[5]],region,method))
    tasks=sorted(candidates.values(),key=lambda group:min(t[0]["score"] for t in group))
    def search(group):
        for task in sorted(group,key=lambda t:t[0]["score"])[:6]:
            row=recover(task)
            if row:return row
    print(len(tasks),"functions",flush=True)
    with ThreadPoolExecutor(args.jobs) as pool:
        for row in pool.map(search,tasks):
            if row and (region,row[1],int(row[3],16)) not in other_claims(manifest.name):
                rows.append(row)
                with manifest.with_suffix(".tmp").open("w",newline="") as f:
                    w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerows(rows)
                manifest.with_suffix(".tmp").replace(manifest)
                print(row[1],row[3],row[5],flush=True)
if __name__=="__main__":main()
