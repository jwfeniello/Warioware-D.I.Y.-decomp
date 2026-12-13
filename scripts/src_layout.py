"""Where sources live: src/<region>/<area>/<file>, grouped by game area.

The area comes from the module and address in the file name (or, for files
named by chunk, from the functions the file defines): overlays get a folder
named after their screen (USA), main is split by address range, and drafts
that do not match yet go in an `_nonmatching` subfolder of their area. The
matching method that produced a file is still part of its name.

    python scripts/src_layout.py tidy [--dry-run]

moves every source that is not in its area folder (for example a new match a
tool wrote to src/<method>/usa/) into place and rewrites the paths recorded
in data/functions.tsv and data/differential_usa.tsv. src/_older is left alone.
"""
import csv, re, sys
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "src"

# USA overlay folders, named after the screen (docs/game_menus.md, game_map.md).
OVERLAYS = {0: "title", 1: "main_menu", 2: "shop", 3: "diy_studio", 4: "company",
            5: "center_transfer", 6: "factory_settings", 7: "record_room", 8: "makermatic",
            9: "message_board", 10: "diy_data", 11: "staff_roll", 12: "game_maker",
            13: "record_maker", 14: "comic_maker", 15: "job_editor", 16: "ship",
            17: "graphics_editor", 18: "music_editor", 19: "microgame_editor",
            20: "microgame_play", 21: "microgame_presentation", 22: "microgame_presentation",
            23: "microgame_presentation", 24: "microgame_presentation",
            25: "microgame_presentation", 26: "microgame_presentation", 27: "record_dj",
            28: "comic_player", 29: "sales", 30: "network"}

# Main binary folders by address (docs/engine.md and game_map.md).
MAIN = [(0x02000000, "system"), (0x02008000, "graphics"), (0x02010000, "display"),
        (0x02018000, "wireless"), (0x02020000, "wifi"), (0x02026560, "system"),
        (0x02028000, "game_systems"), (0x02038000, "menu_ui"), (0x02048000, "script"),
        (0x02050000, "lib_network"), (0x02088000, "lib_nitro"), (0x020A8000, "lib_c_runtime"),
        (0x020B8000, None)]

NAMED = re.compile(r"_(main|itcm|dtcm|ov\d{3})_([0-9a-f]{8})_(usa|eur)")
DEFINED = re.compile(r"\b(main|itcm|dtcm|ov\d{3})_([0-9a-f]{8})_(usa|eur)_\w*\s*\(")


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


def is_asm(path):
    """Sources that hold a function as inline assembly (install_asm_matches.py)."""
    return Path(path).name.startswith("mw_calls_asm_")


def destination(path):
    """Where `path` (a .c/.cpp source or a draft's .py test) belongs."""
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
            return SRC / region / "_several_areas" / name
        module = modules.pop()
        address = min(a for m, a in defined if m == module)
    folder = SRC / region / area(module, address, region)
    if is_nonmatching(path):
        folder = folder / "_nonmatching"
    return folder / name


def sources():
    """Every .c/.cpp source a build may use (not src/_older)."""
    return [p for p in SRC.rglob("*") if p.suffix in (".c", ".cpp") and "_older" not in p.relative_to(SRC).parts]


def nonmatching(region="usa", pattern="*"):
    """Draft sources (and their tests) of `region` that match `pattern`."""
    return sorted(p for p in (SRC / region).rglob(pattern)
                  if p.is_file() and "_nonmatching" in p.relative_to(SRC).parts)


@lru_cache(maxsize=None)
def _by_name():
    return {p.name: p for p in SRC.rglob("*") if p.is_file() and "_older" not in p.relative_to(SRC).parts}


def find(name):
    """Path of the source file called `name`, wherever it lives (None if missing)."""
    path = _by_name().get(name)
    if path is None or not path.exists():
        _by_name.cache_clear()
        path = _by_name().get(name)
    return path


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
            row[column] = moved[old] + sep + rest
            changed += 1
    if changed:
        with path.open("w", newline="", encoding="utf-8") as f:
            writer = csv.DictWriter(f, fields, delimiter="\t", lineterminator="\n")
            writer.writeheader()
            writer.writerows(rows)
    return changed


def tidy(dry_run=False):
    moved = {}
    for path in sorted(SRC.rglob("*")):
        rel = path.relative_to(SRC)
        if not path.is_file() or rel.parts[0] == "_older" or path.suffix not in (".c", ".cpp", ".py"):
            continue
        target = destination(path)
        if target != path:
            moved[path.relative_to(ROOT).as_posix()] = target.relative_to(ROOT).as_posix()
            if not dry_run:
                target.parent.mkdir(parents=True, exist_ok=True)
                path.replace(target)
    if not dry_run:
        for folder in sorted((p for p in SRC.rglob("*") if p.is_dir()), key=lambda p: -len(p.parts)):
            if not any(folder.iterdir()):
                folder.rmdir()
        rows = _rewrite_paths("data/functions.tsv", "source", moved)
        rows += _rewrite_paths("data/differential_usa.tsv", "source", moved)
        print(f"moved {len(moved)} files, updated {rows} table rows")
    else:
        print(f"would move {len(moved)} files")
    return moved


if __name__ == "__main__":
    sys.path.insert(0, str(Path(__file__).parent))
    if sys.argv[1:2] == ["tidy"]:
        tidy("--dry-run" in sys.argv)
    else:
        print(__doc__)
