"""Verify complete C++ functions and unwind metadata before mapping disassembler labels."""
import struct
from functools import lru_cache

from elftools.elf.elffile import ELFFile
from modules import modules
from sdk_matches import bind, references
from verify import address_functions, resolve_at

UNIT = "mw_calls_array_exception_handlers_arm.cpp"
FUNCTIONS = {
    "destroy_constructed_range": {"usa": 0x020b5f14, "eur": 0x020b6b38},
    "destroy_array": {"usa": 0x020b6020, "eur": 0x020b6c44},
}


@lru_cache(maxsize=2)
def main_module(region):
    return next(m for m in modules(region) if m.name == "main")


def sites():
    for name, locations in FUNCTIONS.items():
        for region, address in locations.items():
            for offset in (0, 72):
                ident = f"main_{address + offset:08x}_{region}_exception_range"
                yield name, region, address, offset, ident


def source_links(path):
    lines = path.read_text().splitlines()
    result = {}
    for name, _, _, offset, ident in sites():
        i = next(i for i, line in enumerate(lines) if "void " + name + "(" in line)
        if offset:
            i = next(j for j in range(i + 1, len(lines)) if "catch (...)" in lines[j])
        result[ident] = path.relative_to(path.parents[2]).as_posix() + "#L" + str(i + 1)
    return result


def compiled_ranges(path):
    objects = address_functions(path)
    results = {}
    with path.open("rb") as stream:
        elf = ELFFile(stream)
        symbols = {s.name: s for s in elf.get_section_by_name(".symtab").iter_symbols()}
        for name, locations in FUNCTIONS.items():
            data, relocs = objects[name]
            info = symbols["@ET@" + name]
            off = info["st_value"]
            table = elf.get_section(info["st_shndx"]).data()[off:off + info["st_size"]]
            for region, address in locations.items():
                part = main_module(region)
                pos = address - part.base
                # The ROM's CodeWarrior exception index gives the real function
                # extent and points to this function's exact catch metadata.
                lookup = struct.pack("<II", address, len(data))
                index = part.data.find(lookup)
                if index < 0 or part.data.find(lookup, index + 1) != -1:
                    raise ValueError(f"Missing unique exception index for {name} in {region}")
                target, = struct.unpack_from("<I", part.data, index + 8)
                et = target - part.base
                if et < 0 or not table or part.data[et:et + len(table)] != table:
                    raise ValueError(f"Exception table mismatch for {name} in {region}")
                bound = bind((data, relocs), address, references(region, "main"))
                if not bound or resolve_at(bound[0], address) != part.data[pos:pos + len(data)]:
                    raise ValueError(f"Complete C++ function mismatch for {name} in {region}")
                labels = sorted((a, size) for _, mode, size, a in part.symbols
                                if address <= a < address + len(data) and mode == "arm")
                if labels != [(address, 72), (address + 72, 20)] or len(data) != 92:
                    raise ValueError(f"Unexpected handler boundaries for {name} in {region}")
                for label, size in labels:
                    offset = label - address
                    refs = [(p - offset, kind, symbol, addend) for p, kind, symbol, addend in bound[0][1]
                            if offset <= p < offset + size]
                    ident = f"main_{label:08x}_{region}_exception_range"
                    results[ident] = data[offset:offset + size], refs
    return results
