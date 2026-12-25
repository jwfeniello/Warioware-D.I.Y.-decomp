"""Compile C and rebuild both original ROMs with every verified function replaced."""
import argparse
import csv
import hashlib
import json
import os
import re
from pathlib import Path
import struct
import subprocess
from concurrent.futures import ThreadPoolExecutor
from functools import lru_cache
from elftools.elf.elffile import ELFFile
from modules import ROOT, modules

HEADER = """/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

"""
HASHES = {"usa":"0bb4eac0d9227db2739a4534abea71dc443f0e56e8a65ab861d2a3a9e6ee0bdc",
          "eur":"7d35fd5f26cdeffb85375d6327daeac63fc75191064b24db806134ae94e37316"}

def mw_version(filename):
    for marker,version in (("_sp1p2_","2.0/sp1p2"),("_sp2p3_","2.0/sp2p3"),("_sp1p5_","2.0/sp1p5"),("_dsi12_","dsi/1.2p2"),("_cw12_","1.2/sp4"),
                           ("_cw12p3_","1.2/sp2p3")):
        if marker in filename:
            return version
    return "2.0/sp2p4"

def mw_optimization(filename):
    for marker, flag in (("_o2p_", "-O2,p"), ("_o3p_", "-O3,p"), ("_o1p_", "-O1,p"),
                         ("_o2s_", "-O2,s"), ("size_", "-O4,s")):
        if marker in filename:
            return flag
    return "-O4,p"

BACKEND_PROFILES={
    "arm7ej":["-proc","arm7ej"],
    "arm7":["-proc","arm7tdmi"],"arm9":["-proc","arm9tdmi"],
    "ulocal":["-char","unsigned"],"lifetimes":["-opt","nolifetimes"],
    "copyprop":["-opt","noprop"],"invariants":["-opt","noloop"],
    "common":["-opt","nocse"],"strength":["-opt","nostrength"],
    "unusedstores":["-opt","nodeadstore"],"nointer":["-nointerworking"],
    # The C++ library (std::string): the whole file is read before any code is made.
    "wholefile":["-ipa","file"],
}

def backend_flags(filename):
    return next((flags for name,flags in BACKEND_PROFILES.items() if "_backend_"+name+"_" in filename),[])

def compile_c(source, mode, output,quiet=False):
    # A source in src/ is compiled under its build name, with its name block
    # (scripts/src_layout.py); the name selects the compiler and options.
    from src_layout import build_copy
    source = build_copy(Path(source))
    if source.name.startswith("mw_"):
        cw = ROOT / "tools/cw/mwccarm"
        language = "c++" if source.suffix == ".cpp" else "c99"
        flags = ["-proc", "arm946e", "-lang", language, "-enum", "int", "-interworking", mw_optimization(source.name),
                 "-i", str(ROOT / "include")]
        if "_typed_" in source.name:
            flags.extend(["-gccext,on","-char","signed","-inline","on,noauto"])
        flags.extend(backend_flags(source.name))
        if mode == "thumb":
            flags.append("-thumb")
        env = dict(os.environ, LM_LICENSE_FILE=str(cw / "license.dat"))
        subprocess.run([str(cw / mw_version(source.name) / "mwccarm.exe"), *flags, "-c", str(source), "-o", str(output)],
                       env=env, check=True,capture_output=quiet)
        return output
    zig = ROOT / "tools/python/ziglang/zig.exe"
    target = ("thumb" if mode == "thumb" else "arm") + "-freestanding-eabi"
    subprocess.run([str(zig), "cc", "-target", target, "-mcpu=arm946e_s", "-O2", "-ffreestanding",
                    "-fno-stack-protector", "-fno-strict-aliasing", "-ffunction-sections", "-g0",
                    "-c", str(source), "-o", str(output)], check=True,capture_output=quiet)
    return output

