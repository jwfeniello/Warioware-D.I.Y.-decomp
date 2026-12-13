"""Remove unused declarations from generated sources.

The generators put a long shared prelude in every file: typedefs, helper
macros, struct layouts and prototypes for many functions, most of which a
given file never uses.  This removes top-level declarations whose names
appear nowhere else in the file, repeating until nothing more goes, and then
checks with the compiler that every function still compiles to the same code
(scripts/same_code.py).  A file whose code changes is put back.

Only declarations are removed: #define, typedef, struct/union/enum/class
definitions, prototypes, extern variables and unused static inline helpers.
Function definitions, variable definitions and other directives stay.

    python scripts/trim_prelude.py [--module ov018] [--jobs 4] [paths...]
"""
import argparse
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from source_names import BEGIN, END, load_symbols, apply as apply_names, link_view

ROOT = Path(__file__).resolve().parents[1]
IDENT = re.compile(r"[A-Za-z_]\w*")
KEYWORDS = set("""auto break case char const continue default do double else enum extern float for goto if inline
int long register restrict return short signed sizeof static struct switch typedef union unsigned void volatile while
class public private protected virtual operator template typename namespace using friend bool true false this new
delete _Bool __attribute__ __inline asm""".split())


def chunks(text):
    """Split source text into top-level pieces: (kind, text) with kind 'pp' for a
    preprocessor line, 'code' for a declaration or definition, 'space' otherwise."""
    out, i, n = [], 0, len(text)
    start = 0
    depth = 0
    linkage = []  # depth at which each extern "C" { / namespace { opened

    def emit(kind, end):
        nonlocal start
        if end > start:
            out.append((kind, text[start:end]))
        start = end

    while i < n:
        c = text[i]
        if c == "#" and depth == 0 and text[start:i].strip() == "":
            emit("space", i)
            j = i
            while True:
                e = text.find("\n", j)
                if e < 0:
                    e = n
                    break
                if text[e - 1] == "\\" or (text[e - 1] == "\r" and text[e - 2] == "\\"):
                    j = e + 1
                    continue
                e += 1
                break
            i = e
            emit("pp", i)
            continue
        if text.startswith("/*", i):
            e = text.find("*/", i + 2)
            i = n if e < 0 else e + 2
            continue
        if text.startswith("//", i):
            e = text.find("\n", i)
            i = n if e < 0 else e
            continue
        if c in "\"'":
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == "\\" else 1
            i = j + 1
            continue
        if c == "{":
            head = text[start:i]
            if depth == len(linkage) and re.fullmatch(r'\s*(extern\s+"C"|namespace(\s+\w+)?)\s*', head):
                linkage.append(depth)
                i += 1
                emit("open", i)
                continue
            depth += 1
        elif c == "}":
            if linkage and depth == linkage[-1]:
                emit("code" if text[start:i].strip() else "space", i)
                linkage.pop()
                i += 1
                emit("close", i)
                continue
            depth -= 1
            if depth == len(linkage):
                # End of a function body or of a struct whose ';' follows.
                rest = text[i + 1:]
                m = re.match(r"\s*(\w[\w\s,*\[\]]*)?;", rest)
                if m and not re.search(r"\)\s*(const\s*)?$", text[start:text.find("{", start)]):
                    i += 1 + m.end()
                else:
                    i += 1
                emit("code", i)
                continue
        elif c == ";" and depth == len(linkage):
            i += 1
            emit("code", i)
            continue
        i += 1
    emit("space" if not text[start:].strip() else "code", n)
    return out


def strip_comments(s):
    s = re.sub(r"/\*.*?\*/", " ", s, flags=re.S)
    return re.sub(r"//[^\n]*", " ", s)


