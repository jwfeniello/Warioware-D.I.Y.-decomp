"""Analyze or refresh both regional ELF sets with IDA Professional."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import subprocess
from modules import ROOT

def run(item):
    region, elf = item
    directory = ROOT / "ida" / "databases" / region
    directory.mkdir(parents=True, exist_ok=True)
    db = directory / (elf.stem + ".i64")
    log = directory / (elf.stem + ".log")
    cmd = [args.ida, "-A", "-c", "-L" + str(log), "-o" + str(db),
           "-S" + str(ROOT / "scripts/ida_export.py"), str(elf)]
    subprocess.run(cmd, check=True)
    print(region, db.name, flush=True)

if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--ida", default=r"C:\Program Files\IDA Professional 9.5\idat.exe")
    parser.add_argument("--jobs", type=int, default=2)
    args = parser.parse_args()
    work = [(r, elf) for r in ("usa", "eur") for elf in (ROOT / "ida/elf" / r).glob("*.elf")]
    work.sort(key=lambda item: (item[1].stem != "arm9", item[1].name))
    with ThreadPoolExecutor(args.jobs) as pool:
        list(pool.map(run, work))
