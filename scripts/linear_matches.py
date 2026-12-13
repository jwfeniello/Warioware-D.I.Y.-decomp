"""Compile and compare C reconstructed from straight-line game routines."""
import argparse
import csv
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import re
from linear_gameplay import BLOCKS,generate
from modules import ROOT,modules
from m2c_matches import COLUMNS,compile_subset,emit
from m2c_sweep import EXTRA
from sdk_matches import other_claims,references
from verify import resolve_at
from compiler_feedback import save
from refine_matches import reloc_distance


def inline_reads(body):
    lines=body.splitlines()
    for i in range(len(lines)-1,0,-1):
        match=re.fullmatch(r"    [\w *]+ (value\d+) = (.+);",lines[i])
        if not match or "volatile" in match[2]:continue
        name=re.compile(r"\b"+match[1]+r"\b")
        uses=[(j,len(name.findall(line))) for j,line in enumerate(lines[i+1:],i+1) if name.search(line)]
        if len(uses)!=1 or uses[0][1]!=1:continue
        j=uses[0][0]
        if any(s and not re.match(r"    [\w *]+ value\d+ = ",s) for s in lines[i+1:j]):continue
        lines[j]=name.sub("("+match[2]+")",lines[j]);lines[i]=""
    return "\n".join(line for line in lines if line)


def prototypes(region,module):
    source="main" if module in ("itcm","dtcm") else module
    for folder in ("ghidra-dwarf","ghidra-stack","ghidra"):
        path=ROOT/"build"/folder/region/(source+".tsv")
        if not path.is_file():continue
        result={}
        for line in path.read_text().splitlines():
            at,_,_,_,_,ret,params=line.split("\t")
            if ret:result[int(at,16)]=(ret,params.split(","))
        return result
    return {}


def main():
    parser=argparse.ArgumentParser();parser.add_argument("region");parser.add_argument("--jobs",type=int,default=2)
    parser.add_argument("--blocks",action="store_true")
    parser.add_argument("--locals",action="store_true")
    parser.add_argument("--guards",action="store_true")
    parser.add_argument("--expressions",action="store_true",help="recover guard expressions and inline single-use loads")
    parser.add_argument("--loops",action="store_true",help="recover counted loops with loop-carried C values")
    parser.add_argument("--exits",action="store_true",help="recover shared return paths that cross nested branches")
    parser.add_argument("--compound",action="store_true",help="recover short-circuit conditions from predicated comparisons")
    opts=parser.parse_args();reg=opts.region
    stage="linear_compound" if opts.compound else "linear_exits" if opts.exits else "linear_loops" if opts.loops else "linear_expressions" if opts.expressions else "linear_guards" if opts.guards else "linear_locals" if opts.locals else "linear_blocks" if opts.blocks else "linear"
    mf=ROOT/"data/matches"/(("linear_gameplay" if stage=="linear" else stage)+f"_{reg}_matches.tsv");known=other_claims("")
    rows=list(csv.reader(mf.open(),delimiter="\t"))[1:] if mf.exists() else []
    work=ROOT/"build/linear-gameplay"/reg;out=ROOT/"src/linear_gameplay"/reg
    for p in (work,out):p.mkdir(parents=True,exist_ok=True)
    todo=[]
    for part in modules(reg):
        protos=prototypes(reg,part.name);refs=references(reg,part.name)
        for sym,mode,n,addr in part.symbols:
            if mode!="arm" or n<16 or (reg,part.name,addr) in known:continue
            ident=f"{part.name}_{addr:08x}_{reg}_{stage}"
            blob=part.data[addr-part.base:addr-part.base+n];choices=[]
            if opts.locals:
                from linear_stack import frame_layout
                layout,incoming=frame_layout(blob,addr,False)
                if not layout and not incoming:continue
            for typed in (True,False):
                for returns in (True,False):
                    from itertools import product
                    for aggregate,objects in product((True,False) if opts.blocks or opts.locals else (False,), (False,True) if opts.locals else (None,)):
                        guards=opts.guards or opts.expressions or opts.loops or opts.exits or opts.compound
                        candidate=generate(blob,addr,refs,protos,ident,typed,returns,aggregate,objects,guards,opts.loops,opts.exits,opts.compound)
                        if not candidate:continue
                        b,ds=candidate
                        if opts.blocks and "GameWords" not in b and "64 result" not in b and " * " not in b:continue
                        if opts.expressions or opts.loops or opts.exits or opts.compound:
                            from guarded_forms import variants
                            alternatives=variants(b) if opts.expressions else (b,*variants(b))
                        else:alternatives=(b,inline_reads(b))
                        for text in alternatives:
                            if (text,ds) not in choices:choices.append((text,ds))
            if choices:todo.append(((reg,part.name,sym,hex(addr),mode,n,ident),blob,choices))
    print(len(todo),"linear functions,",sum(t[0][5] for t in todo),"bytes",flush=True)
    def recover(task):
        row,blob,choices=task;a=int(row[3],16);ident=row[-1]
        buckets=defaultdict(list)
        for b,d in choices:buckets[frozenset(d)].append(b)
        for compact in (False,True):
            path=work/("mw_calls_typed_"+("size_" if compact else "")+ident+"_arm.c")
            flags=["-O4,s" if compact else "-O4,p",*EXTRA]
            for d,bodies in buckets.items():
                for start in range(0,len(bodies),12):
                    group={};original={}
                    for i,b in enumerate(bodies[start:start+12]):
                        name=f"{ident}_v{i}";original[name]=b
                        group[name]=(row,b.replace(ident+"(",name+"(",1),d,blob)
                    text=" ".join([*original.values(),*d])
                    headers=[decl for n,decl in BLOCKS.items() if re.search(r"\bGameWords"+str(n)+r"\b",text)]
                    for name,obj in compile_subset(path,headers,group,"arm",flags).items():
                        data=resolve_at(obj,a);b=original[name]
                        if data==blob:
                            one={ident:(row,b,d,blob)}
                            obj=compile_subset(path,headers,one,"arm",flags).get(ident)
                            if obj and resolve_at(obj,a)==blob:
                                (out/path.name).write_text(emit(headers,one)[0]);return row
                        elif data:
                            score=reloc_distance(data,blob,"arm",a)
                            if score<.4:save(stage,{"row":row,"compact":compact},headers,b,d,score)
    with ThreadPoolExecutor(opts.jobs) as pool:
        for row in pool.map(recover,sorted(todo,key=lambda t:-t[0][5])):
            if row and (reg,row[1],int(row[3],16)) not in other_claims(mf.name):
                rows.append(row)
                with mf.with_suffix(".tmp").open("w",newline="") as f:
                    w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerows(rows)
                mf.with_suffix(".tmp").replace(mf);print(row[1],row[3],row[5],flush=True)
if __name__=="__main__":main()

