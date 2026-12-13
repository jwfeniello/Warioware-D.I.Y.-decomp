"""Use the compiler's DWARF source lines to refine C at the remaining instruction differences."""
import argparse
from bisect import bisect_right
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import csv
from difflib import SequenceMatcher
from io import BytesIO
import json
import re
import sys
from elftools.elf.elffile import ELFFile
from modules import ROOT,modules
from m2c_matches import COLUMNS,compile_subset,emit
from m2c_sweep import EXTRA
from compiler_feedback import opt_tag
from verify import mw_optimization
from verify import match_rows,resolve_at
from sdk_matches import other_claims
from word_objects import call_args

def source_lines(path,name):
    with path.open("rb") as stream:
        elf=ELFFile(stream)
        symbols=elf.get_section_by_name(".symtab")
        dwarf=elf.get_dwarf_info(relocate_dwarf_sections=False)
        cu=next(dwarf.iter_CUs())
        for rel in elf.iter_sections():
            if rel.name!=".rel.debug_line":
                continue
            if not any(symbols.get_symbol(r["r_info_sym"]).name==name for r in rel.iter_relocations()):
                continue
            section=elf.get_section(rel["sh_info"])
            # MWCC emits a separate .debug_line for each function. The final section can be empty.
            dwarf.debug_line_sec=dwarf.debug_line_sec._replace(stream=BytesIO(section.data()),size=section.data_size)
            program=dwarf._parse_line_program_at_offset(0,cu.structs)
            return [(e.state.address,e.state.line) for e in program.get_entries() if e.state and not e.state.end_sequence]
    return []

def mismatch_lines(compiled,original,mode,mapping,source_start,semantic_address=None):
    width=4 if mode=="arm" else 2
    lhs=[compiled[i:i+width] for i in range(0,len(compiled),width)]
    rhs=[original[i:i+width] for i in range(0,len(original),width)]
    tie=0
    if semantic_address is not None and mode=="arm" and len(compiled)%4==0 and len(original)%4==0:
        from refine_matches import arm_tokens
        left,right=arm_tokens(compiled,semantic_address),arm_tokens(original,semantic_address)
        if left!=right:
            tie=min(2047,sum(a!=b for a,b in zip(lhs,rhs))+abs(len(lhs)-len(rhs)))
            lhs,rhs=left,right
    lines=set()
    score=0
    for op,i,j,k,l in SequenceMatcher(None,lhs,rhs,autojunk=False).get_opcodes():
        if op=="equal":continue
        score+=max(j-i,l-k)
        for offset in range(max(0,i-1),min(len(lhs),j+1)):
            idx=bisect_right(mapping,(offset*width,sys.maxsize))-1
            if idx>=0:lines.add(mapping[idx][1]-source_start)
    if semantic_address is not None:
        score=score*2048+tie if tie else min(2047,score)
    return score,lines

LVAR=re.compile(r"\b(?:arg\d+(?:_\d+)?|temp_\w+|var_\w+|sp[0-9A-F]+|[a-z]+(?:Var\d+|Stack_[a-f0-9]+))\b")
CTYPE=r"(?:void|[us]\d+|f\d+|M2C_UNK\d*|int|uint|short|ushort|char|byte|longlong|ulonglong|undefined[1248]?)"
ASSIGN=re.compile(r"^( *)([A-Za-z_]\w*) = (.+);$")
CALL=re.compile(r"\b(target_[a-f0-9]{8}(?:_a\d+)?(?:_pair)?)\(")

