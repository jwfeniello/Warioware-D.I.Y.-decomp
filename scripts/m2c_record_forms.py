"""Generate alternative control flow and local variables from inferred record types."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import os
from m2c_listings import RECORD_FORMS, decompile
from modules import ROOT


def main():
    p=argparse.ArgumentParser()
    p.add_argument("region");p.add_argument("listing",choices=("m2c-records-members","m2c-records-interproc"))
    p.add_argument("form",choices=RECORD_FORMS)
    p.add_argument("--jobs",type=int,default=2)
    args=p.parse_args()
    source=ROOT/"build"/args.listing/args.region
    destination=ROOT/"build"/(args.listing+"-"+args.form)/args.region
    destination.mkdir(parents=True,exist_ok=True)
    def one(path):
        out=destination/path.name
        for original in (path,path.with_suffix(".h")):
            link=destination/original.name
            if not link.exists():os.link(original,link)
            elif not os.path.samefile(original,link):
                new_link=link.with_suffix(link.suffix+".pending")
                new_link.unlink(missing_ok=True)
                os.link(original,new_link)
                new_link.replace(link)
                out.with_suffix(".c").unlink(missing_ok=True)
        if out.with_suffix(".c").exists() and out.with_suffix(".c").stat().st_mtime < max(
                path.stat().st_mtime,path.with_suffix(".h").stat().st_mtime):
            out.with_suffix(".c").unlink()
        decompile(out)
    units=sorted(source.glob("*.s"))
    with ThreadPoolExecutor(args.jobs) as pool:
        for i,_ in enumerate(pool.map(one,units),1):
            if i%30==0 or i==len(units):print(i,"/",len(units),flush=True)

if __name__=="__main__":
    main()