def functions_in_object(path):
    result = {}
    with path.open("rb") as f:
        elf = ELFFile(f)
        reloc = {s["sh_info"] for s in elf.iter_sections()
                 if s["sh_type"] in ("SHT_REL", "SHT_RELA") and s.num_relocations()}
        for sym in elf.get_section_by_name(".symtab").iter_symbols():
            idx = sym["st_shndx"]
            if sym["st_info"]["type"] == "STT_FUNC" and idx not in reloc:
                start = sym["st_value"] & ~1
                result[sym.name] = elf.get_section(idx).data()[start:start + sym["st_size"]]
    return result

class LocalData(str):
    """A relocation target defined in the compiled file's own data (.rodata/.data).

    Compares and behaves exactly like the symbol name ("@11", ".rodata", ...),
    so every existing use of the name is unchanged, but also carries the bytes
    the object holds at the referenced offset, with the address of each pointer
    already filled in (absolute_pointers). resolve_at only uses them when
    given retail memory, to check the retail word points at identical bytes.

    `gaps` are the (start, end) parts of the data that a source leaves open
    (OPEN_DATA); they are not compared."""
    def __new__(cls, name, data, gaps=()):
        value = super().__new__(cls, name)
        value.data = data
        value.gaps = tuple(gaps)
        return value

    def __reduce__(self):
        return LocalData, (str(self), self.data, self.gaps)

    def matches(self, retail):
        """Whether retail holds these bytes, outside the gaps."""
        if retail is None or len(retail) != len(self.data):
            return False
        at = 0
        for start, end in (*self.gaps, (len(self.data),) * 2):
            if retail[at:start] != self.data[at:start]:
                return False
            at = max(at, end)
        return True

# Arrays that keep the place of member-pointer literals of other functions in
# CodeWarrior's table of a whole source file, where the function's own are not
# next to each other (scripts/literal_pool.py). The source makes no statement
# about what is there, so these words are left out of the comparison.
OPEN_DATA = re.compile(r"sOtherLiterals\d+")

# target_<address>, or a member function of that name (_ZN5Scene15target_0203f0acEv):
# how a source names a retail function whose address it only stores.
POINTER_TARGET = re.compile(r"(?:_ZNK?(?:\d+\w+?)?15)?target_([0-9a-f]{8})(?:E\w*)?")

def absolute_pointers(data, start, pointers):
    """data with its relocations [(offset, type, symbol name, addend)] applied for
    absolute addresses, or None if one names no address."""
    code = bytearray(data)
    for offset, kind, symbol, addend in pointers:
        target = POINTER_TARGET.fullmatch(symbol)
        at = offset - start
        if kind != 2 or not target or not 0 <= at <= len(code) - 4:
            return None
        struct.pack_into("<I", code, at, int(target[1], 16) + addend & 0xffffffff)
    return bytes(code)

