"""Read per-function compiler settings from the pinned Aletheia source inventory."""
import io
import json
import subprocess
from functools import lru_cache
from pathlib import Path
from modules import ROOT

PROJECT=ROOT/"tools/aletheia"
LIBRARY_DIRS={"arm9_sdk","ov_sdk","itcm_sdk"}

@lru_cache(None)
def profiles():
    revision=subprocess.check_output(["git","-C",PROJECT,"rev-parse","HEAD"],text=True).strip()
    cache=ROOT/"build/sdk"/f"aletheia-{revision}.json"
    if cache.exists():
        return json.loads(cache.read_text())
    entries=subprocess.check_output(["git","-C",PROJECT,"ls-tree","-r","HEAD","layout/matched"])
    ids=[entry.split()[2] for entry in entries.splitlines() if entry.endswith(b".json")]
    packed=subprocess.run(["git","-C",PROJECT,"cat-file","--batch"],input=b"\n".join(ids)+b"\n",
                          stdout=subprocess.PIPE,check=True)
    stream=io.BytesIO(packed.stdout)
    result={}
    for oid in ids:
        header=stream.readline().split()
        if len(header)!=3 or header[0]!=oid or header[1]!=b"blob":
            raise RuntimeError(f"Unexpected git object header {header}")
        doc=json.loads(stream.read(int(header[2])))
        assert stream.read(1)==b"\n"
        for fn in doc.get("functions",[]):
            source=fn.get("source","")
            path=Path(source)
            if path.parent.name not in LIBRARY_DIRS or path.suffix!=".c" or fn.get("lang") not in ("c","c99"):
                continue
            if fn["isa"] not in ("arm","thumb"):
                continue
            result[path.as_posix()]=[fn["compiler"],fn["isa"],fn["flags"].split()]
    cache.parent.mkdir(parents=True,exist_ok=True)
    stage=cache.with_suffix(".tmp")
    stage.write_text(json.dumps(result))
    stage.replace(cache)
    return result

