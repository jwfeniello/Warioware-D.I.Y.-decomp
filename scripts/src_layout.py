"""Where sources live and the names the build tools know them by.

Sources are in src/<region>/<area>/<file>, grouped by game area: overlays get
a folder named after their screen (USA), main is split by address range, and
drafts that do not match yet go in an `_nonmatching` subfolder of their area.
A file is named after the function it holds (or, for a file holding several,
after what they do), e.g. src/usa/ov012_game_maker/open_maker_part_editor.cpp.

Two tables keep what the build needs and the source text does not show:

* data/sources.tsv gives each file its *build name*, the name the matching
  tools gave it (mw_calls_typed_size_ov012_021e6b84_usa_..._arm.cpp). Parts
  of that name select the compiler, its version and options, and ARM or Thumb
  code (scripts/verify.py compile_c); the `options` column spells them out.
* data/link_names.tsv gives the *link name* behind each readable name in a
  file: a function is defined as `ov012_021e6b84_usa_...` and calls
  `target_0202ea58` (its address), which is what the verification and port
  tools resolve. The source text uses only the readable names.

`build_copy(path)` writes the file the way the tools expect it (under its build
name, with a `#define readable link` block on top, see scripts/source_names.py)
to build/link_src and returns that path; `link_text(path)` gives that text.
Both are what every tool compiles and reads, so readable names and file names
never change a compiled byte.

    python scripts/src_layout.py tidy [--dry-run]
    python scripts/src_layout.py move OLD NEW
    python scripts/src_layout.py check

`tidy` takes in files a matching tool wrote under their build name (anywhere
under src/): it moves the name block into data/link_names.tsv, names the file
after its function, puts it in its area folder and registers it. It also drops
table rows of deleted files and updates the paths in data/functions.tsv and
data/differential_usa.tsv. `move` renames a source and updates the tables.
`check` confirms every source is registered.
src/_older is left alone.
"""
import csv, fnmatch, re, sys
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "src"
SOURCES_TSV = ROOT / "data" / "sources.tsv"
LINKS_TSV = ROOT / "data" / "link_names.tsv"
BUILD_SRC = ROOT / "build" / "link_src"

# USA overlay folders, named after the screen (docs/game_menus.md, game_map.md).
OVERLAYS = {0: "title", 1: "main_menu", 2: "shop", 3: "diy_studio", 4: "company",
            5: "center_transfer", 6: "factory_settings", 7: "record_room", 8: "makermatic",
            9: "message_board", 10: "diy_data", 11: "staff_roll", 12: "game_maker",
            13: "record_maker", 14: "comic_maker", 15: "job_editor", 16: "ship",
            17: "graphics_editor", 18: "music_editor", 19: "microgame_editor",
            20: "microgame_play", 21: "mona_stage", 22: "jimmy_t_stage",
            23: "ashley_stage", 24: "orbulon_stage", 25: "nine_volt_stage",
            26: "tv_stage", 27: "record_dj",
            28: "comic_player", 29: "sales", 30: "network"}

# Main binary folders by address (docs/engine.md and game_map.md).
MAIN = [(0x02000000, "system"), (0x02008000, "graphics"), (0x02010000, "display"),
        (0x02018000, "wireless"), (0x02020000, "wifi"), (0x02026560, "system"),
        (0x02028000, "game_systems"), (0x02038000, "menu_ui"), (0x02048000, "script"),
        (0x02050000, "lib_network"), (0x02088000, "lib_nitro"), (0x020A8000, "lib_c_runtime"),
        (0x020B8000, None)]

NAMED = re.compile(r"_(main|itcm|dtcm|ov\d{3})_([0-9a-f]{8})_(usa|eur)")
DEFINED = re.compile(r"\b(main|itcm|dtcm|ov\d{3})_([0-9a-f]{8})_(usa|eur)_\w*\s*\(")
DEFINITION = re.compile(r"\b((?:main|itcm|dtcm|ov\d{3})_([0-9a-f]{8})_(?:usa|eur)\w*)\s*\(([^;{}]*)\)\s*(?:const\s*)?\{")
BUILD_PREFIXES = ("mw_calls", "clang_calls")