def local_data_targets(elf, symbols, text_sections):
    """Map (symbol index, addend) of code relocations into the file's own initialised,
    non-executable sections to the bytes referenced there. The extent runs to the next
    offset any code relocation references in that section (or the section end), at
    least 4 bytes, and covers the whole referenced object. Pointers in a region
    (tables of functions, CodeWarrior's pool of member-pointer literals) count with
    the address their symbol names; a region with any other pointer is left out,
    since its bytes prove nothing. So is one that is all OPEN_DATA."""
    refs, data_relocs = {}, {}
    opened = {}
    for sym in symbols:
        if isinstance(sym["st_shndx"],int) and OPEN_DATA.fullmatch(sym.name):
            opened.setdefault(sym["st_shndx"],[]).append((sym["st_value"], sym["st_value"] + sym["st_size"]))
    for section in elf.iter_sections():
        if section["sh_type"] not in ("SHT_RELA","SHT_REL"):
            continue
        target = section["sh_info"]
        for r in section.iter_relocations():
            if target in text_sections:
                if r["r_info_type"] != 2:  # only R_ARM_ABS32 literal words
                    continue
                sym = symbols[r["r_info_sym"]]
                if section["sh_type"] == "SHT_RELA":
                    addend = r["r_addend"]
                else:
                    word = int.from_bytes(elf.get_section(target).data()[r["r_offset"]:r["r_offset"]+4],"little")
                    addend = (word ^ 0x80000000)-0x80000000
                if isinstance(sym["st_shndx"],int):
                    refs.setdefault(sym["st_shndx"],set()).add(sym["st_value"]+addend)
            else:
                data_relocs.setdefault(target,[]).append((r["r_offset"], r["r_info_type"],
                    symbols[r["r_info_sym"]].name, r["r_addend"] if section["sh_type"] == "SHT_RELA" else None))
    result = {}
    for index, sym in enumerate(symbols):
        idx = sym["st_shndx"]
        if not isinstance(idx,int) or idx in text_sections or idx not in refs:
            continue
        section = elf.get_section(idx)
        if section["sh_type"] != "SHT_PROGBITS" or section["sh_flags"] & 4:  # SHF_EXECINSTR
            continue
        data = section.data()
        for offset in refs[idx]:
            start = offset
            if not sym["st_value"] <= start < len(data):
                continue
            end = min([o for o in refs[idx] if o > start] + [len(data)])
            if sym["st_info"]["type"] == "STT_OBJECT":
                end = max(end, sym["st_value"] + sym["st_size"])
            end = min(len(data), max(end, start + 4))
            pointers = [p for p in data_relocs.get(idx,[]) if start - 3 <= p[0] < end]
            held = data[start:end]
            if pointers:
                held = None if any(p[3] is None for p in pointers) else absolute_pointers(held, start, pointers)
            gaps = sorted((max(a, start) - start, min(b, end) - start) for a, b in opened.get(idx,[]) if a < end and b > start)
            if held is not None and sum(b - a for a, b in gaps) < len(held):
                result[index, offset - sym["st_value"]] = held, gaps
    return result

def own_variables(elf, symbols):
    """{index of a .bss section: retail address of its start}, for a source that defines
    its static variables itself (`static int x = 0;`), because CodeWarrior then reaches
    all of them through one base address. Only if every variable of the section is named
    by its retail address (target_<address>) and all of them lie as far apart as in retail."""
    starts = {}
    for sym in symbols:
        idx = sym["st_shndx"]
        if not isinstance(idx,int) or not sym["st_size"] or elf.get_section(idx)["sh_type"] != "SHT_NOBITS":
            continue
        address = re.fullmatch(r"target_([0-9a-f]{8})(?:_a\d+)?", sym.name)
        starts.setdefault(idx,set()).add(int(address[1],16) - sym["st_value"] if address else None)
    return {idx: next(iter(found)) for idx, found in starts.items() if len(found) == 1 and None not in found}

def address_functions(path):
    """Extract Metrowerks code plus explicit call/address relocations."""
    result = {}
    with path.open("rb") as f:
        elf = ELFFile(f)
        symbols = list(elf.get_section_by_name(".symtab").iter_symbols())
        text_sections={s["st_shndx"] for s in symbols if s["st_info"]["type"]=="STT_FUNC"}
        local = local_data_targets(elf, symbols, text_sections)
        own = own_variables(elf, symbols)
        def name(index, addend):
            if symbols[index]["st_info"]["type"] == "STT_SECTION" and symbols[index]["st_shndx"] in own:
                return f"target_{own[symbols[index]['st_shndx']]:08x}"
            sym = symbols[index].name
            return LocalData(sym, *local[index, addend]) if (index, addend) in local else sym
        relocs = {}
        for section in elf.iter_sections():
            if section["sh_type"] not in ("SHT_RELA","SHT_REL") or section["sh_info"] not in text_sections:
                continue
            if section["sh_type"] == "SHT_RELA":
                relocs[section["sh_info"]] = [(r["r_offset"],r["r_info_type"],
                    name(r["r_info_sym"],r["r_addend"]) if r["r_info_type"]==2 else symbols[r["r_info_sym"]].name,
                    r["r_addend"]) for r in section.iter_relocations()]
            else:
                # Clang emits ARM ELF REL. The signed branch addend lives in the instruction.
                raw=elf.get_section(section["sh_info"]).data()
                records=[]
                for r in section.iter_relocations():
                    off,kind=r["r_offset"],r["r_info_type"]
                    word=int.from_bytes(raw[off:off+4],"little")
                    if kind in (1,28,29):
                        immediate=word & 0xffffff
                        addend=((immediate ^ 0x800000)-0x800000)*4
                        kind=1
                    elif kind==2:
                        addend=(word ^ 0x80000000)-0x80000000
                    else:
                        # Unsupported implicit addends are never eligible for a match.
                        kind,addend=-1,0
                    records.append((off,kind,name(r["r_info_sym"],addend) if kind==2 else symbols[r["r_info_sym"]].name,addend))
                relocs[section["sh_info"]]=records
        for sym in symbols:
            idx = sym["st_shndx"]
            if sym["st_info"]["type"] != "STT_FUNC" or not sym["st_size"] or not isinstance(idx,int):
                continue
            off = sym["st_value"] & ~1
            length = sym["st_size"]
            data = elf.get_section(idx).data()[off:off+length]
            result[sym.name] = data, [(o-off,k,t,a) for o,k,t,a in relocs.get(idx,[]) if off <= o < off+length]
    return result

