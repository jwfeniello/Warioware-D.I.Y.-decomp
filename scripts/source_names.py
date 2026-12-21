"""Readable names for decompiled sources.

Generated sources call other functions through link names such as
`target_0208b098_a5` (the address, plus an arity suffix that steers the
compiler) and define themselves under names such as `main_02037ebc_usa_ast`.
The verification and port tools resolve those link names, so they stay in
the compiled program.  This script puts the names from the symbol files
(config/usa/arm9/**/symbols.txt) into the source text instead, and records
the link name of each in data/link_names.tsv (scripts/src_layout.py). The
build tools see that as a block at the top of the file:

    /* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
    #define DrawPromptWindowText main_02037ebc_usa_ast
    #define ConstructTextBox target_0208b098_a5
    /* NAMES END */

The preprocessor turns the names back into link names, so the compiled bytes
do not change.  Tools that read source text instead of compiling it call
`link_view(src_layout.link_text(path))` to get the original text back. A file
a matching tool writes still carries the block itself until
`src_layout.py tidy` moves it into the table.

    python scripts/source_names.py apply [--module ov018] [--dry-run] [paths...]
    python scripts/source_names.py check [paths...]   # link_view round trip
"""
import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BEGIN = "/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */"
END = "/* NAMES END */"
BLOCK = re.compile(re.escape(BEGIN) + r"\n(.*?)" + re.escape(END) + r"\n", re.S)
DEFINE = re.compile(r"#define (\w+) (\w+)")

KEYWORDS = set("""auto break case char const continue default do double else enum extern float for goto if
inline int long register restrict return short signed sizeof static struct switch typedef union unsigned void
volatile while asm bool catch class delete false friend mutable namespace new operator private protected public
template this throw true try typename using virtual main""".split())


def link_view(text):
    """Source text with readable names replaced by their link names (block removed)."""
    m = BLOCK.search(text)
    if not m:
        return text
    names = dict(DEFINE.findall(m.group(1)))
    text = text[:m.start()] + text[m.end():]
    if not names:
        return text
    pattern = re.compile(r"\b(" + "|".join(map(re.escape, sorted(names, key=len, reverse=True))) + r")\b")
    return pattern.sub(lambda n: names[n.group(1)], text)


def load_symbols(region="usa"):
    """{module: {address: name}} for every function and variable in the symbol files."""
    base = ROOT / "config" / region / "arm9"
    files = {"main": base / "symbols.txt", "itcm": base / "itcm" / "symbols.txt"}
    for d in sorted((base / "overlays").glob("ov*")):
        files[d.name] = d / "symbols.txt"
    table = {}
    for module, path in files.items():
        names = table.setdefault(module, {})
        for line in path.read_text().splitlines():
            m = re.match(r"(\S+) kind:(?:function\(\w+,size=0x[0-9a-f]+\)|data\S*|bss\S*) addr:0x([0-9a-f]+)", line)
            if m:
                names[int(m.group(2), 16)] = m.group(1)
    return table


def is_placeholder(name):
    return re.match(r"(func|target|data|FUN|sub)_", name) or re.search(r"_usa_", name)


def resolve(table, module, address):
    """Name of the function or variable at address as seen from module, or None if
    unknown or ambiguous.  Thumb function addresses carry bit 0."""
    for a in dict.fromkeys((address, address & ~1)):
        for m in ("main", "itcm", module):
            if a in table.get(m, {}):
                return table[m][a]
        found = [names[a] for m, names in table.items() if m.startswith("ov") and a in names]
        if found:
            return found[0] if len(found) == 1 else None
    return None


