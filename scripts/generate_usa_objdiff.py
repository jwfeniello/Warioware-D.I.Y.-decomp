"""Create a ROM-free objdiff snapshot for the USA functions present in a checkout."""
import argparse
import csv
import gzip
import hashlib
import json
import struct
import subprocess
import tempfile
from collections import defaultdict
from pathlib import Path

from modules import ROOT, modules
from verify import HASHES, module_memory, verify, resolve_at
from index_matches import index as write_index


def arm_object(path, entries):
    # A normalized linked view with a function symbol and ARM/Thumb mapping per routine.
    names = bytearray(b"\0")
    symbols = [bytes(16)]
    code = bytearray()
    def symbol(name, address, size, info):
        index = len(names)
        names.extend(name.encode() + b"\0")
        return struct.pack("<IIIBBH", index, address, size, info, 0, 1)
    for name, mode, data in entries:
        symbols.append(symbol("$t" if mode == "thumb" else "$a", len(code), 0, 0))
        code.extend(data)
    offset = 0
    local_count = len(symbols)
    for name, mode, data in entries:
        symbols.append(symbol(name, offset | int(mode == "thumb"), len(data), 18))
        offset += len(data)
    shnames = b"\0.text\0.symtab\0.strtab\0.shstrtab\0"
    payload = bytearray(52)
    sections = [bytes(40)]
    for name, typ, flags, data, link, inf, align, entsize in (
        (b".text", 1, 6, code, 0, 0, 4, 0),
        (b".symtab", 2, 0, b"".join(symbols), 3, local_count, 4, 16),
        (b".strtab", 3, 0, names, 0, 0, 1, 0),
        (b".shstrtab", 3, 0, shnames, 0, 0, 1, 0),
    ):
        payload.extend(bytes(-len(payload) % align))
        sections.append(struct.pack("<10I", shnames.index(name), typ, flags, 0, len(payload), len(data), link, inf, align, entsize))
        payload.extend(data)
    payload.extend(bytes(-len(payload) % 4))
    payload[:52] = struct.pack("<16sHHIIIIIHHHHHH", b"\x7fELF\x01\x01\x01"+bytes(9),1,40,1,0,0,len(payload),0x05000000,52,0,0,40,5,4)
    path.write_bytes(payload+b"".join(sections))


def sha(data):
    return hashlib.sha256(data).hexdigest()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--objdiff", required=True, type=Path)
    args = ap.parse_args()
    checkout = ROOT
    (plain,reloc), records = verify(False, regions=["usa"])
    write_index(records)
    assert sha((ROOT/"orig/usa/game.nds").read_bytes()) == HASHES["usa"]
    index = checkout/"data/functions.tsv"
    with index.open(newline="", encoding="utf8") as stream:
        rows = {(r["module"],int(r["address"],16)):r for r in csv.DictReader(stream,delimiter="\t") if r["region"]=="usa"}
    groups = defaultdict(list)
    matched = {}
    stamps = {}
    memory = {}
    for m in modules("usa"):
        memory[m.name] = module_memory(m)
        for symbol, mode, size, addr in m.symbols:
            row = rows.get((m.name,addr))
            key = row["source"].split("#")[0] if row else ""
            if row and (not key or not (checkout/key).is_file()):
                raise ValueError(f"Missing source for {symbol}: {key}")
            raw = m.data[addr-m.base:addr-m.base+size]
            groups[key].append((m.name, symbol, mode, raw, addr, row["implementation"] if row else ""))
    cli = args.objdiff.resolve()
    with tempfile.TemporaryDirectory(dir=ROOT/"build") as tmp:
        work=Path(tmp)
        missing=defaultdict(list)
        units=[]
        for i,(source,entries) in enumerate(sorted(groups.items())):
            targets=[];bases=[]
            for mod,sym,mode,raw,addr,impl in entries:
                compiled=resolve_at(reloc[impl],addr,memory[mod]) if impl in reloc else plain.get(impl)
                name=f"{mod}_{addr:08x}"
                if source and compiled != raw:
                    raise ValueError(f"Compiled bytes differ for {name} in {source}")
                if not source:
                    missing[(mod,mode)].append((name,mode,raw))
                    continue
                targets.append((name,mode,raw))
                bases.append((name,mode,compiled))
            if not targets:continue
            stamps[source]=sha((checkout/source).read_bytes().replace(b"\r\n",b"\n"))
            arm_object(work/f"t{i}.o",targets);arm_object(work/f"b{i}.o",bases)
            units.append(dict(name=source,target_path=f"t{i}.o",base_path=f"b{i}.o",metadata=dict(complete=True,source_path=source)))
            matched[source]=sum(len(e[2]) for e in bases)
        for i,((mod,mode),entries) in enumerate(sorted(missing.items())):
            arm_object(work/f"u{i}.o",entries)
            units.append(dict(name=f"{mod}/remaining_{mode}",target_path=f"u{i}.o"))
        (work/"objdiff.json").write_text(json.dumps(dict(units=units)))
        out=work/"report.json"
        subprocess.run([str(cli),"report","generate","-p",str(work),"-o",str(out)],check=True)
        report=json.loads(out.read_bytes())
        print("objdiff",report["measures"],flush=True)
        total=sum(len(e[3]) for entries in groups.values() for e in entries)
        assert int(report["measures"]["total_code"])==total
        assert int(report["measures"]["matched_code"])==sum(matched.values())
        dest=checkout/"config/usa"
        dest.mkdir(parents=True,exist_ok=True)
        for filename, data in [("objdiff-report.json.gz",out.read_bytes()),("report-sources.json.gz",json.dumps(stamps,sort_keys=True).encode())]:
            (dest/filename).write_bytes(gzip.compress(data,mtime=0))
        print(len(stamps),sum(matched.values()),total,flush=True)

if __name__=="__main__":
    main()