def module_memory(part):
    """Read retail bytes of one module (anything with .base and .data), or None outside it."""
    def read(address, size):
        start = address - part.base
        return bytes(part.data[start:start+size]) if 0 <= start and start+size <= len(part.data) else None
    return read

def resolve_at(obj, address, memory=None, origin=None):
    """Relocate a function's code to address. memory(address, size) reads the retail
    module and origin is the retail function address (default: address); with them a
    literal word pointing at the file's own data (LocalData) resolves to the retail
    word at the same position, but only if retail holds identical bytes there."""
    data, relocs = obj
    code = bytearray(data)
    for off, kind, symbol, addend in relocs:
        target_name=re.fullmatch(r"target_([0-9a-f]{8})(?:_a\d+)?(?:_pair)?",symbol)
        if not target_name and kind == 2 and memory and isinstance(symbol, LocalData):
            word = memory((address if origin is None else origin) + off, 4)
            pointer = word and struct.unpack("<I", word)[0]
            if not pointer or not symbol.matches(memory(pointer, len(symbol.data))):
                return None
            struct.pack_into("<I", code, off, pointer)
            continue
        if not target_name:
            return None
        target = int(target_name[1],16)
        value = target + addend
        if kind == 1:
            delta = (value & ~1) - (address+off)
            if not -(1<<25) <= delta < (1<<25):
                return None
            word = struct.unpack_from("<I",code,off)[0]
            opcode = word & 0xff000000
            if target & 1:
                if opcode != 0xeb000000:
                    return None
                opcode = 0xfa000000 | ((delta & 2)<<23)
            elif delta & 3:
                return None
            value = opcode | ((delta>>2) & 0xffffff)
        elif kind == 10:
            # Thumb-1 BL / BLX encodes a signed 23-bit displacement in two halfwords.
            pc = address + off
            if not target & 1:
                pc &= ~3
            delta = ((target & ~1) + addend) - pc
            if delta & 1 or not -(1<<22) <= delta < (1<<22):
                return None
            low = 0xf800 if target & 1 else 0xe800
            struct.pack_into("<HH",code,off,0xf000|((delta>>12)&0x7ff),low|((delta>>1)&0x7ff))
            continue
        elif kind != 2:
            return None
        struct.pack_into("<I",code,off,value & 0xffffffff)
    return bytes(code)

def rom_offsets(rom, parts):
    arm9, _, _, length = struct.unpack_from("<4I", rom, 0x20)
    fat = struct.unpack_from("<I", rom, 0x48)[0]
    ovtable, ovsize = struct.unpack_from("<II", rom, 0x50)
    result = {"main":arm9}
    for i in range(ovtable, ovtable + ovsize, 32):
        overlay, _, _, _, _, _, file_id, _ = struct.unpack_from("<8I", rom, i)
        result[f"ov{overlay:03}"] = struct.unpack_from("<I", rom, fat + file_id * 8)[0]
    for name in ("itcm","dtcm"):
        block = parts[name].data
        offset = rom.find(block, arm9, arm9 + length)
        if offset >= 0 and rom.find(block, offset + 1, arm9 + length) < 0:
            result[name] = offset
    return result