def area(module, address, region="usa"):
    """Folder (relative to src/<region>) for a function of `module` at `address`."""
    if module.startswith("ov"):
        number = int(module[2:])
        return module if region != "usa" else f"{module}_{OVERLAYS[number]}"
    if module != "main":
        return module
    if address is not None:
        for (start, name), (end, _) in zip(MAIN, MAIN[1:]):
            if start <= address < end:
                return "main/" + name
    return "main"


def is_nonmatching(path):
    parts = Path(path).parts
    return "_nonmatching" in parts or "nonmatching" in parts


# --- the two tables ---------------------------------------------------------

def relative(path):
    path = Path(path)
    try:
        return path.resolve().relative_to(ROOT).as_posix()
    except ValueError:
        return path.as_posix()


def _read_tsv(path):
    if not path.exists():
        return []
    with path.open(newline="", encoding="utf-8") as f:
        return list(csv.DictReader(f, delimiter="\t"))


@lru_cache(maxsize=None)
def _tables():
    build = {r["source"]: r["build_name"] for r in _read_tsv(SOURCES_TSV)}
    links = {}
    for r in _read_tsv(LINKS_TSV):
        links.setdefault(r["source"], []).append((r["name"], r["link"]))
    return build, {v: k for k, v in build.items()}, links


def reload():
    _tables.cache_clear()


def build_name(path):
    """The file name the build tools know `path` by (its own name if unregistered)."""
    return _tables()[0].get(relative(path), Path(path).name)


def build_stem(path):
    return Path(build_name(path)).stem


def link_names(path):
    """[(readable name, link name)] of a source, in block order."""
    return _tables()[2].get(relative(path), [])


SHARED_INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"wwdiy/decls/(\w+)\.h"[^\n]*$', re.M)
SHARED_LINE = re.compile(r'^(.*?;) */\* 0x[0-9a-f]{8} \*/', re.M)


@lru_cache(maxsize=None)
def shared_declarations(header):
    """{name: declaration} of include/wwdiy/decls/<header>.h."""
    text = (ROOT / "include/wwdiy/decls" / (header + ".h")).read_text(encoding="utf-8")
    found = {}
    for m in SHARED_LINE.finditer(text):
        decl = m.group(1)
        name = re.search(r"(\w+)\s*\(", decl) if "(" in decl else re.search(r"(\w+)\s*(?:\[[^\]]*\])*\s*;$", decl)
        if name:
            found[name.group(1)] = decl
    return found


def expand_shared(text, path):
    """`text` with each include of include/wwdiy/decls/ replaced by the
    declarations of it that the source uses, for tools that rewrite a
    source's own declarations (port/build.py)."""
    words = set(re.findall(r"\w+", text))
    cpp = Path(path).suffix == ".cpp"

    def expand(m):
        lines = [d for n, d in shared_declarations(m.group(1)).items() if n in words]
        if not lines:
            return ""
        if cpp:
            lines = ['extern "C" ' + (d[len("extern "):] if d.startswith("extern ") else d) for d in lines]
        else:  # C before C23 has no f(...): unprototyped is the same call
            lines = [d.replace("(...)", "()") for d in lines]
        return '#include "wwdiy/types.h"\n' + "\n".join(lines)

    return SHARED_INCLUDE.sub(expand, text)


def is_asm(path):
    """Sources that hold a function as inline assembly (install_asm_matches.py)."""
    return build_name(path).startswith("mw_calls_asm_")


def _decode(raw):
    return raw.decode("utf-8", errors="surrogateescape")


def _encode(text):
    return text.encode("utf-8", errors="surrogateescape")


