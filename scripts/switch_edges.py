import sys,json,re,csv
sys.path.insert(0,"scripts")
from restore_arguments import *
from cache_align import Levenshtein
from cache_control import arms
from concurrent.futures import ThreadPoolExecutor
import threading
def edits(body):
    end=body.rindex("}")
    if "return NULL;" in body:yield body[:end]+"    return NULL;\n"+body[end:]
    for sw in re.finditer(r"\bswitch\s*\([^{}\n]*\)\s*\{",body):
        labels,end=arms(body,sw.end())
        groups=[];ls=""
        for i,(start,stop,val) in enumerate(labels):
            ls+=body[start:stop]+" "
            content=body[stop:labels[i+1][0] if i+1<len(labels) else end]
            if content.strip():groups.append((ls,content));ls=""
        if ls:groups.append((ls," break;\n"))
        def put(g):return body[:sw.end()]+"\n"+"".join(k+c for k,c in g)+body[end:]
        for i,(k,c) in enumerate(groups):
            if "default" not in k:continue
            rest=groups[:i]+groups[i+1:]
            for j in range(len(rest)+1):yield put(rest[:j]+[(k,c)]+rest[j:])
            if "return" in c and len(c.strip().splitlines())==1:
                yield put(rest+[("default:"," break;\n")]).replace(body[end:],body[end:end+1]+"\n"+c+body[end+1:],1)
                if "return NULL" in c:
                    yield put(rest)
                    yield put(rest+[("default:"," break;\n")])
def recover(e,m):
    a=e["addr"];mod=m.name;n=e["size"];want=m.data[a-m.base:a-m.base+n]
    f=ROOT/e["file"];data=extracts(f.with_suffix(".c"),e["name"])
    if not data:return
    h,b=data
    if "switch (" not in b:return
    ident=f"{mod}_{a:08x}_usa_switch_edges";b=b.replace(e["name"]+"(", ident+"(",1)
    flags=recipe(f.stem);folder=ROOT/"build/switch-edges"/str(threading.get_ident());folder.mkdir(exist_ok=True,parents=True)
    path=folder/f"mw_calls_{flags}trial_arm.c";expected=list(arm_tokens(want,a));seen=set();beam=[(999,b)]
    for step in range(3):
     candidates=[]
     for _,v in beam:
        for src in [v,*edits(v)]:
            if src not in seen:seen.add(src);candidates.append(src)
     trials=[]
     for i in range(0,len(candidates),16):
        group={ident+"_v"+str(j):body.replace(ident+"(",ident+"_v"+str(j)+"(",1) for j,body in enumerate(candidates[i:i+16])}
        for k,o in compile_group(path,h,group).items():
            if k not in group:continue
            raw=resolve_at(bind_runtime(k,o),a)
            if not raw:continue
            score=Levenshtein.distance(list(arm_tokens(raw,a)),expected);body=group[k].replace(k+"(",ident+"(",1)
            trials.append((score,body))
            if raw!=want:continue
            o=compile_group(path,h,{ident:body})[ident];assert resolve_at(bind_runtime(ident,o),a)==want
            return ident,path.read_text(),f"mw_calls_{flags}{ident}_arm.c"
     if not trials:break
     trials.sort(key=lambda t:t[0]);beam=trials[:3]

def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument("--index",type=Path,default=ROOT/"build/compiled-aligned-usa.json");args=ap.parse_args()
    known=other_claims("");parts={p.name:p for p in modules("usa")}
    records=json.loads(args.index.read_text())
    groups={}
    for e in records:
        key=e["mod"],e["addr"]
        if ("usa",*key) in known or e["size"]<180:continue
        groups.setdefault(key,[]).append(e)
    dest=ROOT/"src/switch_edges/usa";dest.mkdir(parents=True,exist_ok=True)
    def job(key):
        for e in groups[key]:
            hit=recover(e,parts[key[0]])
            if hit:return hit,e
    keys=sorted(groups,key=lambda k:-groups[k][0]["size"])
    with ThreadPoolExecutor(3) as pool:
        for i,(key,result) in enumerate(zip(keys,pool.map(job,keys)),1):
            if result and ("usa",*key) not in other_claims(""):
                (ident,text,filename),e=result;mod,a=key;sym=next(t for t,_,_,v in parts[mod].symbols if v==a)
                (dest/filename).write_text(text)
                manifest=ROOT/"data/matches"/"switch_edges_usa_matches.tsv";new=not manifest.exists()
                with manifest.open("a",newline="") as stream:
                    w=csv.writer(stream,delimiter="\t",lineterminator="\n")
                    if new:w.writerow(COLUMNS)
                    w.writerow(("usa",mod,sym,hex(a),"arm",e["size"],ident))
                print("match",mod,hex(a),e["size"],flush=True)
            if i%25==0 or i==len(keys):print(i,"/",len(keys),flush=True)
if __name__=="__main__":main()
