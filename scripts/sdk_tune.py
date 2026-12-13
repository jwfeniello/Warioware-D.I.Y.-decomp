"""Try compiler options on library source files linked by either version."""
from concurrent.futures import ThreadPoolExecutor
import json
from modules import ROOT
from sdk_objects import build,prepare

def main():
    prepare()
    infos=json.loads((ROOT/"data/sdk_sources.json").read_text()).values()
    paths={ROOT/i["source"] for i in infos if i["mode"]=="arm" and "/aletheia/" not in i["source"]}
    for lib in ("NitroDWC","NitroWiFi"):
        paths.update((ROOT/"tools"/lib/"libraries").rglob("*.c"))
    for lib in ("dwc","dwcutil","dwcutilui","msl","nitrowifi","nitro","nnsys"):
        paths.update((ROOT/"tools/pokebw2/lib"/lib/"src").rglob("*.c"))
    paths=sorted(p for p in paths if "arm7" not in str(p).lower())
    for profile in ("auto","noipa","size","unsigned","compact"):
        version="2.0/sp2p4+"+profile
        with ThreadPoolExecutor(5) as pool:
            results=list(pool.map(lambda p:build(p,"arm",version),paths))
        print(version,sum(p is not None for p in results),"of",len(paths),"files",flush=True)

if __name__=="__main__":
    main()