def insert_block(text, names):
    """`text` with the #define block of `names` where source_names.py puts it."""
    from source_names import BEGIN, END
    if not names:
        return text
    block = BEGIN + "\n" + "".join(f"#define {k} {v}\n" for k, v in names) + END + "\n"
    bom = "\ufeff" if text.startswith("\ufeff") else ""
    body = text[len(bom):]
    first, sep, rest = body.partition("\n")
    if first.startswith("/*") and first.rstrip().endswith("*/"):
        return bom + first + sep + block + rest
    return bom + block + body


def link_text(path):
    """Source text as the build tools see it: readable names map to link names
    through a #define block (scripts/source_names.py link_view removes it)."""
    return insert_block(_decode(Path(path).read_bytes()), link_names(path))


def link_bytes(path):
    """link_text as the bytes of the file the build tools compile."""
    return _encode(link_text(path))


def link_source(path):
    """Source text with every readable name replaced by its link name (no block),
    the form tools that parse function definitions and calls expect. The
    shared declarations it includes (include/wwdiy/decls) are written out as
    its own."""
    from source_names import link_view
    return link_view(expand_shared(link_text(path), path))


def build_copy(path):
    """Path of the file to compile for `path`: itself if it is unregistered,
    else a copy under its build name with its name block, in build/link_src."""
    path = Path(path)
    rel = relative(path)
    build, _, links = _tables()
    if rel not in build and rel not in links:
        return path
    target = BUILD_SRC / build.get(rel, path.name)
    data = _encode(link_text(path))
    if not target.is_file() or target.read_bytes() != data:
        target.parent.mkdir(parents=True, exist_ok=True)
        tmp = target.with_name(target.name + ".tmp")
        tmp.write_bytes(data)
        tmp.replace(target)
    return target


def source_of(copy):
    """The source in src/ that a build/link_src copy (or a build name) stands for."""
    name = Path(copy).name
    rel = _tables()[1].get(name)
    return ROOT / rel if rel else None


def options(name):
    """Compiler and options a build name selects, spelled out."""
    from verify import mw_version, mw_optimization, backend_flags
    stem, suffix = Path(name).stem, Path(name).suffix
    if suffix == ".py":
        return "differential test setup"
    mode = stem.rsplit("_", 1)[-1]
    if name.startswith("mw_"):
        parts = [f"mwccarm {mw_version(name)}", mw_optimization(name), "C++" if suffix == ".cpp" else "C99"]
        if "_typed_" in name:
            parts.append("-gccext,on -char signed -inline on,noauto")
        parts.extend(backend_flags(name))
    else:
        parts = ["clang -O2"]
    parts.append("Thumb" if mode == "thumb" else "ARM")
    return " ".join(parts)


def write_tables(build, links):
    """Save {source: build name} and {source: [(name, link)]}, sorted by source."""
    with SOURCES_TSV.open("w", newline="", encoding="utf-8") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["source", "build_name", "options"])
        for source in sorted(build):
            w.writerow([source, build[source], options(build[source])])
    with LINKS_TSV.open("w", newline="", encoding="utf-8") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["source", "name", "link"])
        for source in sorted(links):
            for name, link in links[source]:
                w.writerow([source, name, link])
    reload()


# --- finding sources --------------------------------------------------------

def sources():
    """Every .c/.cpp source a build may use (not src/_older)."""
    return [p for p in SRC.rglob("*") if p.suffix in (".c", ".cpp") and "_older" not in p.relative_to(SRC).parts]


def nonmatching(region="usa", pattern="*"):
    """Draft sources (and their tests) of `region` whose file or build name matches `pattern`."""
    return sorted(p for p in (SRC / region).rglob("*")
                  if p.is_file() and "_nonmatching" in p.relative_to(SRC).parts
                  and (fnmatch.fnmatch(p.name, pattern) or fnmatch.fnmatch(build_name(p), pattern)))


@lru_cache(maxsize=None)
def _by_name():
    return {p.name: p for p in SRC.rglob("*") if p.is_file() and "_older" not in p.relative_to(SRC).parts}


