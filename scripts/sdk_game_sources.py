"""Compile the DS platform paths in the standalone GameSpy SDK source release."""
from concurrent.futures import ThreadPoolExecutor
from sdk_objects import ROOT,build,prepare,SDKROOT

def main():
    prepare()
    lib=ROOT/"tools/GameSpy/src/GameSpy"
    folders=("","common","GP","ghttp","Chat","gt2","gstats","natneg","serverbrowsing","qr2",
             "sake","webservices","sc","pt","Peer","gcdkey")
    paths=sorted({p for folder in folders for p in (lib/folder).glob("*.c")})
    for version in ("2.0/sp2p4","2.0/sp2p4+auto","2.0/sp2p4+size","dsi/1.2p2",
                    "2.0/sp2p4+gp12","2.0/sp2p4+gp12-size","dsi/1.2p2+gp12",
                    "2.0/sp2p4+gp12-msl","2.0/sp2p4+transport","2.0/sp2p4+transport-msl",
                    "2.0/sp2p4+msl","2.0/sp2p4+gp12-classic-msl","2.0/sp2p4+transport-classic-msl"):
        units=[p for p in paths if p.parent.name=="GP"] if "+gp12" in version else paths
        if "+transport" in version:
            units=[p for p in paths if p.parent.name in ("natneg","ghttp","qr2") and
                   ("classic" in version or (p.name!="ghttpEncryption.c" and p.parent.name!="qr2"))]
        for mode in ("arm","thumb"):
            with ThreadPoolExecutor(4) as pool:
                result=list(pool.map(lambda p:build(p,mode,version,force="+gp12" in version),units))
            print(version,mode,sum(x is not None for x in result),"/",len(units),"source files compiled",flush=True)

if __name__=="__main__":
    main()
