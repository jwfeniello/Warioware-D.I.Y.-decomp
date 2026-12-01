"""Write little-endian ARM ELF executables for IDA using region-correct addresses."""
import struct
from modules import ROOT, Module, modules
import yaml

def make_elf(path, segments, entry):
    section_names = bytearray(b"\0")
    symbol_names = bytearray(b"\0")
    def string(table, name):
        offset = len(table)
        table.extend(name.encode() + b"\0")
        return offset

    blob = bytearray(52 + 32 * len(segments))
    sections = [bytes(40)]
    programs = []
    symbols = [bytes(16)]
    def section(name, kind, flags, base, data, size=None, link=0, info=0, align=4, entsize=0):
        blob.extend(bytes(-len(blob) % align))
        offset = len(blob)
        blob.extend(data)
        sections.append(struct.pack("<10I", string(section_names, name), kind, flags, base, offset,
                                    len(data) if size is None else size, link, info, align, entsize))
        return len(sections) - 1, offset

    for seg in segments:
        section_flags = 2 | (1 if seg.flags & 2 else 0) | (4 if seg.flags & 1 else 0)
        idx, offset = section("." + seg.name, 1, section_flags, seg.base, seg.data)
        for name, mode, size, address in seg.symbols:
            symbols.append(struct.pack("<IIIBBH", string(symbol_names, name), address | (mode == "thumb"),
                                       size, 0x12, 0, idx))
        if seg.bss:
            section("." + seg.name + ".bss", 8, 3, seg.base + len(seg.data), b"", seg.bss)
        programs.append(struct.pack("<8I", 1, offset, seg.base, seg.base, len(seg.data),
                                    len(seg.data) + seg.bss, seg.flags, 4))
    names, _ = section(".strtab", 3, 0, 0, symbol_names)
    section(".symtab", 2, 0, 0, b"".join(symbols), link=names, info=1, entsize=16)
    # Include the section-name table's own name in its payload.
    table = bytes(section_names) + b".shstrtab\0"
    idx, _ = section(".shstrtab", 3, 0, 0, table)
    blob.extend(bytes(-len(blob) % 4))
    shoff = len(blob)
    blob.extend(b"".join(sections))
    blob[:52] = struct.pack("<16sHH5I6H", b"\x7fELF\x01\x01\x01", 2, 40, 1, entry, 52, shoff,
                            0x05000000, 52, 32, len(programs), 40, len(sections), idx)
    blob[52:52 + 32 * len(programs)] = b"".join(programs)
    path.write_bytes(blob)

if __name__ == "__main__":
    for region in ("usa", "eur"):
        output = ROOT / "ida" / "elf" / region
        output.mkdir(parents=True, exist_ok=True)
        parts = list(modules(region))
        make_elf(output / "arm9.elf", parts[:3], 0x02000800)
        for part in parts[3:]:
            make_elf(output / (part.name + ".elf"), [part], 0)
        arm7 = ROOT / "extract" / region / "arm7"
        m = yaml.safe_load((arm7 / "arm7.yaml").read_text())
        make_elf(output / "arm7.elf", [Module("arm7", m["base_address"], (arm7 / "arm7.bin").read_bytes(), 0, [])], m["entry_function"])