def defined_names(kind, piece):
    """Names a removable piece defines, or None if the piece must stay."""
    s = strip_comments(piece).strip()
    if kind == "pp":
        m = re.match(r"#\s*define\s+(\w+)", s)
        return {m.group(1)} if m else None
    if kind != "code" or not s:
        return None
    if s.startswith("typedef"):
        body = re.sub(r"\{.*\}", " { } ", s, flags=re.S)
        names = set()
        m = re.match(r"typedef\s+(?:struct|union|enum|class)\s+(\w+)", body)
        if m:
            names.add(m.group(1))
        m = re.search(r"\(\s*\*\s*(\w+)\s*\)", body)
        if m:
            names.add(m.group(1))
        else:
            for part in body.rstrip(";").split("}")[-1].split(","):
                ids = [t for t in IDENT.findall(re.sub(r"\[.*?\]|\(.*\)", "", part)) if t not in KEYWORDS]
                if ids:
                    names.add(ids[-1])
        if re.search(r"\benum\b", body):
            names |= enumerators(s)
        return names or None
    m = re.match(r"(?:typedef\s+)?(struct|union|enum|class)\s+(\w+)\s*(?::[^{;]*)?(\{|;)", s)
    if m and s.rstrip().endswith(";"):
        tail = s[s.rfind("}") + 1:] if "}" in s else ""
        if IDENT.search(tail.replace(";", "")):
            return None  # struct X {...} variable;
        names = {m.group(2)}
        if m.group(1) == "enum":
            names |= enumerators(s)
        return names
    if "{" in s:
        # Only unused static inline helpers among definitions.
        if re.match(r"static\s+(__)?inline\b", s):
            m = re.search(r"(\w+)\s*\([^()]*\)\s*\{", s)
            return {m.group(1)} if m else None
        return None
    if "=" in s:
        return None
    flat = re.sub(r"\s+", " ", s)
    if re.match(r'extern "C" ', flat):
        flat = flat[len('extern "C" '):]
    m = re.match(r"(?:extern |static )?[\w\s\*&:<>,]*?(\w+)\s*\((?:[^()]|\([^()]*\))*\)\s*(?:const\s*)?;$", flat)
    if m and m.group(1) not in KEYWORDS:
        return {m.group(1)}
    if flat.startswith("extern "):
        m = re.match(r"extern [\w\s\*:]*?(\w+)\s*(\[[^\]]*\])*\s*;$", flat)
        if m:
            return {m.group(1)}
    return None


def enumerators(s):
    m = re.search(r"\{(.*)\}", s, re.S)
    if not m:
        return set()
    return {e.split("=")[0].strip() for e in m.group(1).split(",") if e.split("=")[0].strip()}


def trim(text):
    """Text with unused declarations removed (names block left as is)."""
    block = ""
    m = re.search(re.escape(BEGIN) + r".*?" + re.escape(END) + r"\n", text, re.S)
    if m:
        block, text = m.group(0), text[:m.start()] + "\0BLOCK\0" + text[m.end():]
    pieces = chunks(text)
    names = [defined_names(k, p) if "\0BLOCK\0" not in p else None for k, p in pieces]
    alive = [True] * len(pieces)
    while True:
        counts = {}
        for (k, p), keep in zip(pieces, alive):
            if keep:
                for t in IDENT.findall(strip_comments(p)):
                    counts[t] = counts.get(t, 0) + 1
        removed = False
        for idx, ns in enumerate(names):
            if not alive[idx] or not ns:
                continue
            own = {}
            for t in IDENT.findall(strip_comments(pieces[idx][1])):
                own[t] = own.get(t, 0) + 1
            if all(counts.get(nm, 0) - own.get(nm, 0) == 0 for nm in ns):
                alive[idx] = False
                removed = True
        if not removed:
            break
    out = "".join(p for (k, p), keep in zip(pieces, alive) if keep)
    out = re.sub(r"\n{3,}", "\n\n", out)
    return out.replace("\0BLOCK\0", block)


def process(path, table):
    raw = path.read_bytes()
    text = raw.decode("utf-8", errors="surrogateescape")
    crlf = "\r\n" in text
    text = text.replace("\r\n", "\n")
    try:
        new = trim(text)
    except Exception as e:  # unparseable layout: leave it
        return path, "skip", str(e)
    # The names block is rebuilt so it lists only names still used.
    new, _ = apply_names(link_view(new), table)
    if new == text:
        return path, "unchanged", ""
    before = text.count("\n")
    path.write_bytes(new.encode("utf-8", errors="surrogateescape"))
    r = subprocess.run([sys.executable, str(ROOT / "scripts/same_code.py"), str(path)], capture_output=True, text=True)
    if r.returncode:
        path.write_bytes(raw)
        return path, "reverted", r.stdout.strip()[-200:]
    return path, "trimmed", f"{before} -> {new.count(chr(10))} lines"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--module")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("paths", nargs="*")
    args = ap.parse_args()
    if args.paths:
        files = [Path(p) for p in args.paths]
    else:
        files = [p for p in sorted((ROOT / "src").rglob("*")) if p.suffix in (".c", ".cpp") and "_usa_" in p.name
                 and not p.name.startswith("mw_calls_asm_") and (not args.module or f"_{args.module}_" in p.name)]
    if args.dry_run:
        for p in files:
            t = p.read_text(errors="replace").replace("\r\n", "\n")
            print(p.name, t.count("\n"), "->", trim(t).count("\n"))
        return
    table = load_symbols()
    stats = {}
    with ThreadPoolExecutor(args.jobs) as pool:
        for path, status, note in pool.map(lambda p: process(p, table), files):
            stats[status] = stats.get(status, 0) + 1
            if status in ("reverted", "skip"):
                print(status, path.name, note)
    print(stats)


if __name__ == "__main__":
    main()
