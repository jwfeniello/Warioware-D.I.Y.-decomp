"""Names for data symbols that the ROM itself explains.

Lists every `data_...` placeholder of the USA symbol files whose contents say
what it is, with a name made from them:

    str_Title_NCLR          a text string (file names, formats, messages)
    vtable_CSprite          a virtual table (its type info names the class)
    typeinfo_CSprite        the C++ type info record, typename_CSprite its name
    SetUpShelf_data_020b800c  anything else that a single function uses
                            (its constant tables, strings and local statics)

Vtables of the same class in several overlays get the overlay as a suffix, and
further ones in one module (construction vtables, secondary bases) the address.

    python scripts/name_data.py            # print "old new" pairs
    python scripts/name_data.py --summary
"""
import argparse
import bisect
import collections
import re
import struct

from modules import ROOT, modules

SYMBOL = re.compile(r"(\S+) kind:(function|data|bss)\S* addr:0x([0-9a-f]+)")
RELOC = re.compile(r"from:0x([0-9a-f]+) kind:\w+ to:0x([0-9a-f]+)\S*(?: add:\S+)? module:(\S+)")
TYPENAME = re.compile(r"N?(?:\d+[A-Za-z_]\w*)+E?")


def folder(module):
    base = ROOT / "config/usa/arm9"
    return base if module == "main" else base / module if module in ("itcm", "dtcm") else base / "overlays" / module


class Image:
    """Retail memory as one module sees it: itself plus the main binary."""

    def __init__(self):
        self.parts = {m.name: m for m in modules("usa")}
        self.symbols = {}
        for m in self.parts:
            found = map(SYMBOL.match, (folder(m) / "symbols.txt").read_text().splitlines())
            self.symbols[m] = sorted((int(k[3], 16), k[1], k[2]) for k in found if k)
        self.functions = {m: {a for a, _, kind in rows if kind == "function"} for m, rows in self.symbols.items()}

    def read(self, module, address, size):
        for part in (self.parts[module], self.parts["main"]):
            offset = address - part.base
            if 0 <= offset and offset + size <= len(part.data):
                return bytes(part.data[offset:offset + size])
        return None

    def word(self, module, address):
        raw = self.read(module, address, 4)
        return struct.unpack("<I", raw)[0] if raw else None

    def string(self, module, address):
        text = b""
        while len(text) < 200:
            c = self.read(module, address + len(text), 1)
            if not c or c == b"\0":
                break
            text += c
        return text

    def is_function(self, module, address):
        return address is not None and any(address & ~1 in self.functions[m] for m in (module, "main", "itcm"))

    def class_of(self, module, typeinfo, kinds):
        """Class name recorded in the type info record at `typeinfo`, or None."""
        if typeinfo is None or self.word(module, typeinfo) not in kinds:
            return None
        return class_name(self.string(module, self.word(module, typeinfo + 4) or 0))


def class_name(mangled):
    """`CSprite` from `7CSprite`, `CCompany_CSpriteAffine` from `N8CCompany13CSpriteAffineE`."""
    text = mangled.decode("ascii", "replace")
    if not TYPENAME.fullmatch(text):
        return None
    parts, i = [], 1 if text[0] == "N" else 0
    while i < len(text) and text[i].isdigit():
        n = re.match(r"\d+", text[i:])[0]
        i += len(n)
        if i + int(n) > len(text):
            return None
        parts.append(text[i:i + int(n)])
        i += int(n)
    return "_".join(parts) if parts and text[i:] == ("E" if text[0] == "N" else "") else None


def typeinfo_kinds(image):
    """First word of type info records: the vtables of the runtime's __*class_type_info."""
    kinds = collections.Counter()
    for m, rows in image.symbols.items():
        for address, _, kind in rows:
            if kind != "data":
                continue
            name = image.word(m, address + 4)
            if name and class_name(image.string(m, name)) and image.read(m, address, 4):
                kinds[image.word(m, address)] += 1
    return {value for value, n in kinds.items() if n >= 3 and 0x02000000 <= value < 0x02300000}


