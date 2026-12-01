"""Read module boundaries and ARM/Thumb function extents from ds-decomp."""
from dataclasses import dataclass
from pathlib import Path
import re
import yaml

ROOT = Path(__file__).resolve().parents[1]
FUNCTION = re.compile(r"^(\S+) kind:function\((arm|thumb),size=(0x[0-9a-f]+)\) addr:(0x[0-9a-f]+)", re.M)

@dataclass
class Module:
    name: str
    base: int
    data: bytes
    bss: int
    symbols: list
    flags: int = 7

def modules(region):
    ext = ROOT / "extract" / region
    conf = ROOT / "config" / region / "arm9"
    def load(name, base, path, bss, folder):
        symbols = [(n, mode, int(s, 16), int(a, 16))
                   for n, mode, s, a in FUNCTION.findall((folder / "symbols.txt").read_text())]
        return Module(name, base, path.read_bytes(), bss, symbols)

    for name in ("main", "itcm", "dtcm"):
        stem = "arm9" if name == "main" else name
        m = yaml.safe_load((ext / "arm9" / (stem + ".yaml")).read_text())
        bss = m["bss_end"] - m["bss_start"] if name == "main" else m["bss_size"]
        yield load(name, m["base_address"], ext / "arm9" / (stem + ".bin"), bss, conf if name == "main" else conf / name)
    folder = ext / "arm9_overlays"
    for m in yaml.safe_load((folder / "overlays.yaml").read_text())["overlays"]:
        path = folder / m["file_name"]
        yield load(path.stem, m["base_address"], path, m["bss_size"], conf / "overlays" / path.stem)
