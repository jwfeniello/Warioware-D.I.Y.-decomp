"""Write the member-pointer literals a source file holds before a function's own.

usage: python scripts/literal_pool.py SOURCE MODULE POOL COUNT [--skip N]

CodeWarrior keeps every `&Scene::Method` of a source file in one table in
.data, eight bytes per use, in the order it meets them. The scenes' "callback"
and "step" tables (gCenterSteps, gMakerCallbacks, gShelfHandlers, ...) are such
tables. A function that takes its callbacks as literals is only byte-exact when
they land at the retail offset, so its source needs the literals of the
functions before it as well.

This prints them, read from retail: COUNT entries of the table at POOL (hex)
in MODULE (USA), as a static table that stands in front of the function's own
literals, and adds the link names to SOURCE's rows in data/link_names.tsv.
Paste the text above the function. --skip N leaves room for N entries before
POOL: the code reaches a table through one address per 4 KiB, so only the page
the function's literals are in has to be right (and verify.py checks it, with
the address of every entry).
"""
import argparse
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import differential
import src_layout
from modules import modules


def entries(module, pool, count):
    raw = differential.image_bytes(module, pool, count * 8)
    return list(struct.iter_unpack("<Ii", raw))


def block(module, pool, count, skip=0):
    """(text, {readable name: link name}) of the table."""
    names = {}
    for part in modules("usa"):
        if part.name in (module, "main", "itcm"):
            for name, mode, _, address in part.symbols:
                names[address | (mode == "thumb")] = name
    held = entries(module, pool, count)
    links, used = {}, []
    for address, adjustment in held:
        if adjustment:
            raise ValueError(f"entry with an adjustment ({address:x}, {adjustment}): not a plain member pointer")
        name = names.get(address, f"target_{address:08x}")
        if not name.isidentifier():
            name = f"target_{address:08x}"
        used.append(name)
        if not name.startswith("target_"):
            links[name] = f"target_{address:08x}"

    def wrap(items, end):
        lines, line = [], "   "
        for i, item in enumerate(items):
            item += end if i == len(items) - 1 else ","
            if len(line) + len(item) > 98:
                lines.append(line)
                line = "   "
            line += " " + item
        return "\n".join(lines + [line])

    text = "/* The member-pointer literals of the file's functions before this one\n" \
           " * (scripts/literal_pool.py): they put this function's own at their offset. */\n"
    if skip:
        text += f"static int sEarlierPages[{skip * 2}] = {{1}};\nstatic int *GetEarlierPages() {{ return sEarlierPages; }}\n"
    text += "struct EarlierMethods {\n  void\n" + wrap([n + "()" for n in dict.fromkeys(used)], ";") + "\n};\n"
    text += f"static void (EarlierMethods::*sEarlierLiterals[{count}])() = {{\n" \
        + wrap(["&EarlierMethods::" + n for n in used], "};") + "\n" \
        "static void *GetEarlierLiterals() { return sEarlierLiterals; }\n"
    return text, links


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("source")
    ap.add_argument("module")
    ap.add_argument("pool", type=lambda x: int(x, 16))
    ap.add_argument("count", type=int)
    ap.add_argument("--skip", type=int, default=0)
    args = ap.parse_args()
    text, links = block(args.module, args.pool, args.count, args.skip)
    build_names, names, rows = src_layout._tables()
    source = src_layout.relative(Path(args.source))
    known = dict(rows.get(source, []))
    rows = {k: list(v) for k, v in rows.items()}
    rows[source] = list({**known, **links}.items())
    src_layout.write_tables(build_names, rows)
    print(text)


if __name__ == "__main__":
    main()