def find(name):
    """Path of the source with file name or build name `name` (None if missing)."""
    rel = _tables()[1].get(name)
    if rel and (ROOT / rel).exists():
        return ROOT / rel
    path = _by_name().get(name)
    if path is None or not path.exists():
        _by_name.cache_clear()
        path = _by_name().get(name)
    return path


# --- naming -----------------------------------------------------------------

def snake(name):
    """OpenMakerPartEditor -> open_maker_part_editor, NNS_SndInit -> nns_snd_init."""
    s = name.replace("::", "_")
    s = re.sub(r"([A-Z]+)([A-Z][a-z])", r"\1_\2", s)
    s = re.sub(r"([a-z0-9])([A-Z])", r"\1_\2", s)
    s = re.sub(r"\W+", "_", s)
    return re.sub(r"_+", "_", s).strip("_").lower()


# Tails of link names that say how a match was made, not what the function is.
METHOD_WORDS = re.compile(r"^(?:m2c|ast|asm|shared|ghidra|sweep|typed|size|exact|trial|tested|flat|qual|forms|build|"
                          r"linear|width|widths|stack|context|cppvirtual|global|method|hybridvars|register|locals|"
                          r"bulk|tables|flowtables|records|objects|stackargs|regobjects|consensus|abi|optlevels|"
                          r"sp\d?p?\d*|o\dp|o\ds|byte|candidate|semantic|lines|proto|syntax|embedded|dispatch|"
                          r"point|update|callsite|\d+)$")


def function_label(link, readable, symbols, region):
    """Best readable label of a function defined under link name `link`."""
    if readable:
        return readable
    m = re.match(r"(main|itcm|dtcm|ov\d{3})_([0-9a-f]{8})_(?:usa|eur)_?(\w*)", link)
    if not m:
        return link
    from source_names import resolve, is_placeholder
    name = resolve(symbols, m.group(1), int(m.group(2), 16))
    if name and not is_placeholder(name) and re.fullmatch(r"[A-Za-z_]\w*", name):
        return name
    words = [w for w in m.group(3).split("_") if w]
    if region != "usa":   # European link names carry only matching-method words
        return f"func_{m.group(2)}"
    meaningful = [w for w in words if not METHOD_WORDS.match(w)]
    if meaningful and meaningful[0] not in ("Function", "RoutineAsm", "runtime"):
        return "_".join(meaningful)
    if words[:1] == ["runtime"] and len(words) > 1:
        return "_".join(words[1:])
    return f"func_{m.group(2)}"


def file_stem(text, names, symbols, region):
    """File stem for a source whose link text is `text` (`names`: its name block)."""
    from source_names import link_view
    readable = {link: name for name, link in names}
    defs = list(dict.fromkeys(d.group(1) for d in DEFINITION.finditer(link_view(text))))
    if not defs:
        return None
    return snake(function_label(defs[0], readable.get(defs[0]), symbols, region))


def strip_block(text):
    """(text without its name block, [(readable, link)])."""
    from source_names import BLOCK, DEFINE
    m = BLOCK.search(text)
    if not m:
        return text, []
    return text[:m.start()] + text[m.end():], DEFINE.findall(m.group(1))


# --- tidy -------------------------------------------------------------------

def _rewrite_paths(table, column, moved):
    path = ROOT / table
    if not path.exists():
        return 0
    with path.open(newline="", encoding="utf-8") as f:
        reader = csv.DictReader(f, delimiter="\t")
        fields, rows = reader.fieldnames, list(reader)
    changed = 0
    for row in rows:
        old, sep, rest = row[column].partition("#")
        if old in moved:
            new, shift = moved[old] if isinstance(moved[old], tuple) else (moved[old], None)
            if shift and rest.startswith("L") and rest[1:].isdigit():
                rest = "L" + str(shift(int(rest[1:])))
            row[column] = new + sep + rest
            changed += 1
    if changed:
        with path.open("w", newline="", encoding="utf-8") as f:
            writer = csv.DictWriter(f, fields, delimiter="\t", lineterminator="\n")
            writer.writeheader()
            writer.writerows(rows)
    return changed


