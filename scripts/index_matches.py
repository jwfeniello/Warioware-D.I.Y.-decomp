"""Generate a searchable source index for both regions from the verified manifests."""
import csv
import json
import re
from pathlib import Path
from modules import ROOT
from source_names import BLOCK, DEFINE
from src_layout import build_name, link_names

def index(records=None):
    locations = {}
    for path in (ROOT/"src").rglob("*"):
        if path.suffix not in (".c",".cpp") or "_older" in path.parts:
            continue
        name=build_name(path)
        if name=="mw_calls_array_exception_handlers_arm.cpp":
            from exception_ranges import source_links
            locations.update(source_links(path))
            continue
        if name=="mw_calls_imenu_destructors_arm.cpp":
            from adjusting_destructors import TARGETS
            line=next(i for i,s in enumerate(path.read_text().splitlines(),1) if "virtual ~IMenuBase();" in s)
            for name in TARGETS:locations[name]=path.relative_to(ROOT).as_posix()+"#L"+str(line)
            continue
        if name.startswith("mw_calls_static_") and "_globalinit_" in name:
            from static_tables import initializer_name
            locations[initializer_name(Path(name))]=path.relative_to(ROOT).as_posix()+"#L1"
            continue
        text=path.read_text(errors="replace")
        block=BLOCK.search(text)
        names=dict(DEFINE.findall(block[1])) if block else dict(link_names(path))
        for line_num,line in enumerate(text.splitlines(),1):
            if line.startswith("#define"):
                continue
            for m in re.finditer(r"\b(\w+)\s*\(",line):
                link=names.get(m[1],m[1])
                if re.fullmatch(r"(?:main|itcm|dtcm|ov\d+)_[0-9a-f]{8}_(?:usa|eur)\w*",link):
                    locations[link]=str(path.relative_to(ROOT).as_posix())+"#L"+str(line_num)
                    break
    rows=[]
    for sdk in (ROOT/"data/sdk_sources.json",ROOT/"data/gamespy_sources.json"):
        if sdk.exists():
            for name,info in json.loads(sdk.read_text()).items():
                source=info["source"]
                if info["version"].endswith("+pm-plus9"):
                    source="sdk_layouts/nitrosdk/pm_sleep.c"
                if info["version"]=="aletheia-layout":
                    source=source.replace("tools/aletheia/","sdk_layouts/aletheia/",1)
                if info["version"].endswith("+ds-source"):
                    source=source.replace("tools/","sdk_layouts/ds-source/",1)
                locations[name]=source+"#"+info["function"]
    transfers=ROOT/"data/transfer_sources.json"
    if transfers.exists():
        for name,info in json.loads(transfers.read_text()).items():
            locations[name]=locations[info["source"]]
    if records is None:
        from verify import match_rows
        records=match_rows()
    from modules import modules as load_modules
    current = {(region, m.name, a): n for region in ("usa", "eur") for m in load_modules(region) for n, _, _, a in m.symbols}
    for row in records:
        # Take names from symbols.txt so renames show up without touching match records.
        row = dict(row, symbol=current.get((row["region"], row["module"], int(row["address"], 16)), row["symbol"]))
        rows.append([row[k] for k in ("region","module","address","mode","size","symbol","implementation")]+[locations[row["implementation"]]])
    rows.sort(key=lambda row:(row[0],-int(row[4]),row[1],row[2]))
    with (ROOT/"data/functions.tsv").open("w",newline="") as f:
        w=csv.writer(f,delimiter="\t")
        w.writerow(("region","module","address","mode","bytes","symbol","implementation","source"))
        w.writerows(rows)

if __name__=="__main__":
    index()
