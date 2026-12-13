"""Check a native objdiff snapshot against this checkout and publish report.json."""
import csv
import gzip
import hashlib
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONFIG = ROOT / "config/usa"


def check(condition, message):
    if not condition:
        raise ValueError(message)


def main():
    data = gzip.decompress((CONFIG / "objdiff-report.json.gz").read_bytes())
    report = json.loads(data)
    stamps = json.loads(gzip.decompress((CONFIG / "report-sources.json.gz").read_bytes()))
    original = {}
    for path in (CONFIG / "arm9").rglob("symbols.txt"):
        mod = "main" if path.parent.name == "arm9" else path.parent.name
        for size, addr in re.findall(r"^\S+ kind:function\((?:arm|thumb),size=(0x[\da-f]+)\) addr:(0x[\da-f]+)", path.read_text(), re.M):
            name = f"{mod}_{int(addr,16):08x}"
            check(name not in original, f"Duplicate symbol {name}")
            original[name] = int(size, 16)
    with (ROOT / "data/functions.tsv").open(newline="", encoding="utf8") as stream:
        rows = {f"{r['module']}_{int(r['address'],16):08x}":r for r in csv.DictReader(stream,delimiter="\t") if r["region"]=="usa"}
    sources, seen = set(), set()
    matched = 0
    for unit in report["units"]:
        meta = unit.get("metadata", {})
        source = meta.get("source_path")
        if source:
            path = (ROOT / source).resolve()
            check(any(path.is_relative_to(ROOT/d) for d in ("src", "sdk_layouts", "tools")) and path.is_file(), f"Missing source {source}")
            digest = hashlib.sha256(path.read_bytes().replace(b"\r\n",b"\n")).hexdigest()
            check(stamps.get(source)==digest, f"Regenerate the objdiff snapshot for {source}")
            sources.add(source)
        unit_matched = 0
        for fn in unit.get("functions", []):
            name, size = fn["name"], int(fn["size"])
            check(name not in seen and original.get(name)==size, f"Unexpected function {name}")
            seen.add(name)
            if source:
                check(meta.get("complete") and fn.get("fuzzy_match_percent")==100, f"Incomplete match {name}")
                row = rows[name]
                check(row["source"].split("#")[0]==source and int(row["bytes"])==size, f"Source index mismatch for {name}")
                unit_matched += size
        check(unit_matched==int(unit["measures"].get("matched_code",0)), f"Unit count mismatch for {unit['name']}")
        matched += unit_matched
    check(sources==set(stamps) and seen==original.keys(), "Report coverage differs from the USA symbol maps")
    total = sum(original.values())
    check(int(report["measures"]["total_code"])==total and int(report["measures"]["matched_code"])==matched, "Report totals differ")
    check(matched*20 >= total, "Public source coverage below five percent")
    check((CONFIG/"build.sha1").read_text().split()[0]=="c522cf3edc3bd775543958540bf2efc7d3640c54", "Unexpected USA ROM SHA-1")
    out = ROOT / "build/usa/report.json"
    out.parent.mkdir(parents=True,exist_ok=True)
    out.write_bytes(data)
    print(f"UORE: {matched:,}/{total:,} bytes ({matched/total:.2%}), {len(sources):,} source files")


if __name__=="__main__":
    main()
