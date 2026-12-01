"""Link recovered C and DSD's remaining relocatable code, then pack both retail images."""
import csv
import hashlib
import os
import struct
import subprocess
from collections import defaultdict
from pathlib import Path
from elftools.elf.elffile import ELFFile
from modules import ROOT, modules
from verify import HASHES, compile_catalog, resolve_at

def crc16(data):
    crc = 0xffff
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = (crc >> 1) ^ (0xa001 if crc & 1 else 0)
    return crc

def run(catalog=None,rows=None,regions=None):
    dsd = ROOT/"tools/dsd.exe"
    cw = ROOT/"tools/cw/mwccarm"
    ld = cw/"2.0/sp2p4/mwldarm.exe"
    env = dict(os.environ,LM_LICENSE_FILE=str(cw/"license.dat"))
    work = ROOT/"build/matching"
    work.mkdir(exist_ok=True,parents=True)
    if rows is None:
        from verify import match_rows
        rows=match_rows()
    code,relocatable=catalog if catalog is not None else compile_catalog(work)
    for region in regions or HASHES:
        sha=HASHES[region]
        conf = ROOT/"config"/region/"arm9/config.yaml"
        directory = ROOT/"build"/region
        parts = {m.name:m for m in modules(region)}
        subprocess.run([dsd,"delink","-c",conf],check=True,cwd=ROOT)
        subprocess.run([dsd,"lcf","-c",conf],check=True,cwd=ROOT)
        (directory/"build").mkdir(exist_ok=True)
        merged = directory/"compiled_objects"
        merged.mkdir(exist_ok=True)
        grouped = defaultdict(list)
        for row in rows:
            if row["region"]==region:
                grouped[row["module"]].append(row)
        objects = []
        consumed = 0
        for line in (directory/"objects.txt").read_text().splitlines():
            path = ROOT/line.strip('"')
            module = path.stem.split("@")[1].rsplit("_",1)[0]
            items = grouped.get(module,[])
            if not items:
                objects.append(path)
                continue
            image = bytearray(path.read_bytes())
            with path.open("rb") as f:
                elf = ELFFile(f)
                symbols = {s.name:s for s in elf.get_section_by_name(".symtab").iter_symbols()
                           if isinstance(s["st_shndx"],int)}
                # ds-decomp emits RELA. The linker owns the relocated operands.
                fixups = defaultdict(set)
                for sec in elf.iter_sections():
                    if sec["sh_type"]=="SHT_RELA":
                        fixups[sec["sh_info"]].update(r["r_offset"] for r in sec.iter_relocations())
                for row in items:
                    sym = symbols[row["symbol"]]
                    p = parts[module]
                    addr = int(row["address"],16)
                    impl = row["implementation"]
                    data = resolve_at(relocatable[impl],addr) if impl in relocatable else code[impl]
                    assert data and len(data)==int(row["size"])
                    assert p.data[addr-p.base:addr-p.base+len(data)]==data,row
                    start = sym["st_value"] & ~1
                    idx = sym["st_shndx"]
                    pos = elf.get_section(idx)["sh_offset"] + start
                    replacement = bytearray(data)
                    for k in range(len(data)):
                        if start+k in fixups[idx]:
                            assert k+4 <= len(data),row
                            replacement[k:k+4] = image[pos+k:pos+k+4]
                    image[pos:pos+len(data)] = replacement
                    consumed += 1
            dest = merged/path.name
            dest.write_bytes(image)
            objects.append(dest)
        assert consumed==sum(map(len,grouped.values()))
        response = directory/"compiled_objects.txt"
        response.write_text("\n".join('"'+str(p)+'"' for p in objects)+"\n")
        subprocess.run([ld,"-proc","arm946e","-interworking","-nodeadstrip","-m","Entry",
                        "@"+str(response),"arm9.lcf","-o","game.elf"],cwd=directory,env=env,check=True)
        for name,part in parts.items():
            filename = "arm9" if name=="main" else ("arm9_"+name if name.startswith("ov") else name)
            assert (directory/"build"/(filename+".bin")).read_bytes()==part.data,(region,name)
        subprocess.run([dsd,"rom","config","-c",conf,"-e",directory/"game.elf"],cwd=ROOT,check=True)
        cartridge = work/(region+".nds")
        subprocess.run([dsd,"rom","build","-c",directory/"build/rom_config.yaml","-o",cartridge],check=True)
        # dsd trims unused cartridge capacity and recalculates the secure-area CRC.
        # Preserve the two retail header fields, then recompute the header CRC.
        with (ROOT/"orig"/region/"game.nds").open("rb") as f:
            header = f.read(0x200)
        packed = bytearray(cartridge.read_bytes())
        packed[0x14] = header[0x14]
        packed[0x6c:0x6e] = header[0x6c:0x6e]
        struct.pack_into("<H",packed,0x15e,crc16(packed[:0x15e]))
        packed.extend(b"\xff"*((128*1024 << header[0x14])-len(packed)))
        assert hashlib.sha256(packed).hexdigest()==sha,region
        cartridge.write_bytes(packed)
        print(region,consumed,"C instances linked;",len(parts),"module binaries and ROM verified",flush=True)

if __name__ == "__main__":
    run()
