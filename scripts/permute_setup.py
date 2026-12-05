"""Prepare a decomp-permuter directory for a fuzzy USA C source.

usage: python scripts/permute_setup.py <source.c> [<objdump.exe>]

Creates build/permute/<module>_<address>/ with:
- base.c: the C source (the permuter only parses C),
- target.o: the retail function, built from its asm transcription under the
  same symbol name so relocations line up,
- compile.sh: CodeWarrior with the same flags the fuzzy source uses,
- settings.toml: function name, compiler type and objdump path.
Then run: python tools/decomp-permuter/permuter.py build/permute/<dir> -j3
"""

import re
import shutil
import sys
from pathlib import Path
from modules import ROOT
from verify import compile_c
import asm_transcribe


def main():
    source = Path(sys.argv[1])
    objdump = sys.argv[2] if len(sys.argv) > 2 else "arm-none-eabi-objdump"
    match = re.fullmatch(r"mw_calls_typed_size_(?:exact_)?(main|itcm|ov\d+)_([0-9a-f]{8})_usa_\w+_(arm|thumb)", source.stem)
    if not match or source.suffix != ".c":
        raise SystemExit("need a .c fuzzy source with the usual name")
    module, address = match[1], int(match[2], 16)
    text = source.read_text()
    name = re.search(rf"\b({module}_{address:08x}_usa\w*)\s*\(", text)[1]
    folder = ROOT / "build/permute" / f"{module}_{address:08x}"
    folder.mkdir(parents=True, exist_ok=True)
    (folder / "base.c").write_text(text)
    transcribed = None
    for literal in (False, True):
        result = asm_transcribe.transcribe(module, address, literal)
        if result:
            transcribed = result
            target_source = result[1].replace(f"{module}_{address:08x}_usa_RoutineAsm", name)
            asm_file = folder / f"mw_calls_typed_size_{module}_{address:08x}_usa_target_arm.cpp"
            asm_file.write_text(target_source)
            try:
                compile_c(asm_file, "arm", folder / "target.o", True)
                break
            except Exception:
                transcribed = None
    if transcribed is None:
        raise SystemExit("could not build target.o")
    cw = (ROOT / "tools/cw/mwccarm/2.0/sp2p4/mwccarm.exe").as_posix()
    license_file = (ROOT / "tools/cw/mwccarm/license.dat").as_posix()
    (folder / "compile.sh").write_text(
        "#!/bin/bash\n"
        f'export LM_LICENSE_FILE="{license_file}"\n'
        f'"{cw}" -proc arm946e -lang c99 -enum int -interworking -O4,s '
        '-gccext,on -char signed -inline on,noauto -c "$1" -o "$3"\n',
        newline="\n",
    )
    (folder / "settings.toml").write_text(
        f'func_name = "{name}"\ncompiler_type = "mwcc"\nobjdump_command = "{Path(objdump).as_posix()} -drz"\n'
    )
    print(folder)


if __name__ == "__main__":
    main()