def local_edits(body,hot):
    lines=body.splitlines()
    types={}
    for line in lines:
        for m in re.finditer(r"\b("+CTYPE+r"\s*\**)\s*("+LVAR.pattern+r")(?=[,);])",line):
            types[m[2]]=m[1].strip()
    near=sorted({j for i in hot for j in range(max(1,i-1),min(i+2,len(lines)-1))})
    for default in re.finditer(r"(?m)^( +)default:\s*\n( +)(?:goto \w+|return|break);",body):
        for action in ("break","return"):
            yield body[:default.start()]+default[1]+"default:\n"+default[2]+action+";"+body[default.end():]
    # The original compiler lays out the true arm first for some early exits.
    # Swap complete blocks and invert their predicate to preserve semantics.
    for branch in re.finditer(r"(?m)^([ \t]*)if \(([^\n]*)\) \{\s*$",body):
        pad,predicate=branch.groups()
        middle=re.search(r"(?m)^"+re.escape(pad)+r"\}(?:[ \t]+|\n"+re.escape(pad)+r")else \{[ \t]*$",body[branch.end():])
        if not middle:continue
        a,b=branch.end()+middle.start(),branch.end()+middle.end()
        if re.search(r"(?m)^"+re.escape(pad)+r"\}",body[branch.end():a]):continue
        last=re.search(r"(?m)^"+re.escape(pad)+r"\}[ \t]*$",body[b:])
        if not last:continue
        end=b+last.start()
        if not any(body.count("\n",0,branch.start())<=h<=body.count("\n",0,end) for h in hot):continue
        yield body[:branch.start()]+pad+"if (!("+predicate+")) {"+body[b:end]+body[a:b]+body[branch.end():a]+body[end:]
    used=set()
    for j in near:
        line=lines[j]
        if not line.strip() or line.rstrip().endswith(":"):continue
        used.update(LVAR.findall(line))
        pad=line[:len(line)-len(line.lstrip())]
        def edited(replacement):return "\n".join(lines[:j]+[replacement]+lines[j+1:])
        # A zero test conceals whether the original loaded a signed or an
        # unsigned byte. Let the original load instruction decide.
        for m in re.finditer(r"\b(?:unsigned char|signed char|char|byte|s8|u8|short|ushort|s16|u16)\b",line):
            alternate={"unsigned char":"s8","signed char":"u8","char":"u8","byte":"s8","s8":"u8","u8":"s8",
                       "short":"u16","ushort":"s16","s16":"u16","u16":"s16"}[m[0]]
            yield edited(line[:m.start()]+alternate+line[m.end():])
        for m in re.finditer(r"(?<!&)&\s*(0x[0-9a-fA-F]+|\d+)\b",line):
            mask=int(m[1],0)
            for width in (8,16):
                complement=((1<<width)-1)^mask
                if 0<complement<=255:
                    yield edited(line[:m.start(1)]+f"~0x{complement:x}u"+line[m.end(1):])
        # Make a call operand visible to the scheduler as a named C local.
        for call in CALL.finditer(line):
            args,end=call_args(line,call.end())
            for k,arg in enumerate(args):
                if not arg or re.search(r"(?<![=!<>])=(?!=)|\+\+|--|\btarget_[0-9a-f]{8}\(",arg):continue
                cast=re.match(r"^\(([\w ]+(?:\s*\*)?)\)",arg)
                inferred=types.get(arg) or (cast[1] if cast else "void *" if arg.startswith("&") else "s32")
                for typ in dict.fromkeys((inferred,"u32")):
                    var=f"call_value_{j}_{k}"
                    arguments=args.copy();arguments[k]=var
                    code=line[:call.end()]+", ".join(arguments)+line[end-1:]
                    yield edited(f"{pad}{typ} {var} = ({typ})({arg});\n"+code)
                    if not re.search(r"\*\s*\(|\bM2C_|\+\+|--",arg):
                        for earlier in range(j-1,max(-1,j-4),-1):
                            prev=lines[earlier]
                            if not prev.startswith(pad) or re.search(r"[{}]|:\s*$|\b(?:return|goto|break)\b",prev):break
                            writes=re.match(r"\s*(\w+)\s*(?:[+*/%-]?=|\+\+|--)",prev)
                            if writes and re.search(r"\b"+writes[1]+r"\b",arg):break
                            yield "\n".join(lines[:earlier]+[f"{pad}{typ} {var} = ({typ})({arg});"]+lines[earlier:j]+[code]+lines[j+1:])
        # Preserve a distinct C expression for fields read, updated and written.
        for m in re.finditer(r"M2C_FIELD\(([^()\n]+?), ([su]\d+) \*, (0x[\da-fA-F]+|\d+)\)",line):
            if re.match(r"\s*=(?!=)",line[m.end():]):continue
            var=f"field_value_{j}"
            yield edited(f"{pad}{m[2]} {var} = {m[0]};\n"+line[:m.start()]+var+line[m.end():])
            for typ in ("s"+m[2][1:],"u"+m[2][1:]):
                if typ!=m[2]:yield edited(line[:m.start(2)]+typ+line[m.end(2):])
        # Materialize a constant store value before another independent operation.
        m=re.match(r"^( *)(M2C_FIELD\(.*?, ([su]\d+) \*, .*?\)) = (0x[\da-fA-F]+|\d+);$",line)
        if m:
            var=f"stored_value_{j}"
            for k in range(j,max(-1,j-5),-1):
                if k<j and (not lines[k].startswith(pad) or re.search(r"[{}]|:\s*$|\b(?:goto|return|break)\b",lines[k])):break
                before=lines[:k]+[f"{pad}{m[3]} {var} = {m[4]};"]+lines[k:j]
                yield "\n".join(before+[f"{pad}{m[2]} = {var};"]+lines[j+1:])
        # Inline a single-use local or move a pure calculation across independent assignments.
        a=ASSIGN.fullmatch(line)
        if a and re.fullmatch(r"[\w\s()+*/%&|^~<>-]+",a[3]) and not re.search(r"\b\w+\(|M2C_FIELD|\+\+|--",a[3]):
            expr=re.compile(r"\b"+a[2]+r"\b")
            reads=set(LVAR.findall(a[3]))
            for k in range(j+1,min(j+5,len(lines))):
                candidate=lines[k]
                if not candidate.startswith(pad) or re.search(r"[{}]|:\s*$",candidate):break
                b=ASSIGN.fullmatch(candidate)
                if expr.search(candidate):
                    if not b or b[2]!=a[2]:
                        if not any(expr.search(x) for x in lines[k+1:]):
                            yield "\n".join(lines[:j]+lines[j+1:k]+[expr.sub("("+a[3]+")",candidate)]+lines[k+1:])
                    break
                if not b or b[2] in reads:break
                yield "\n".join(lines[:j]+lines[j+1:k+1]+[line]+lines[k+1:])
    # The allocator breaks ties partly by declaration order. Keep other locals in their original order.
    declarations=[j for j,line in enumerate(lines) if re.fullmatch(r" +"+CTYPE+r"\s*\**\s*\w+;",line)]
    for j in declarations:
        if not used.intersection(LVAR.findall(lines[j])):continue
        for k in declarations:
            if k!=j and all(i in declarations for i in range(min(k,j),max(k,j)+1)):
                changed=lines.copy();v=changed.pop(j);changed.insert(k,v)
                yield "\n".join(changed)

