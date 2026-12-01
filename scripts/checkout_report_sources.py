"""Check out the pinned library files used by the USA progress report."""
import gzip
import json
import subprocess
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def checkout(item):
    folder, files = item
    mode, kind, revision, _ = subprocess.check_output(
        ["git", "ls-tree", "HEAD", "--", folder], cwd=ROOT, text=True
    ).split()
    if (mode, kind) != ("160000", "commit"):
        raise ValueError(f"Missing submodule {folder}")
    url = subprocess.check_output(
        ["git", "config", "-f", ".gitmodules", "--get", f"submodule.{folder}.url"],
        cwd=ROOT, text=True
    ).strip()
    dest = ROOT / folder
    dest.mkdir(parents=True, exist_ok=True)
    subprocess.run(["git", "init", "-q"], cwd=dest, check=True)
    subprocess.run(["git", "config", "remote.origin.url", url], cwd=dest, check=True)
    subprocess.run(["git", "fetch", "-q", "--depth=1", "--filter=blob:none", "origin", revision], cwd=dest, check=True)
    subprocess.run(["git", "sparse-checkout", "set", "--no-cone", "--stdin"], cwd=dest,
                   input="".join("/"+name+"\n" for name in sorted(files)), text=True, check=True)
    subprocess.run(["git", "checkout", "-q", "--detach", revision], cwd=dest, check=True)


if __name__ == "__main__":
    sources = json.loads(gzip.decompress((ROOT/"config/usa/report-sources.json.gz").read_bytes()))
    projects = defaultdict(list)
    for path in sources:
        if path.startswith("tools/"):
            top, name, relative = path.split("/", 2)
            projects[f"{top}/{name}"].append(relative)
    with ThreadPoolExecutor(4) as pool:
        list(pool.map(checkout, sorted(projects.items())))
