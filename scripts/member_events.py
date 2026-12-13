"""Compile C++ source alternatives for the common event update and callback."""
import csv
import argparse
import itertools
import re
from pathlib import Path
from modules import ROOT,modules
from verify import address_functions,compile_c,resolve_at
from sdk_matches import COLUMNS

def main(extended):
    region="usa"
    addr=0x020363dc
    module=next(m for m in modules(region) if m.name=="main")
    symbol,mode,size,_=next(s for s in module.symbols if s[3]==addr)
    want=module.data[addr-module.base:addr-module.base+size]
    base=(ROOT/"scripts/templates/member_event.cpp.in").read_text()
    ident="main_020363dc_usa_member_event"
    head,original=base.split('extern "C" void '+ident)
    tail=original[original.index("    target_02037f5c"):]
    fields={"x":"state->x","y":"state->y","w":"state->width","h":"state->height","p":"state->parameter"}
    wrk=ROOT/"build/member-event-forms"
    wrk.mkdir(parents=True,exist_ok=True)
    path=wrk/"mw_calls_size_event_search_arm.cpp"
    def forms():
        if extended:
            for seq in itertools.permutations(("x","y","w","h","step","p")):
                for how in ("direct","offset","widths","step_after"):
                    for at_end in (False,True):
                        lines=[]
                        uses=tail
                        for i,token in enumerate(seq):
                            if token=="step":
                                if how=="step_after":
                                    lines.append("int pos=state->event.position;")
                                elif how=="offset":
                                    lines.append("int pos=state->event.position>>12; int step=pos+1;")
                                else:
                                    lines.append("int step=(state->event.position >> 12) + 1;")
                                continue
                            typ="short" if token in "xy" and how=="widths" else "unsigned short" if token in "wh" else "int"
                            lines.append(f"{typ} {token} = {fields[token]};")
                            uses=uses.replace(fields[token],token)
                            if not at_end and token in "wh" and "w" in seq[:i+1] and "h" in seq[:i+1]:
                                lines.append("int half=((int)w >= (int)h ? (int)w : (int)h)/2;")
                        if how=="step_after":
                            lines.append("int step=(pos>>12)+1;")
                        if at_end:
                            lines.append("int half=((int)w >= (int)h ? (int)w : (int)h)/2;")
                        yield "(State *state) {\n    "+"\n    ".join(lines)+"\n"+uses
            return
        for seq in itertools.permutations(("xy","wh","p","step")):
            for fwd,wh,xy,omit,typ in itertools.product((True,False),(True,False),(True,False),("","p","xy"),("int","widths")):
                lines=[]
                uses=tail
                for token in seq:
                    if token==omit:
                        continue
                    if token=="step":
                        lines.append("int step=(state->event.position >> 12) + 1;")
                        continue
                    ns={"xy":("x","y") if xy else ("y","x"),"wh":("w","h") if wh else ("h","w"),"p":("p",)}[token]
                    for n in ns:
                        decl="int" if typ=="int" or n not in "wh" else "unsigned short"
                        lines.append(f"{decl} {n} = {fields[n]};")
                        uses=uses.replace(fields[n],n)
                    if token=="wh":
                        expr="(int)w >= (int)h ? (int)w : (int)h" if fwd else "(int)h > (int)w ? (int)h : (int)w"
                        lines.append("int half = ("+expr+")/2;")
                yield "(State *state) {\n    "+"\n    ".join(lines)+"\n"+uses
    group={}
    best=(1.0,None)
    from refine_matches import distance
    all_forms=list(dict.fromkeys(forms()))
    for start in range(0,len(all_forms),100):
        batch={ident+"_v"+str(start+i):body for i,body in enumerate(all_forms[start:start+100])}
        path.write_text(head+"\n".join('extern "C" void '+name+body for name,body in batch.items()))
        objects=address_functions(compile_c(path,mode,path.with_suffix(".o"),quiet=True))
        for n,obj in objects.items():
            if n not in batch:
                continue
            code=resolve_at(obj,addr)
            score=distance(code,want,mode)
            if score<best[0]:
                best=(score,batch[n])
            if not score:
                source=head+'extern "C" void '+ident+batch[n]
                destination=ROOT/"src/member_events/usa/mw_calls_size_usa_member_event_arm.cpp"
                destination.parent.mkdir(exist_ok=True,parents=True)
                path.write_text(source)
                obj=address_functions(compile_c(path,mode,path.with_suffix(".o"),quiet=True))[ident]
                if resolve_at(obj,addr)!=want:
                    continue
                destination.write_text(source)
                with (ROOT/"data/matches"/"member_events_usa_matches.tsv").open("w",newline="") as f:
                    w=csv.writer(f,delimiter="\t");w.writerow(COLUMNS);w.writerow((region,module.name,symbol,hex(addr),mode,size,ident))
                print("Exact match",symbol,size,flush=True)
                return
        if start%500==0 or start+len(batch)==len(all_forms):
            print(start+len(batch),"/",len(all_forms),"best",best[0],flush=True)
    if best[1] is not None:
        (wrk/"mw_calls_size_best_event_arm.cpp").write_text(head+'extern "C" void '+ident+best[1])
if __name__=="__main__":
    parser=argparse.ArgumentParser()
    parser.add_argument("--extended",action="store_true")
    main(parser.parse_args().extended)
