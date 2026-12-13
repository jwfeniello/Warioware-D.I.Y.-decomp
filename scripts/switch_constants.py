"""Recover constant-valued switch arms from ARM branch tables and test the complete C function."""
import csv
import itertools
import json
import re
import struct
from pathlib import Path

from compiler_feedback import opt_tag
from m2c_matches import COLUMNS, emit
from modules import ROOT, modules
from refine_matches import score_batch
from sdk_matches import other_claims


def branch(word, index):
    if word >> 24 != 0xea:
        return None
    return index + 2 + ((word & 0xffffff) ^ 0x800000) - 0x800000


def immediate(word):
    shift = 2 * ((word >> 8) & 15)
    value = word & 255
    return ((value >> shift) | (value << (32 - shift))) & 0xffffffff


def tables(code):
    words = [w[0] for w in struct.iter_unpack("<I",code)]
    for i in range(1,len(words)-3):
        word = words[i]
        if word & 0xfffffff0 != 0x908ff100:
            continue
        cmp = words[i-1]
        if cmp & 0xfff0f000 != 0xe3500000 or ((cmp>>16)&15) != (word&15):
            continue
        total = immediate(cmp) + 1
        if not 3 <= total <= 64 or i + 2 + total > len(words):
            continue
        end = branch(words[i+1],i+1)
        if end is None or not 0<=end<len(words):continue
        values = []
        registers=set()
        for j in range(total):
            k = i+2+j
            dest = branch(words[k],k)
            if dest == end:
                values.append(None)
            elif dest is not None and 0<=dest<len(words)-1:
                op = words[dest]
                if op & 0xffff0000 != 0xe3a00000:break
                if dest+1!=end and branch(words[dest+1],dest+1)!=end:break
                registers.add((op>>12)&15); values.append(immediate(op))
            else:break
        if len(values)==total and len(registers)==1 and sum(x is not None for x in values)>=2:
            yield values


CASE = re.compile(r"(?m)^[ \t]*(?:case\s+(0[xX][0-9a-fA-F]+|\d+)|(default))\s*:\s*")
ASSIGN = re.compile(r"^\s*(\w+)\s*=\s*(0[xX][0-9a-fA-F]+|\d+)[UuLl]*\s*;\s*break\s*;\s*$")


def candidates(body, tables):
    for head in re.finditer(r"\bswitch\s*\([^\n]*\)\s*\{",body):
        start=head.end();depth=1
        for end in range(start,len(body)):
            depth+=(body[end]=='{')-(body[end]=='}')
            if not depth:break
        block=body[start:end]
        if "switch" in block:continue
        cases=list(CASE.finditer(block))
        pairs=[];values={}
        for i,m in enumerate(cases):
            label=None if m[2] else int(m[1],0)
            text=block[m.end():cases[i+1].start() if i+1<len(cases) else len(block)].strip()
            if label is None and text not in ("","break;"):break
            a=ASSIGN.fullmatch(text)
            if not a and label is not None and text not in ("","break;"):break
            pairs.append((label,text))
            if a:values[label]=(a[1],int(a[2],0))
        else:
            if not values:continue
            variables={v[0] for v in values.values()}
            if len(variables)!=1:continue
            var=next(iter(variables))
            for grid in tables:
                possible={0,min(values)}
                for offset in possible:
                    shared=sum(values.get(i+offset)==(var,v) for i,v in enumerate(grid) if v is not None)
                    if shared<2:continue
                    old={k:val for k,val in pairs}
                    corrected={}
                    for i,v in enumerate(grid):
                        k=i+offset
                        corrected[k]=f"{var} = {v:#x};\n          break;" if v is not None else "break;"
                    combined=[(k,corrected.get(k,val)) for k,val in pairs if k is not None]
                    missing=[(k,v) for k,v in corrected.items() if k not in old]
                    for pos,default in itertools.product(range(len(combined)+1),(True,False)):
                        revised=combined[:pos]+missing+combined[pos:]
                        lines=[f"        case {k}:\n          {v}" for k,v in revised]
                        if default:lines.append("        default: break;")
                        yield body[:start]+"\n"+"\n".join(lines)+"\n      "+body[end:]


def main():
    entries={}
    for path in [ROOT/"build/closest-current.json",*sorted((ROOT/"build").glob("ast-grid-*.json"))]:
        for s in json.loads(path.read_text()):
            k=s["mod"],s["addr"]
            if k not in entries or s["score"]<entries[k]["score"]:entries[k]=s
    known=other_claims("");mods={m.name:m for m in modules("usa")};count=matched=0
    tmp=ROOT/"build/switch-constants";tmp.mkdir(exist_ok=True)
    dest=ROOT/"src/switch_constants/usa";dest.mkdir(parents=True,exist_ok=True)
    for (mod,addr),entry in entries.items():
        a=int(addr,16);m=mods[mod]
        if ("usa",mod,a) in known or entry["size"]%4:continue
        want=m.data[a-m.base:a-m.base+entry["size"]];grid=list(tables(want))
        if not grid:continue
        doc=json.loads((ROOT/entry["file"]).read_text());seed=next(c for c in doc["candidates"] if c["row"][3]==addr)
        row=seed["row"];group=list(dict.fromkeys(candidates(seed["body"],grid)))
        if not group or row[4]!='arm':continue
        ident=f"{mod}_{a:08x}_usa_switch_constants";record=row[:-1]+[ident]
        path=tmp/f"mw_calls_typed_{opt_tag(seed)}{ident}_arm.c"
        found=False
        for i in range(0,len(group),24):
            items={}
            for j,source in enumerate(group[i:i+24]):
                key=ident+"_v"+str(j);items[key]=(record,source.replace(row[-1]+"(",key+"(",1),seed["decls"],want)
            count+=len(items)
            for key,score in score_batch(path,doc["structs"],items,"arm"):
                if score:continue
                item={ident:(record,items[key][1].replace(key+"(",ident+"(",1),seed["decls"],want)}
                if list(score_batch(path,doc["structs"],item,"arm")) != [(ident,0)]:continue
                if ("usa",mod,a) in other_claims(""):break
                (dest/path.name).write_text(emit(doc["structs"],item)[0])
                manifest=ROOT/"data/matches"/"switch_constants_usa_matches.tsv";new=not manifest.exists()
                with manifest.open("a",newline="") as stream:
                    w=csv.writer(stream,delimiter="\t",lineterminator="\n")
                    if new:w.writerow(COLUMNS)
                    w.writerow(record)
                print("match",mod,hex(a),len(want),flush=True);matched+=1;found=True;break
            if found:break
    print(count,"trials,",matched,"matches",flush=True)


if __name__=="__main__":main()