def apply(text, table):
    """Return (new text, number of names) for one source, or (text, 0) if nothing applies."""
    if BEGIN in text:
        text = link_view(text)
    impls = re.findall(r"\b((main|itcm|ov\d{3})_([0-9a-f]{8})_usa\w*)\s*\(", text)
    modules = {m for _, m, _ in impls}
    if len(modules) != 1:
        return text, 0
    module = modules.pop()
    tokens = set(re.findall(r"\b\w+\b", text))
    chosen = {}    # readable -> link
    by_address = {}  # address -> readable
    # A link name the source redefines by hand (to give a header's variable
    # another type) must stay as it is.
    by_hand = set(re.findall(r"(?m)^\s*#\s*(?:define|undef)\s+(target_\w+)", text))

    def take(link, address):
        name = None if link in by_hand else resolve(table, module, address)
        if (not name or is_placeholder(name) or name in tokens or name in KEYWORDS
                or not re.fullmatch(r"[A-Za-z_]\w*", name)):
            return
        if name in chosen or address in by_address:
            return
        chosen[name] = link
        by_address[address] = name

    for impl, _, addr in dict.fromkeys(impls):
        take(impl, int(addr, 16))
    # The most used variant of each target gets the name; others keep the link name.
    counts = {}
    for link, addr in re.findall(r"\b(target_([0-9a-f]{8})(?:_a\d+)?)\b", text):
        counts[(link, addr)] = counts.get((link, addr), 0) + 1
    for (link, addr), _ in sorted(counts.items(), key=lambda kv: -kv[1]):
        take(link, int(addr, 16))
    if not chosen:
        return text, 0
    links = {v: k for k, v in chosen.items()}
    pattern = re.compile(r"\b(" + "|".join(map(re.escape, sorted(links, key=len, reverse=True))) + r")\b")
    body = pattern.sub(lambda n: links[n.group(1)], text)
    # Struct tags derived from a callee (Data_func_<addr>_argN) take its name too.
    def tag(m):
        name = by_address.get(int(m.group(1), 16))
        new = f"Data_{name}_{m.group(2)}" if name else None
        return new if new and new not in tokens else m.group(0)
    body = re.sub(r"\bData_func_([0-9a-f]{8})_(\w+?)\b", tag, body)
    block = BEGIN + "\n" + "".join(f"#define {k} {v}\n" for k, v in chosen.items()) + END + "\n"
    # A byte order mark stays first; the block goes after the leading comment
    # line, if any, before any code.
    bom = "﻿" if body.startswith("﻿") else ""
    body = body[len(bom):]
    first, sep, rest = body.partition("\n")
    if first.startswith("/*") and first.rstrip().endswith("*/"):
        return bom + first + sep + block + rest, len(chosen)
    return bom + block + body, len(chosen)


def candidates(paths, module):
    from src_layout import build_name
    if paths:
        return [Path(p) for p in paths]
    out = []
    for p in sorted((ROOT / "src").rglob("*")):
        name = build_name(p)
        if p.suffix not in (".c", ".cpp") or "_usa_" not in name or name.startswith("mw_calls_asm_") or "_older" in p.parts:
            continue
        if module and f"_{module}_" not in name:
            continue
        out.append(p)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("command", choices=["apply", "check"])
    ap.add_argument("--module")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("paths", nargs="*")
    args = ap.parse_args()
    files = candidates(args.paths, args.module)
    if args.command == "check":
        bad = 0
        for p in files:
            text = p.read_text(errors="replace")
            if BEGIN in text and BLOCK.search(text) is None:
                print("malformed block:", p)
                bad += 1
        print(f"{len(files)} files checked, {bad} malformed")
        sys.exit(1 if bad else 0)
    import src_layout
    table = load_symbols()
    build, _, links = src_layout._tables()
    links = {k: list(v) for k, v in links.items()}
    changed = total = 0
    for p in files:
        text = src_layout.link_text(p).replace("\r\n", "\n")
        new, n = apply(text, table)
        if n and new != text:
            changed += 1
            total += n
            if args.dry_run:
                continue
            rel = src_layout.relative(p)
            if rel in build:   # registered: the block goes to data/link_names.tsv
                body, names = src_layout.strip_block(new)
                p.write_bytes(body.encode("utf-8", errors="surrogateescape"))
                links[rel] = names
            else:
                p.write_bytes(new.encode("utf-8", errors="surrogateescape"))
    if changed and not args.dry_run:
        src_layout.write_tables(build, links)
    print(f"{changed} of {len(files)} files renamed, {total} names")


if __name__ == "__main__":
    main()