@lru_cache(maxsize=None)
def header_includes(path):
    """(contents, included headers) of one header; the headers are None when
    one of them can't be told from the text (another folder, a computed
    include, use of the date)."""
    data = path.read_bytes()
    return data, include_paths(data, path.parent)

def include_paths(source, folder):
    if re.search(rb"\b__(?:DATE|TIME|TIMESTAMP)__\b", source):
        return None
    found = []
    for line in re.findall(rb"(?m)^[ \t]*#[ \t]*(?:include|import)\b[^\n]*", source):
        name = re.match(rb'[ \t]*#[ \t]*include[ \t]+"([\w./]+)"', line)
        places = [folder / name[1].decode(), ROOT / "include" / name[1].decode()] if name else []
        path = next((p for p in places if p.is_file()), None)
        if path is None:
            return None
        found.append(path)
    return found

def included_headers(source, folder):
    """Contents of every header `source` includes, directly or not, for the
    cache key (None if one is unknown: the source is then always compiled)."""
    waiting, seen = include_paths(source, folder), {}
    if waiting is None:
        return None
    while waiting:
        path = waiting.pop()
        if path not in seen:
            data, inner = header_includes(path)
            if inner is None:
                return None
            seen[path] = data
            waiting.extend(inner)
    digest = hashlib.sha256()
    for path in sorted(seen):
        digest.update(str(path.relative_to(ROOT)).encode() + b"\0" + seen[path] + b"\0")
    return digest.digest()

def compile_catalog(out,include_transfers=True):
    functions = {}
    addressed = {}
    # src/_older holds superseded versions that no build uses.
    # Each source is compiled as the copy src_layout.build_copy writes under its
    # build name, so the names below are build names.
    from src_layout import build_copy
    paths = [build_copy(path) for path in sorted(path for path in (ROOT / "src").rglob("*") if path.suffix in (".c", ".cpp")
             and "_older" not in path.relative_to(ROOT / "src").parts)]
    assert len(paths)==len({p.stem for p in paths})
    # Generated CodeWarrior translation units are self-contained. Hash both
    # the build inputs and the resulting ELF before reusing a previous object.
    cache_file=out/"compile-cache.json"
    old=json.loads(cache_file.read_text()) if cache_file.is_file() else {}
    updated={}
    versions={mw_version(p.name) for p in paths if p.name.startswith("mw_")}
    fingerprints={}
    for version in versions:
        folder=ROOT/"tools/cw/mwccarm"/version
        digest=hashlib.sha256(Path(__file__).read_bytes())
        for binary in [folder/"mwccarm.exe",*sorted(folder.glob("*.dll"))]:
            digest.update(binary.read_bytes())
        fingerprints[version]=digest.digest()
    def compile_one(path):
        mode = path.stem.rsplit("_", 1)[-1]
        if mode not in ("arm","thumb"):
            raise ValueError(path)
        obj=out/(path.stem+".o")
        source=path.read_bytes()
        previous=old.get(path.name,[])
        headers=included_headers(source, path.parent) if path.name.startswith("mw_") else None
        cacheable=headers is not None
        if cacheable:
            key=hashlib.sha256(fingerprints[mw_version(path.name)]+path.name.encode()+source+headers).hexdigest()
        if not (cacheable and len(previous)==2 and previous[0]==key and obj.is_file()
                and hashlib.sha256(obj.read_bytes()).hexdigest()==previous[1]):
            compile_c(path, mode, obj)
        if cacheable:
            updated[path.name]=[key,hashlib.sha256(obj.read_bytes()).hexdigest()]
        if path.name == "mw_calls_array_exception_handlers_arm.cpp":
            from exception_ranges import compiled_ranges
            return {}, compiled_ranges(obj)
        if path.name.startswith("mw_calls_static_") and "_globalinit_" in path.name:
            from static_tables import compiled_initializer,initializer_name,verify_table_data
            selected=compiled_initializer(obj)
            if selected is None or not verify_table_data(obj,initializer_name(path)):
                raise ValueError(f"Cannot verify generated initializer tables in {path}")
            return {},{initializer_name(path):selected}
        if path.name.startswith(("mw_calls","clang_calls")):
            from runtime_calls import bind_runtime
            return {}, {n:bind_runtime(n,o) for n,o in address_functions(obj).items()}
        return functions_in_object(obj), {}
    with ThreadPoolExecutor(6) as pool:
        for plain, relocated in pool.map(compile_one, paths):
            functions.update(plain)
            addressed.update(relocated)
    cache_file.with_suffix(".tmp").write_text(json.dumps(updated))
    cache_file.with_suffix(".tmp").replace(cache_file)
    from sdk_matches import compile_matched
    addressed.update(compile_matched())
    if include_transfers:
        from transfer_matches import aliases
        addressed.update(aliases(functions,addressed))
    return functions, addressed

