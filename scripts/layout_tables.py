"""Rebuild the layout tables whose handlers a static initializer fills in.

usage: python scripts/layout_tables.py usa|eur [--only ov001 ...] [--jobs 5]

Every screen describes its sprites in tables of 0x40-byte layout records
(DisplayLayout, include/wwdiy/display.h). A record names its handlers as
members of the scene, converted to members of the scene's control at 0x38;
CodeWarrior can't do that conversion at compile time, so it writes a function
that fills the handlers in at start-up (__sinit_*). Its code depends on the
whole tables, not only on the records with handlers:

* a record without handlers must leave them out (an explicit 0 is copied from
  the null member pointer at run time);
* every record of a table counts, also the last ones without handlers: the
  size of the object changes the order of the loads and stores;
* a table over 4 KiB is reached through one literal per page, so a literal
  can be the second page of a table that starts 0x1000 lower;
* tables are initialized in source order, which the literal pool and the stack
  slots of the converted pointers show.

The tables come from the retail data, their order and extent from the
initializer and the data symbols. A source is only kept when the compiled
initializer and all table data equal retail byte for byte. Older table files
came from scripts/static_tables.py, which stopped at the last handler.
"""
import argparse
import bisect
import csv
import itertools
import re
import struct
import sys
from concurrent.futures import ThreadPoolExecutor
from functools import lru_cache
from pathlib import Path

from m2c_listings import FUNCTION
from member_initializers import pairs
import src_layout
from modules import ROOT, modules
from runtime_calls import HELPERS
from sdk_matches import COLUMNS, other_claims
from static_tables import compiled_initializer, constant_offsets, verify_table_data
from verify import compile_c, resolve_at

RECORD = 0x40
HANDLERS = 0x18                 # five 8-byte member pointers from here on
WORK = ROOT / "build/layout-tables"
CODE = range(0x01000000, 0x03000000)


@lru_cache(maxsize=None)
def region_modules(region):
    return {m.name: m for m in modules(region)}


@lru_cache(maxsize=None)
def data_symbols(region, module):
    """{address: name} of the module's data symbols (config/<region>)."""
    base = ROOT / "config" / region / "arm9"
    path = base / ("symbols.txt" if module == "main" else f"overlays/{module}/symbols.txt")
    found = re.findall(r"^(\S+) kind:data\S* addr:0x([0-9a-f]+)", path.read_text(encoding="utf-8"), re.M)
    return {int(a, 16): n for n, a in found}


def listing(region, module, name):
    """The disassembly of one function (build/m2c/<region>)."""
    for path in sorted((ROOT / "build/m2c" / region).glob(f"{module}-*.s")):
        text = path.read_text()
        if name in text:
            for m in FUNCTION.finditer(text):
                if m[1] == name:
                    return m[0]
    raise KeyError(name)


