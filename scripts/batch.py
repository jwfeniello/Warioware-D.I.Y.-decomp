"""Run cheap function recovery and byte checks for both WarioWare regions."""
import argparse
import subprocess
import sys
from pathlib import Path

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser()
parser.add_argument("--recover", action="store_true", help="regenerate src and match manifests using the saved IDA listings")
parser.add_argument("--link", action="store_true", help="link all ARM9 modules and pack both ROMs")
parser.add_argument("--transfer", action="store_true", help="find regional source matches before verification using the same fresh compilation")
parser.add_argument("--region", choices=["usa","eur"], help="verify and link only this region")
args = parser.parse_args()
regions=[args.region] if args.region else None
commands = []
if args.recover:
    commands.extend([["find_leaf_matches.py"],["find_structured_matches.py"],["find_call_matches.py"],
                     ["find_call_matches.py","--extended"],["find_call_matches.py","--size"]])
for script, *flags in commands:
    subprocess.run([sys.executable,root/"scripts"/script,*flags],cwd=root,check=True)

from verify import compile_catalog,verify
from index_matches import index

if args.transfer:
    from transfer_matches import aliases,canonical_records,discover
    rows=canonical_records()
    work=root/"build/matching"
    work.mkdir(parents=True,exist_ok=True)
    catalog=compile_catalog(work,include_transfers=False)
    rows+=discover(catalog,rows)
    catalog[1].update(aliases(*catalog))
    verify(False,catalog,rows,regions)
else:
    catalog,rows=verify(False,regions=regions)
index(rows)
if args.link:
    from link import run
    run(catalog,rows,regions)