def recover(task):
    seed,structs,wanted,region,dest,work,budget,semantic=task
    row=tuple(seed["row"]);name=row[-1];addr=int(row[3],16);mode=row[4]
    ident=f"{row[1]}_{addr:08x}_{region}_"+("semantic_lines" if semantic else "lines")
    path=work/("mw_calls_typed_"+opt_tag(seed)+ident+"_"+mode+".c")
    flags=[mw_optimization(path.name),*EXTRA]
    body=seed["body"].replace(name+"(",ident+"(",1)
    row=row[:-1]+(ident,);decls=set(seed["decls"]);seen={body}
    from compiler_feedback import save
    from refine_matches import reloc_distance
    best_distance=None
    for attempt in range(3):
        items={ident:(row,body,decls,wanted)}
        debug=compile_subset(path,structs,items,mode,["-g",*flags])
        if ident not in debug:return
        data=resolve_at(debug[ident],addr)
        if data is None:return
        if best_distance is None:best_distance=reloc_distance(data,wanted,mode,addr)
        if data==wanted:
            exact=compile_subset(path,structs,items,mode,flags)
            if ident in exact and resolve_at(exact[ident],addr)==wanted:
                (dest/path.name).write_text(emit(structs,items)[0])
                return row
            return
        mapping=source_lines(path.with_suffix(".o"),ident)
        if not mapping:return
        score,hot=mismatch_lines(data,wanted,mode,mapping,emit(structs,items)[1][0][0],addr if semantic else None)
        # Mutations from the general permuter are tried only close to the first mismatches.
        from permute import Source,mutations
        src=Source(body,ident)
        def options():
            if semantic:
                from pointee_arithmetic import variants
                for j in sorted(hot):
                    lines=body.splitlines()
                    if 0<j<len(lines)-1:
                        for changed in variants(lines[j]):
                            yield "\n".join([*lines[:j],changed,*lines[j+1:]])
            yield from local_edits(body,hot)
            for m in sorted(mutations(src),key=lambda m:min((abs(m.line-1-h) for h in hot),default=999)):
                if not any(abs(m.line-1-h)<=2 for h in hot):break
                revised=m.apply(src)
                if revised:yield revised.text
        candidates=[]
        for candidate in options():
            if candidate not in seen:
                candidates.append(candidate);seen.add(candidate)
                if len(candidates)>=budget:break
        best=body
        best_code=None
        for pos in range(0,len(candidates),24):
            group={}
            for k,source in enumerate(candidates[pos:pos+24],pos):
                label=ident+"_try"+str(k)
                group[label]=(row,source.replace(ident+"(",label+"(",1),decls,wanted)
            for label,obj in compile_subset(path,structs,group,mode,flags).items():
                code=resolve_at(obj,addr)
                if code==wanted:
                    accepted=group[label][1].replace(label+"(",ident+"(",1)
                    items[ident]=(row,accepted,decls,wanted)
                    exact=compile_subset(path,structs,items,mode,flags)
                    if ident in exact and resolve_at(exact[ident],addr)==wanted:
                        (dest/path.name).write_text(emit(structs,items)[0])
                        return row
                if code is not None:
                    value,_=mismatch_lines(code,wanted,mode,[],0,addr if semantic else None)
                    if value<score:
                        score=value;best=group[label][1].replace(label+"(",ident+"(",1)
                        best_code=code
        if best==body:return
        if best_code is not None:
            distance=reloc_distance(best_code,wanted,mode,addr)
            if distance<best_distance:
                save("lines",seed,structs,best.replace(ident+"(",name+"(",1),decls,distance)
                best_distance=distance
        body=best

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument("region",choices=("usa","eur"));parser.add_argument("--threshold",type=float,default=.18)
    parser.add_argument("--budget",type=int,default=100);parser.add_argument("--jobs",type=int,default=4)
    parser.add_argument("--style",default="m2c*",help="candidate directory glob")
    parser.add_argument("--limit",type=int,help="test the closest candidates first")
    parser.add_argument("--semantic",action="store_true",help="localize differences after normalizing branch and literal addresses")
    args=parser.parse_args()
    region=args.region;dest=ROOT/"src/line_matches"/region;work=ROOT/"build/line_matches"/region
    dest.mkdir(parents=True,exist_ok=True);work.mkdir(parents=True,exist_ok=True)
    sys.path.insert(0,str(ROOT/"tools/aletheia/tools"))
    claimed={(r["module"],int(r["address"],16)) for r in match_rows() if r["region"]==region}
    parts={m.name:m for m in modules(region)};best={}
    for path in (ROOT/"build/refine"/region).glob(args.style+"/*.json"):
        data=json.loads(path.read_text())
        for seed in data["candidates"]:
            row=seed["row"];key=row[1],int(row[3],16)
            if key in claimed or seed["score"]>args.threshold:continue
            if key not in best or seed["score"]<best[key][0]["score"]:
                mod=parts[row[1]];off=key[1]-mod.base
                best[key]=seed,data["structs"],mod.data[off:off+row[5]],region,dest,work,args.budget,args.semantic
    tasks=sorted(best.values(),key=lambda t:(t[0]["score"],-t[0]["row"][5]))
    if args.limit is not None:tasks=tasks[:args.limit]
    manifest=ROOT/"data/matches"/(("semantic_lines" if args.semantic else "line")+f"_{region}_matches.tsv")
    rows=[]
    if manifest.is_file():
        with manifest.open() as file:rows=list(csv.reader(file,delimiter="\t"))[1:]
    print(len(tasks),"candidates",flush=True)
    with ThreadPoolExecutor(args.jobs) as pool:
        for i,row in enumerate(pool.map(recover,tasks),1):
            if row:
                known=other_claims(manifest.name)
                rows=[r for r in [*rows,row] if (r[0],r[1],int(r[3],16)) not in known]
                with manifest.with_suffix(".tmp").open("w",newline="") as file:
                    w=csv.writer(file,delimiter="\t");w.writerow(COLUMNS);w.writerows(rows)
                manifest.with_suffix(".tmp").replace(manifest)
            if row or i%25==0:
                print(i,"/",len(tasks),len(rows),"matches",sum(int(r[5]) for r in rows),"bytes",flush=True)
if __name__=="__main__":
    main()
