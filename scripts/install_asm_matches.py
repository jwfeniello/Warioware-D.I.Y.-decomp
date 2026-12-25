"""Install byte-exact assembly transcriptions from build/asm_transcriptions as USA matches.

Each transcription is renamed, re-checked against the retail bytes, copied to
src/asm/usa and listed in asm_usa_matches.tsv. Run verify.py and
index_matches.py afterwards to rebuild the ROM check and functions.tsv.
"""

import csv
import re
from modules import ROOT, modules
from runtime_calls import HELPERS
import differential
from src_layout import find, nonmatching
from src_layout import build_stem

FIELDS = ["region", "module", "symbol", "address", "mode", "size", "implementation"]


def main():
    names = {usa: n for n, (usa, eur) in HELPERS.items()}
    symbols = {(m.name, a): (n, mode, size) for m in modules("usa") for n, mode, size, a in m.symbols}
    manifest = ROOT / "data/matches" / "asm_usa_matches.tsv"
    rows = list(csv.DictReader(manifest.open(encoding="utf-8"), delimiter="\t")) if manifest.exists() else []
    # The transcriptions stay in build/, also those of functions matched in C since.
    have = {(r["module"], int(r["address"], 16)) for table in manifest.parent.glob("*_matches.tsv")
            for r in csv.DictReader(table.open(encoding="utf-8"), delimiter="\t") if r["region"] == "usa"}
    out = ROOT / "src/asm/usa"
    out.mkdir(parents=True, exist_ok=True)
    added = 0
    for path in sorted((ROOT / "build/asm_transcriptions").glob("*.cpp")):
        match = re.fullmatch(r"mw_calls_typed_size_(\w+?)_([0-9a-f]{8})_usa_RoutineAsm_(arm|thumb)", build_stem(path))
        if not match:
            continue
        module, address, mode = match[1], int(match[2], 16), match[3]
        if (module, address) in have or (module, address) not in symbols:
            continue
        label = "runtime" + names[address] if address in names else "asm"
        implementation = f"{module}_{address:08x}_usa_{re.sub(r'\W', '', label)}"
        text = path.read_text().replace(f"{module}_{address:08x}_usa_RoutineAsm", implementation)
        if 0x020B1FD4 <= address < 0x020B4900 and module == "main":
            text = text.replace("// Hand-written assembly routine,", "// CodeWarrior runtime library routine,")
        destination = out / f"mw_calls_asm_{implementation}_{mode}.cpp"
        destination.write_text(text)
        symbol, symbol_mode, size = symbols[(module, address)]
        compiled, error = differential.compile_candidate(destination, module, address, mode == "thumb", allow_asm=True)
        if compiled is None or compiled[1] != differential.image_bytes(module, address, size):
            destination.unlink()
            print("not exact after rename:", path.name, error)
            continue
        rows.append(dict(region="usa", module=module, symbol=symbol, address=hex(address),
                         mode=symbol_mode, size=size, implementation=implementation))
        added += 1
    with manifest.open("w", newline="", encoding="utf-8") as stream:
        writer = csv.DictWriter(stream, FIELDS, delimiter="\t")
        writer.writeheader()
        writer.writerows(rows)
    drop_fuzzy({(r["module"], int(r["address"], 16)) for r in rows})
    import src_layout
    src_layout.tidy()   # takes the new files in under readable names
    print(added, "added,", len(rows), "assembly matches in total")


def drop_fuzzy(exact):
    """Remove fuzzy sources for functions that are now byte-matched."""
    path = ROOT / "data/differential_usa.tsv"
    with path.open(encoding="utf-8") as stream:
        reader = csv.DictReader(stream, delimiter="\t")
        fields, fuzzy = reader.fieldnames, list(reader)
    kept = []
    for row in fuzzy:
        if (row["module"], int(row["address"], 16)) in exact:
            for file in (ROOT / row["source"], differential.setup_path(ROOT / row["source"])):
                if file.exists():
                    file.unlink()
            print("dropped fuzzy", row["module"], row["address"])
        else:
            kept.append(row)
    with path.open("w", newline="", encoding="utf-8") as stream:
        writer = csv.DictWriter(stream, fields, delimiter="\t")
        writer.writeheader()
        writer.writerows(kept)
    for module, address in exact:
        for other in nonmatching("usa", f"mw_calls_typed_size_{module}_{address:08x}_usa_*"):
            other.unlink()
            print("dropped fuzzy", other.name)


if __name__ == "__main__":
    main()
