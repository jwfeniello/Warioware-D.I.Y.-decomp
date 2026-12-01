"""Keep compiler-confirmed source improvements available to subsequent recovery passes."""
import json
from modules import ROOT

def opt_tag(seed):
    return seed.get("optimization","size_" if seed.get("compact") else "")

def save(stage,seed,headers,body,decls,score):
    if not 0<score<.40:return
    row=seed["row"];region,module,_,address,mode,_,_=row
    tag=opt_tag(seed);compact=tag=="size_"
    folder=ROOT/"build/refine"/region/("m2c-improved-"+stage)
    folder.mkdir(parents=True,exist_ok=True)
    path=folder/f"{module}-{int(address,16):08x}-{mode}-{tag.rstrip('_') or 'speed'}.json"
    if path.is_file():
        previous=json.loads(path.read_text())
        if previous["candidates"][0]["score"]<=score:return
    record=dict(row=row,score=score,body=body,decls=sorted(decls),compact=compact,optimization=tag)
    temp=path.with_suffix(".pending");temp.write_text(json.dumps({"structs":headers,"candidates":[record]}));temp.replace(path)