class Tables:
    """The records one initializer fills in, grouped into whole tables."""

    def __init__(self, region, module, symbol):
        self.region, self.module = region, region_modules(region)[module]
        name, _, size, self.address = symbol
        self.symbol = name
        start = self.address - self.module.base
        self.wanted = self.module.data[start:start + size]
        records = pairs(listing(region, module, name))
        if not records:
            raise ValueError("not an initializer of member pointers")
        names = data_symbols(region, module)
        marks = sorted(a for a in names if a % 4 == 0)
        self.null = {HELPERS["__ptmf_null"][region == "eur"]}
        pool = min(int(r[2], 16) for r in records if int(r[2], 16) not in self.null)

        def table_start(a):
            while a - 0x1000 in names and not any(a - 0x1000 < m < a for m in marks):
                a -= 0x1000
            return a

        self.pool, self.tables, slot, first = pool, {}, {}, {}
        for i, (dst, off, src, at, adjust, _, _, stack) in enumerate(sorted(records, key=lambda r: r[6])):
            dst, src = int(dst, 16), int(src, 16)
            table = table_start(dst)
            source = None if src in self.null else src + at
            self.tables.setdefault(table, {})[dst - table + off] = (source, adjust)
            first.setdefault(table, i)
            if stack is not None and source is not None:
                slot[table] = max(slot.get(table, -1), stack)
        self.rows = {}
        for table, handlers in self.tables.items():
            last = table + max(handlers) // RECORD * RECORD
            i = bisect.bisect_right(marks, last)
            end = marks[i] if i < len(marks) else self.module.base + len(self.module.data)
            self.rows[table] = max((last - table) // RECORD + 1, (end - table) // RECORD)
        # Later tables convert into lower stack slots; the rest (null
        # pointers, handlers that need no conversion) follow the stores.
        self.slotted = sorted(slot, key=lambda t: -slot[t])
        self.loose = sorted((t for t in self.tables if t not in slot), key=first.get)
        self.first = first
        # The literal pool lists the tables in the order the code first needs them.
        words = struct.unpack(f"<{size // 4}I", self.wanted)
        self.literals = {}
        for i, word in enumerate(words):
            if word in names and table_start(word) in self.tables:
                self.literals.setdefault(table_start(word), i)
        for t in self.tables:
            self.literals.setdefault(t, len(words))

    def module_word(self, address):
        off = address - self.module.base
        return struct.unpack_from("<II", self.module.data, off) if 0 <= off <= len(self.module.data) - 8 else None

    def orders(self):
        """Table orders to try, likeliest first."""
        for place in (self.literals, self.first):
            order = list(self.slotted)
            for t in self.loose:
                i = 0
                while i < len(order) and place[order[i]] < place[t]:
                    i += 1
                order.insert(i, t)
            yield order
        if not self.slotted:
            if len(order) <= 5:
                yield from (list(p) for p in itertools.permutations(order))
            return
        if len(self.loose) == 1:
            for i in range(len(self.slotted) + 1):
                yield self.slotted[:i] + self.loose + self.slotted[i:]
        for t in self.loose if len(self.loose) > 1 else ():
            rest = [x for x in order if x != t]
            for i in range(len(rest) + 1):
                yield rest[:i] + [t] + rest[i:]

    def handlers(self):
        return {s: a for f in self.tables.values() for s, a in f.values() if s is not None}


def identifier(name):
    return re.fullmatch(r"[A-Za-z_]\w*", name) is not None


class Source:
    """Text of the C++ source for one Tables, and the names it uses."""

    def __init__(self, tables):
        self.t = t = tables
        self.names = {}                 # readable -> link name
        self.taken = {}
        functions = {}
        for m in (region_modules(t.region)["main"], t.module):
            functions.update({a: n for n, _, _, a in m.symbols})
        used = t.handlers()
        words = {}
        for a in range(t.pool, max(used) + 8, 8):
            words[a] = t.module_word(a)
        self.methods = {"Scene": {}, "Control": {}}
        self.constants, self.constant_name = {}, {}
        for a, (target, adjust) in words.items():
            kind = "Scene" if used.get(a, -112) else "Control"
            if not adjust and target in CODE:
                method = self.name(functions.get(target & ~1, ""), f"method_{target:08x}")
                self.methods[kind][method] = target
                constant = self.name("on" + method[:1].upper() + method[1:] if not method.startswith("method_") else "",
                                     f"callback_{a:08x}")
                self.constants[a] = f"static const {kind}Handler {constant} = &{kind}::{method};"
            else:
                constant = f"callback_{a:08x}"
                self.constants[a] = f"static const unsigned {constant}[2] = {{0x{target:x}, 0x{adjust:x}}};"
            self.constant_name[a] = constant

    def name(self, readable, link):
        """A readable name for `link` (through the source's name block)."""
        if not readable or not identifier(readable) or re.match(r"func_|sub_|_*sinit", readable):
            return link
        candidate, n = readable, 2
        while self.taken.get(candidate, link) != link:
            candidate, n = f"{readable}_{n}", n + 1
        self.taken[candidate] = link
        self.names[candidate] = link
        return candidate

    def record(self, table, row):
        t, at = self.t, table + row * RECORD
        d = struct.unpack_from("<hhhBB4hihH", t.module.data, at - t.module.base)
        text = (f"{{0x{d[0] & 0xffff:x}, {d[1]}, {d[2]}, {d[3]}, {d[4]}, "
                f"{{{', '.join(map(str, d[5:9]))}}}, {d[9]}, {d[10]}, {d[11]}")
        mine = {(o - row * RECORD - HANDLERS) // 8: v for o, v in t.tables[table].items()
                if row * RECORD <= o < (row + 1) * RECORD}
        tail = struct.unpack_from("<10I", t.module.data, at - t.module.base + HANDLERS)
        if any(tail):
            raise ValueError(f"handler words of record {row} of {table:08x} are not zero in the data")
        for i in range(max(mine) + 1 if mine else 0):
            source, adjust = mine.get(i, (None, 0))
            if source is None:
                text += ", 0"
            elif adjust:
                text += f", static_cast<ControlHandler>({self.constant_name[source]})"
            else:
                text += f", {self.constant_name[source]}"
        return text + "}"

    def text(self, order, sequence=None):
        t = self.t
        label = "main" if t.module.name == "main" else f"overlay {int(t.module.name[2:])}"
        out = [f"""/* The layout tables of {label} whose handlers its static initializer
 * ({t.symbol}) fills in: each record places one sprite and names
 * what runs when it is pressed. Rebuilt from the game's data by
 * scripts/layout_tables.py, which describes how the compiler treats them.
 *
 * The handlers are members of the scene; the sprites call them on the
 * scene's control, 0x38 bytes into it. The compiler converts them at
 * start-up, and that code is the function this file has to match. */"""]
        for kind, head in (("Control", ""), ("Scene", " : SceneBase, Control")):
            if kind == "Scene":
                out.append("struct SceneBase { char reserved[0x38]; };")
            out.append(f"struct {kind}{head} {{")
            out.append("  int state;")
            out += [f"  void {m}();" for m in sorted(self.methods[kind])]
            out.append("};")
        out.append("typedef void (Control::*ControlHandler)();")
        out.append("typedef void (Scene::*SceneHandler)();\n")
        out.append("""/* DisplayLayout (wwdiy/display.h), with typed handlers. */
struct LayoutRecord {
  short target, x, y;
  unsigned char touchWidth, touchHeight;
  short animations[4];
  int hint;
  short pressSound;
  unsigned short pad16;
  ControlHandler press, release, leave, callback84, callback64;
};
""")
        out.append("/* The overlay's member pointer constants, in the order that puts them at\n"
                   " * their retail addresses. Those no table uses belong to the scene's code. */")
        out.append("#pragma force_active on")
        out += [self.constants[a] for a in sequence or sorted(self.constants)]
        out.append("#pragma force_active reset\n")
        symbols = data_symbols(t.region, t.module.name)
        for table in order:
            name = self.name(symbols.get(table, ""), f"target_{table:08x}")
            section = f"TABLE_{table:08x}"
            out.append(f'#pragma define_section {section} ".wwdata.{table:08x}" abs32 RW')
            out.append(f"#pragma section {section} begin")
            out.append(f'extern "C" {{ const LayoutRecord {name}[] = {{')
            out += [f"  {self.record(table, row)}," for row in range(t.rows[table])]
            out.append("}; }")
            out.append(f"#pragma section {section} end\n")
        return "\n".join(out)

    def with_names(self, text):
        from src_layout import insert_block
        used = [(k, v) for k, v in self.names.items() if re.search(rf"\b{re.escape(k)}\b", text)]
        return insert_block(text, used)


def attempt(source, order, implementation, tag):
    """Compile one table order; (text, True) when it equals retail."""
    folder = WORK / tag
    folder.mkdir(parents=True, exist_ok=True)
    path = folder / f"mw_calls_static_{implementation}_arm.cpp"
    addresses, sequence = sorted(source.constants), None
    for _ in range(2):
        text = source.with_names(source.text(order, sequence))
        path.write_text(text, encoding="utf-8")
        obj = compile_c(path, "arm", path.with_suffix(".o"), True)
        outcome = compiled_initializer(obj)
        code = resolve_at(outcome, source.t.address) if outcome else None
        if code == source.t.wanted and verify_table_data(obj, implementation):
            return text, True
        offsets = constant_offsets(obj)
        if sequence or set(offsets) != set(addresses):
            break
        # The compiler emits the constants in an order of its own: declare
        # each where the one that landed on its address stood.
        emitted = sorted(addresses, key=lambda a: offsets[a][1])
        landed = dict(zip(emitted, addresses))
        sequence = [landed[a] for a in addresses]
    return text, False


def solve(task):
    region, module, symbol = task
    implementation = f"{module}_{symbol[3]:08x}_{region}_globalinit"
    try:
        source = Source(Tables(region, module, symbol))
    except (KeyError, ValueError) as error:
        return task, implementation, None, str(error)
    seen = []
    for order in source.t.orders():
        if order in seen:
            continue
        seen.append(order)
        text, exact = attempt(source, order, implementation, implementation)
        if exact:
            return task, implementation, text, f"{len(seen)} order(s) tried"
    return task, implementation, None, f"no exact order among {len(seen)}"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("region", choices=("usa", "eur"))
    ap.add_argument("--only", nargs="+", help="modules to look at")
    ap.add_argument("--jobs", type=int, default=5)
    ap.add_argument("--dry-run", action="store_true", help="solve, but write no source")
    args = ap.parse_args()
    manifest = ROOT / "data/matches" / f"layout_tables_{args.region}_matches.tsv"
    known = other_claims(manifest.name)
    tasks = [(args.region, m.name, s) for m in modules(args.region) for s in m.symbols
             if s[0].startswith("__sinit") and (args.region, m.name, s[3]) not in known
             and (not args.only or m.name in args.only)]
    kept = {}
    if manifest.exists():
        with manifest.open(newline="") as f:
            kept = {r[6]: r for r in list(csv.reader(f, delimiter="\t"))[1:]}
    destination = ROOT / "src" / args.region
    written = {}
    with ThreadPoolExecutor(args.jobs) as pool:
        for (region, module, symbol), implementation, text, note in pool.map(solve, tasks):
            print(module, f"{symbol[3]:08x}", symbol[2], "EXACT" if text else "-", note, flush=True)
            if text and not args.dry_run:
                path = destination / f"mw_calls_static_{implementation}_arm.cpp"
                path.write_text(text, encoding="utf-8", newline="\n")
                written[src_layout.relative(path)] = "layout_tables"
                kept[implementation] = [region, module, symbol[0], hex(symbol[3]), "arm", symbol[2], implementation]
    if not args.dry_run and kept:
        with manifest.open("w", newline="") as f:
            writer = csv.writer(f, delimiter="\t")
            writer.writerow(COLUMNS)
            writer.writerows(kept.values())
        src_layout.tidy(stems=written)


if __name__ == "__main__":
    main()