def string_name(raw):
    if len(raw) < 4 or not all(c in (9, 10, 13) or 32 <= c < 127 for c in raw):
        return None
    text = raw.decode("ascii")
    letters = sum(c.isalnum() for c in text)
    if letters < 3 or letters * 10 < len(text) * 6:
        return None
    short = re.sub(r"[^A-Za-z0-9]+", "_", text).strip("_")
    return "str_" + short[:48].rstrip("_")


def users(image):
    """{(module, address): {(module, function)}} and whether other data refers to it."""
    by, data = collections.defaultdict(set), set()
    for m, rows in image.symbols.items():
        path = folder(m) / "relocs.txt"
        if not path.is_file():
            continue
        starts = [r[0] for r in rows]
        for line in path.read_text().splitlines():
            k = RELOC.match(line)
            if not k:
                continue
            i = bisect.bisect_right(starts, int(k[1], 16)) - 1
            if i < 0:
                continue
            target = k[3]
            over = re.fullmatch(r"overlay\((\d+)\)", target)
            owner = f"ov{int(over[1]):03}" if over else target
            if rows[i][2] == "function":
                by[owner, int(k[2], 16)].add((m, rows[i][1]))
            else:
                data.add((owner, int(k[2], 16)))
    return by, data


def names():
    image = Image()
    kinds = typeinfo_kinds(image)
    by, data = users(image)
    taken = {n for rows in image.symbols.values() for _, n, _ in rows}
    wanted = []
    for m, rows in image.symbols.items():
        for address, old, kind in rows:
            if kind == "function" or not old.startswith("data_"):
                continue
            new = None
            if kind == "data":
                cls = image.class_of(m, address, kinds)
                table = image.class_of(m, image.word(m, address - 4), kinds)
                raw = image.string(m, address)
                if cls:
                    new = "typeinfo_" + cls
                elif table and (image.is_function(m, image.word(m, address)) or image.word(m, address) == 0):
                    new = "vtable_" + table
                elif class_name(raw) and any(image.word(m, a + 4) == address and image.word(m, a) in kinds
                                             for a, _, k in rows if k == "data"):
                    new = "typename_" + class_name(raw)
                else:
                    new = string_name(raw)
            if new is None and len(by[m, address]) == 1 and (m, address) not in data:
                (_, function), = by[m, address]
                if not re.match(r"(func|data)_", function):
                    new = f"{function}_{kind if kind == 'bss' else 'data'}_{address:08x}"
            if new:
                wanted.append((m, address, old, new))
    count = collections.Counter(w[3] for w in wanted)
    modules_of = collections.defaultdict(collections.Counter)
    for m, _, _, new in wanted:
        modules_of[new][m] += 1
    # The longest vtable of a class in a module is the class's own; the others
    # serve a secondary base or a derived class under construction.
    longest = {}
    for m, address, _, new in wanted:
        if new.startswith("vtable_"):
            starts = [r[0] for r in image.symbols[m]]
            following = starts[bisect.bisect_right(starts, address):][:1] or [address]
            longest[new, m] = max(longest.get((new, m), (0, 0)), (following[0] - address, -address))
    for m, address, old, new in wanted:
        if longest.get((new, m), (0, 0))[1] == -address:
            if len(modules_of[new]) > 1 and m != "main":
                new = f"{new}_{m}"
        elif count[new] > 1:
            new = f"{new}_{address:08x}" if modules_of[new][m] > 1 else new if m == "main" else f"{new}_{m}"
        if new in taken:
            new = f"{new}_{address:08x}"
        taken.add(new)
        yield m, address, old, new


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--summary", action="store_true")
    args = ap.parse_args()
    rows = list(names())
    if args.summary:
        kinds = collections.Counter(re.match(r"(str|vtable|typeinfo|typename)_", r[3])[1]
                                    if re.match(r"(str|vtable|typeinfo|typename)_", r[3]) else "used by one function"
                                    for r in rows)
        for kind, n in kinds.most_common():
            print(n, kind)
    else:
        for _, _, old, new in rows:
            print(old, new)


if __name__ == "__main__":
    main()
