"""Find unnamed ARM routines related to SDK source using instruction sequences."""
import argparse
import json
import struct
from collections import Counter, defaultdict
from difflib import SequenceMatcher
from modules import ROOT, modules
from sdk_matches import references, c_definitions
from sdk_objects import SDKROOT
from verify import address_functions, match_rows

def sequence(code, literals):
    tokens=[]
    for offset,(word,) in enumerate(struct.iter_unpack("<I",code)):
        if offset*4 in literals:
            word=-1
        elif (word & 0x0e000000)==0x0a000000:
            word &= 0xff000000
        elif (word & 0x0e000000)==0x04000000:
            # Ignore compiler pool displacements and revision-dependent field offsets.
            word &= ~0xfff
        tokens.append(word)
    return tokens

def shingles(words):
    return {tuple(words[i:i+5]) for i in range(len(words)-4)}

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument("region",choices=("usa","eur"))
    parser.add_argument("library")
    parser.add_argument("--all-profiles",action="store_true")
    args=parser.parse_args()
    claimed={(r["module"],int(r["address"],16)) for r in match_rows() if r["region"]==args.region}
    originals={}
    index=defaultdict(list)
    for mod in modules(args.region):
        refs=references(args.region,mod.name)
        for _,mode,size,address in mod.symbols:
            key=mod.name,address
            if mode!="arm" or size<100 or size%4 or key in claimed:
                continue
            start=address-mod.base
            lit={i for i in range(0,size,4) if refs.get(address+i,(None,))[0]=="load"}
            words=sequence(mod.data[start:start+size],lit)
            grams=shingles(words)
            originals[key]=words,len(grams)
            for gram in grams:
                index[gram].append(key)
    profiles=SDKROOT.iterdir() if args.all_profiles else [
        SDKROOT/p for p in ("2.0_sp2p4","published","aletheia","2.0_sp2p4+gp12","2.0_sp2p4+transport")]
    best={}
    seen=set()
    for profile in profiles:
        for objpath in (profile/"arm"/args.library).glob("**/*.o"):
            source=(ROOT/"tools"/args.library/objpath.relative_to(profile/"arm"/args.library)).with_suffix(".c")
            if not source.exists():
                continue
            defs=c_definitions(source)
            for name,(code,relocs) in address_functions(objpath).items():
                if name not in defs or len(code)<100 or len(code)%4 or (name,code) in seen:
                    continue
                seen.add((name,code))
                words=sequence(code,{i for i,kind,_,_ in relocs if kind==2})
                counts=Counter()
                grams=shingles(words)
                for gram in grams:
                    hits=index.get(gram,())
                    if len(hits)<55:
                        counts.update(hits)
                for key,n in counts.most_common(3):
                    original,ngram=originals[key]
                    if n<4 or 2*n/max(1,len(grams)+ngram)<0.27 or abs(len(original)-len(words))>max(12,len(original)*0.33):
                        continue
                    score=SequenceMatcher(None,words,original,autojunk=False).ratio()
                    if score<0.72 or (key in best and score<=best[key]["score"]):
                        continue
                    module,address=key
                    best[key]=dict(module=module,address=hex(address),size=len(original)*4,
                                   compiled=len(code),name=name,file=objpath.relative_to(ROOT).as_posix(),score=score)
    report=sorted(best.values(),key=lambda entry:(-entry["score"],-entry["size"]))
    dest=ROOT/"build"/f"fingerprints-{args.library}-{args.region}.json"
    dest.write_text(json.dumps(report,indent=2))
    print(len(report),"candidates covering",sum(row["size"] for row in report),"unmatched bytes")
    for row in report[:35]:
        print(row["name"],row["address"],row["size"],row["compiled"],round(row["score"],4))

if __name__=="__main__":
    main()
