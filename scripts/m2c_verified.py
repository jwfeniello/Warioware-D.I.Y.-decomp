"""Re-decompile unmatched callers with prototypes from byte-matching C definitions."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import re
from ghidra_types import verified_signatures
from m2c_listings import FUNCTION,decompile
from modules import ROOT
from verify import match_rows

NAME=re.compile(r"\b(func_(?:ov\d+_)?[a-f0-9]{8})(_a\d+)?\b")

def main():
    p=argparse.ArgumentParser();p.add_argument("region",choices=("usa","eur"));p.add_argument("--jobs",type=int,default=3)
    args=p.parse_args();reg=args.region
    known={r["symbol"] for r in match_rows() if r["region"]==reg}
    prototypes=verified_signatures(reg)
    src=ROOT/"build/m2c-stackargs"/reg;out=ROOT/"build/m2c-verified"/reg
    out.mkdir(parents=True,exist_ok=True);tasks=[]
    for path in sorted(src.glob("*.s")):
        declarations={};lines=path.with_suffix(".h").read_text().splitlines()
        for i,line in enumerate(lines):
            m=NAME.search(line)
            if not m or m[1] not in prototypes:continue
            actual=prototypes[m[1]]
            if m[2]:
                params=actual.partition("(")[2].partition(")")[0]
                count=0 if params=="void" else len(params.split(","))
                if count!=int(m[2][2:]):continue
                actual=actual.replace(m[1]+"(",m[0]+"(",1)
            if actual!=line:
                lines[i]=actual;declarations[m[0]]=actual
        if not declarations:continue
        blocks=[m[0] for m in FUNCTION.finditer(path.read_text()) if m[1] not in known
                and any(n[0] in declarations for n in NAME.finditer(m[0]))]
        if not blocks:continue
        dest=out/path.name;header=dest.with_suffix(".h")
        assembly="\n\n".join(blocks)+"\n";text="\n".join(lines)+"\n"
        if not dest.is_file() or dest.read_text()!=assembly or not header.is_file() or header.read_text()!=text:
            dest.write_text(assembly);header.write_text(text);dest.with_suffix(".c").unlink(missing_ok=True)
        tasks.append(dest)
    print(len(tasks),"revised translation units",flush=True)
    with ThreadPoolExecutor(args.jobs) as pool:
        for i,_ in enumerate(pool.map(decompile,tasks),1):
            if i%25==0 or i==len(tasks):print(i,"/",len(tasks),flush=True)
if __name__=="__main__":main()
