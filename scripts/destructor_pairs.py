"""Recover class destructor variants using shared virtual table slots and direct calls."""
import csv
import json
import re
from collections import defaultdict
from pathlib import Path
from modules import ROOT,modules
from sdk_matches import COLUMNS,other_claims,references
from verify import address_functions,compile_c,resolve_at
from runtime_calls import bind_runtime

SOURCED=re.compile(r'(?m)^(?:extern "C"\s+)?(?:[\w\t *]+\s+|\w+\s*\*+)\b((?:main|itcm|dtcm|ov\d+)_\w+)\([^;{}\n]*\)\s*\{')
def read_donor(row):
    entry=row["source"].split("#L")
    if len(entry)!=2:return
    path=ROOT/entry[0]
    if path.suffix not in (".c",".cpp") or not path.name.startswith("mw_"):return
    text=path.read_text();matches=list(SOURCED.finditer(text))
    pos=len("".join(text.splitlines(True)[:int(entry[1])-1]))
    chosen=next((m for m in matches if m.start()<=pos<m.end()),None)
    if not chosen:return
    end=text.find("\n}",chosen.end())
    if end<0:return
    return path,text[:matches[0].start()],text[chosen.start():end+2],chosen[1]

def recover(reg):
    types=json.loads((ROOT/"build"/f"classes-{reg}.json").read_text())
    parts={m.name:m for m in modules(reg)}
    ext={(m.name,a):(sym,mode,size) for m in parts.values() for sym,mode,size,a in m.symbols}
    good={(r["module"],int(r["address"],16)):r for r in csv.DictReader((ROOT/"data/functions.tsv").open(),delimiter="\t") if r["region"]==reg}
    pairs=set()
    for mod,v in types.items():
        for t in v["tables"]:
            if t["top_offset"]!=0 or len(t["methods"])<2:continue
            pair=tuple(next(((k,p&~1) for k in dict.fromkeys((mod,"main","itcm","dtcm")) if (k,p&~1) in ext),None) for p in t["methods"][:2])
            if all(pair) and pair[0] in good and pair[1] not in good:pairs.add(pair)
    man=ROOT/"data/matches"/f"destructor_pairs_{reg}_matches.tsv";known=other_claims("")
    rows=list(csv.reader(man.open(),delimiter="\t"))[1:] if man.is_file() else []
    work=ROOT/"build/destructor-pairs"/reg;dest=ROOT/"src/destructor_pairs"/reg
    for d in (work,dest):d.mkdir(parents=True,exist_ok=True)
    for (s,sa),(mod,addr) in sorted(pairs):
        if (reg,mod,addr) in known:continue
        sym,mode,size=ext[mod,addr]
        if s!=mod or mode!=ext[s,sa][1]:continue
        refs=references(reg,mod)
        def calls(a,size):return [v[1] for _,v in sorted((i,v) for i,v in refs.items() if a<=i<a+size and "call" in v[0])]
        a,b=calls(sa,ext[s,sa][2]),calls(addr,size)
        if not b or a!=b[:-1]:continue
        donor=read_donor(good[s,sa])
        if not donor:continue
        path,head,body,old=donor
        param=re.search(r"\b(?:arg0|a1|param_1)\b",body[:body.index("{")])
        if not param:continue
        p=param[0];op=f"target_{b[-1]:08x}";ident=f"{mod}_{addr:08x}_{reg}_deleting"
        want=parts[mod].data[addr-parts[mod].base:addr-parts[mod].base+size]
        body=body.replace(old+"(",ident+"(",1)
        objarg="(void *)"+p if path.suffix==".cpp" else p
        linkage='extern "C"' if path.suffix==".cpp" else "extern"
        for style in ("statement","expression","temporary"):
            if style=="statement":new=re.sub(r"\breturn "+p+";",op+"("+objarg+");\n    return "+p+";",body)
            elif style=="expression":new=re.sub(r"\breturn "+p+";","return ("+op+"("+objarg+"), "+p+");",body)
            else:new=re.sub(r"\breturn "+p+";","{ void *object = "+p+"; "+op+"(object); return object; }",body)
            flags="size_" if "size_" in path.name else ""
            for other in (flags,"" if flags else "size_"):
                file=work/f"mw_calls_typed_{other}{ident}_{mode}{path.suffix}"
                text=head+f"{linkage} void {op}(void *);\n"+new+"\n";file.write_text(text)
                try:out=compile_c(file,mode,file.with_suffix(".o"),True)
                except Exception:continue
                fn=address_functions(out).get(ident)
                if not fn or resolve_at(bind_runtime(ident,fn),addr)!=want:continue
                (dest/file.name).write_text(text);rows.append((reg,mod,sym,hex(addr),mode,size,ident))
                print(reg,mod,hex(addr),size,flush=True);break
            else:continue
            break
    with man.with_suffix(".tmp").open("w",newline="") as f:
        w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerows(rows)
    man.with_suffix(".tmp").replace(man)
if __name__=="__main__":
    import sys
    recover(sys.argv[1])