def line_shift(original, stripped):
    """Function mapping a line number of `original` to the same line in `stripped`
    (the text with its name block removed)."""
    from source_names import BLOCK
    m = BLOCK.search(original)
    if not m:
        return lambda n: n
    first = original.count("\n", 0, m.start()) + 1   # first line of the block
    count = original.count("\n", m.start(), m.end())
    return lambda n: n if n < first else max(first, n - count)


def legacy_destination(path):
    """Area folder for a file under its build name (module and address in the name,
    or the functions it defines)."""
    path = Path(path)
    name = path.name
    region = "eur" if ("_eur_" in name or "eur" in path.parts) else "usa"
    found = NAMED.search(name)
    if found:
        module, address = found.group(1), int(found.group(2), 16)
    else:
        from source_names import link_view
        text = link_view(path.read_text(errors="replace")) if path.suffix != ".py" else ""
        defined = [(m.group(1), int(m.group(2), 16)) for m in DEFINED.finditer(text)]
        modules = {m for m, _ in defined}
        if len(modules) != 1:
            return SRC / region / "_several_areas", region
        module = modules.pop()
        address = min(a for m, a in defined if m == module)
    folder = SRC / region / area(module, address, region)
    if is_nonmatching(path):
        folder = folder / "_nonmatching"
    return folder, region


def unique(folder, stem, suffix, taken):
    """`folder/stem+suffix`, or with _2, _3... if that name is taken."""
    n = 1
    while True:
        candidate = folder / f"{stem}{'' if n == 1 else '_' + str(n)}{suffix}"
        key = relative(candidate)
        if key not in taken and not candidate.exists():
            taken.add(key)
            return candidate
        n += 1


def adopt(paths, stems=None, dry_run=False, errors=None):
    """Register files that carry their build name: strip the name block, rename
    and move them. `stems` may give the new stem of some ({old relative path: stem}).
    Returns {old relative path: (new relative path, line shift)}. A file whose
    name block is not where source_names.py puts it raises ValueError, or is
    skipped and listed in `errors` if a list is given."""
    from source_names import load_symbols
    stems = stems or {}
    build, _, links = _tables()
    build, links = dict(build), {k: list(v) for k, v in links.items()}
    symbols = {region: load_symbols(region) for region in ("usa", "eur")}
    taken = set(build)
    moved = {}
    sources_first = sorted(paths, key=lambda p: (Path(p).suffix == ".py", str(p)))
    by_stem = {}
    for path in sources_first:
        path = Path(path)
        rel = relative(path)
        raw = path.read_bytes()
        text = _decode(raw)
        folder, region = legacy_destination(path)
        if path.suffix == ".py":
            sibling = by_stem.get((path.parent, path.stem))
            if sibling is None:
                print("setup without a source, left alone:", rel)
                continue
            target = sibling.with_suffix(".py")
            taken.add(relative(target))
            stripped, names = text, []
        else:
            stripped, names = strip_block(text)
            if insert_block(stripped, names) != text:
                if errors is None:
                    raise ValueError(f"{rel}: name block is not where source_names.py puts it")
                errors.append(rel)
                continue
            stem = stems.get(rel) or file_stem(text, names, symbols[region], region) or snake(
                re.sub(r"^(mw|clang)_calls_|_(arm|thumb)$", "", path.stem))
            target = unique(folder, stem, path.suffix, taken)
            by_stem[(path.parent, path.stem)] = target
        new = relative(target)
        moved[rel] = (new, line_shift(text, stripped))
        build.pop(rel, None)
        links.pop(rel, None)
        build[new] = path.name
        if names:
            links[new] = names
        if not dry_run:
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(_encode(stripped))
            if target.resolve() != path.resolve():
                path.unlink()
    if not dry_run:
        write_tables(build, links)
    return moved