def match_rows():
    rows = []
    for path in sorted((ROOT / "data/matches").glob("*_matches.tsv")):
        with path.open(newline="") as f:
            rows.extend(csv.DictReader(f, delimiter="\t"))
    return rows

def verify(write_rom,catalog=None,rows=None,regions=None):
    # VERIFY_OUT keeps a check run from replacing the objects same_code.py
    # compares against.
    out = ROOT / os.environ.get("VERIFY_OUT", "build/matching")
    out.mkdir(parents=True, exist_ok=True)
    if rows is None:
        rows=match_rows()
    functions, addressed = catalog if catalog is not None else compile_catalog(out)
    stats = {}
    for region in regions or HASHES:
        expected_hash=HASHES[region]
        rom = bytearray((ROOT / "orig" / region / "game.nds").read_bytes())
        assert hashlib.sha256(rom).hexdigest() == expected_hash, f"Wrong {region} input ROM"
        parts = {m.name:m for m in modules(region)}
        offsets = rom_offsets(rom, parts)
        # Functions are identified by address; names in symbols.txt may be refined later.
        extents = {(m.name, a, mode, size): n for m in parts.values() for n,mode,size,a in m.symbols}
        count = total = stubs = 0
        claimed = {}
        for row in rows:
            if row["region"] != region:
                continue
            name, addr = row["module"], int(row["address"], 16)
            size = int(row["size"])
            assert (name,addr,row["mode"],size) in extents, row
            row["symbol"] = extents[(name,addr,row["mode"],size)]
            impl = row["implementation"]
            data = resolve_at(addressed[impl],addr,module_memory(parts[name])) if impl in addressed else functions[impl]
            offset = offsets[name] + addr - parts[name].base
            assert len(data) == size and rom[offset:offset+size] == data, row
            claimed.setdefault(name, []).append((addr, addr+size))
            rom[offset:offset+size] = data
            count += 1
            total += size
            stubs += data in (bytes.fromhex("1eff2fe1"), bytes.fromhex("7047"))
        for ranges in claimed.values():
            ranges.sort()
            assert all(a[1] <= b[0] for a,b in zip(ranges,ranges[1:])), "Overlapping ranges"
        assert hashlib.sha256(rom).hexdigest() == expected_hash
        if write_rom:
            (out / (region + ".nds")).write_bytes(rom)
        stats[region] = dict(matched_functions=count, matched_bytes=total, return_stubs=stubs,
                             detected_functions=len(extents), sha256=expected_hash)
        denominator = 0
        for part in parts.values():
            end = 0
            for start,length in sorted((a,s) for _,_,s,a in part.symbols):
                denominator += max(0,start+length-max(start,end))
                end = max(end,start+length)
        stats[region]["detected_function_bytes"] = denominator
        stats[region]["byte_coverage_percent"] = round(100*total/denominator,5)
    progress=out / "progress.json"
    previous=json.loads(progress.read_text()) if regions and progress.exists() else {}
    progress.write_text(json.dumps({**previous,**stats}, indent=2) + "\n")
    print(json.dumps(stats, indent=2))
    return (functions,addressed),rows

if __name__ == "__main__":
    p = argparse.ArgumentParser()
    p.add_argument("--write-rom", action="store_true")
    verify(p.parse_args().write_rom)