def expected(path):
    """Whether `path` under src/ has to be registered: everything in the area
    folders, and what a matching tool left under its build name in a folder of
    its own (src/exact/usa, ...), which tidy() then moves to its area."""
    top = path.relative_to(SRC).parts[0]
    return top in ("usa", "eur") or top != "_older" and path.name.startswith(BUILD_PREFIXES)


def tidy(dry_run=False, stems=None):
    build, _, links = _tables()
    files = [p for p in SRC.rglob("*") if p.is_file() and p.suffix in (".c", ".cpp", ".py") and expected(p)]
    new = [p for p in files if relative(p) not in build and p.name.startswith(BUILD_PREFIXES)
           or relative(p) not in build and p.suffix == ".py" and p.with_suffix(".c").exists() is False
           and any(q.name.startswith(BUILD_PREFIXES) and q.stem == p.stem for q in p.parent.iterdir())]
    moved = adopt(new, stems, dry_run)
    if dry_run:
        print(f"would take in {len(moved)} files")
        return moved
    build, _, links = _tables()
    gone = [s for s in build if not (ROOT / s).exists()]
    if gone:
        write_tables({k: v for k, v in build.items() if k not in gone},
                     {k: v for k, v in links.items() if k not in gone})
    for folder in sorted((p for p in SRC.rglob("*") if p.is_dir()), key=lambda p: -len(p.parts)):
        if not any(folder.iterdir()):
            folder.rmdir()
    rows = _rewrite_paths("data/functions.tsv", "source", moved)
    rows += _rewrite_paths("data/differential_usa.tsv", "source", moved)
    print(f"took in {len(moved)} files, dropped {len(gone)} rows of deleted files, updated {rows} table rows")
    return moved


def move(pairs):
    """Rename sources [(old, new)] (and their .py setups) and update every table."""
    build, _, links = _tables()
    build, links = dict(build), dict(links)
    moved = {}
    for old, new in pairs:
        old, new = Path(old), Path(new)
        if new.exists():
            raise FileExistsError(new)
        for a, b in ((old, new), (old.with_suffix(".py"), new.with_suffix(".py"))):
            if a == old or a.exists():
                ra, rb = relative(a), relative(b)
                b.parent.mkdir(parents=True, exist_ok=True)
                a.replace(b)
                if ra in build:
                    build[rb] = build.pop(ra)
                if ra in links:
                    links[rb] = links.pop(ra)
                moved[ra] = rb
    write_tables(build, links)
    rows = _rewrite_paths("data/functions.tsv", "source", moved)
    rows += _rewrite_paths("data/differential_usa.tsv", "source", moved)
    for folder in sorted((p for p in SRC.rglob("*") if p.is_dir()), key=lambda p: -len(p.parts)):
        if not any(folder.iterdir()):
            folder.rmdir()
    print(f"moved {len(moved)} files, updated {rows} table rows")
    return moved


def check():
    build, _, _ = _tables()
    files = [relative(p) for p in SRC.rglob("*") if p.is_file() and p.suffix in (".c", ".cpp", ".py") and expected(p)]
    missing = [f for f in files if f not in build]
    stale = [s for s in build if not (ROOT / s).exists()]
    names = list(build.values())
    dupes = sorted({n for n in names if names.count(n) > 1}) if len(set(names)) != len(names) else []
    for f in missing:
        print("not registered:", f)
    for s in stale:
        print("registered but missing:", s)
    for n in dupes:
        print("build name used twice:", n)
    print(f"{len(files)} files, {len(missing)} unregistered, {len(stale)} missing, {len(dupes)} duplicate build names")
    return not (missing or stale or dupes)


if __name__ == "__main__":
    sys.path.insert(0, str(Path(__file__).parent))
    if sys.argv[1:2] == ["tidy"]:
        tidy("--dry-run" in sys.argv)
    elif sys.argv[1:2] == ["move"] and len(sys.argv) == 4:
        move([(sys.argv[2], sys.argv[3])])
    elif sys.argv[1:2] == ["check"]:
        sys.exit(0 if check() else 1)
    else:
        print(__doc__)
