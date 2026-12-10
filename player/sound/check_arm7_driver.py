"""Check the ARM7 sound driver the player uses against the game's ARM7 code.

The game's ARM7 binary (extract/usa/arm7/arm7.bin) is byte-identical to the
official NitroSDK 4.2 plus 9 `mongoose_sub.sbin` component, whose `.nef` keeps
the symbol table. This compiles the decompiled driver sources
(tools/NitroSDK/libraries/snd/src) with CodeWarrior exactly as the SDK does
for the ARM7, and compares every function with the game's bytes at that
function's official address (relocated words masked).

    python player/sound/check_arm7_driver.py
"""
import os, subprocess, sys, tempfile, zipfile
from pathlib import Path
from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parents[2]
ARCHIVE = Path(os.environ.get('WWDIY_SDK_ARCHIVE', 'D:/TWL-SDK-Archive/download'))
NEF = ROOT / 'build/sdk/arm7/mongoose_sub.nef'
SRC = ROOT / 'tools/NitroSDK/libraries/snd/src'
FILES = [SRC / 'ARM7' / f for f in ('snd_seq.c', 'snd_exchannel.c', 'snd_channel.c', 'snd_global.c',
                                    'snd_capture.c')]
FILES += [SRC / f for f in ('snd_util.c', 'snd_bank.c', 'snd_work.c', 'snd_alarm.c', 'snd_command.c', 'snd_data.c',
                            'snd_main.c')]
CW = ROOT / 'tools/cw/mwccarm'
VERSION = '2.0/sp1p2'
# The SDK's ARM7 library flags (tools/NitroSDK/meson.build).
FLAGS = ['-O4,s', '-proc', 'arm7tdmi', '-enum', 'int', '-lang', 'c99', '-Cpp_exceptions', 'off', '-gccext,on',
         '-msgstyle', 'gcc', '-ipa', 'file', '-interworking', '-inline', 'on,noauto', '-char', 'signed',
         '-nosyspath', '-sym', 'on', '-fp', 'soft', '-DSDK_CW_FORCE_EXPORT_SUPPORT', '-DSDK_TS', '-DSDK_4M',
         '-DSDK_ARM7', '-DSDK_CW', '-DSDK_FINALROM', '-DSDK_CODE_ARM', '-DSDK_WIRELESS_IN_VRAM', '-DSDK_NOINIT']
# arm7.bin: the static part, then the WRAM and MAIN autoload blocks.
BLOCKS = [(0x2380000, 0x21c, 0), (0x37f8000, 0xf678, 0x21c), (0x27e0000, 0x17884, 0x21c + 0xf678)]
# Minimal C headers for CodeWarrior (the SDK headers need va_list/size_t).
STD = {'stdarg.h': (ROOT / 'tools/awds/include/stdarg.h').read_text(),
       'stddef.h': '#ifndef STDDEF_H\n#define STDDEF_H\ntypedef unsigned long size_t;\ntypedef long ptrdiff_t;\n'
                   '#define NULL 0\n#endif\n',
       'stdio.h': '#include <stddef.h>\n'}


def official_functions():
    if not NEF.exists():
        NEF.parent.mkdir(parents=True, exist_ok=True)
        with zipfile.ZipFile(ARCHIVE / 'NitroSDK/NitroSDK-4_2-patch-plus9-20090511.zip') as z:
            NEF.write_bytes(z.read('NitroSDK-4_2-patch-plus9-090511/NitroSDK/components/mongoose/ARM7-TS/Rom/'
                                   'mongoose_sub.nef'))
    rom = (ROOT / 'extract/usa/arm7/arm7.bin').read_bytes()
    out = {}
    for s in ELFFile(open(NEF, 'rb')).get_section_by_name('.symtab').iter_symbols():
        if s['st_info']['type'] != 'STT_FUNC' or not s['st_size']:
            continue
        a = s['st_value'] & ~1
        for base, size, off in BLOCKS:
            if base <= a < base + size:
                out.setdefault(s.name, rom[off + a - base:off + a - base + s['st_size']])
    return out


def main():
    official = official_functions()
    inc = Path(tempfile.mkdtemp())
    for name, text in STD.items():
        (inc / name).write_text(text)
    env = dict(os.environ, LM_LICENSE_FILE=str(CW / 'license.dat'))
    matched, differ, unused = [], [], []
    for f in FILES:
        obj = Path(tempfile.mkdtemp()) / 'x.o'
        r = subprocess.run([str(CW / VERSION / 'mwccarm.exe'), *FLAGS, '-i', str(ROOT / 'tools/NitroSDK/include'),
                            '-i', str(inc), '-c', str(f), '-o', str(obj)], env=env, capture_output=True, text=True)
        if r.returncode:
            sys.exit(f'compile failed: {f}\n{r.stdout[-1000:]}')
        elf = ELFFile(open(obj, 'rb'))
        secs = list(elf.iter_sections())
        for idx, sec in enumerate(secs):
            if not sec.name.startswith('.text'):
                continue
            masked = {rr['r_offset'] & ~3 for rel in secs if rel['sh_type'] in ('SHT_REL', 'SHT_RELA')
                      and rel['sh_info'] == idx for rr in rel.iter_relocations()}
            for s in elf.get_section_by_name('.symtab').iter_symbols():
                if s['st_info']['type'] != 'STT_FUNC' or s['st_shndx'] != idx or not s['st_size']:
                    continue
                lo, n = s['st_value'] & ~1, s['st_size']
                mine, theirs = sec.data()[lo:lo + n], official.get(s.name)
                label = f'{f.name}:{s.name}'
                if theirs is None:
                    unused.append(label)
                elif len(theirs) == n and all(mine[i:i + 4] == theirs[i:i + 4] for i in range(0, n, 4)
                                              if lo + i not in masked):
                    matched.append(label)
                else:
                    differ.append(label)
    print(f'{len(matched)} driver functions identical to the game\'s ARM7 code')
    print(f'{len(differ)} differ: {", ".join(differ)}')
    print(f'{len(unused)} not linked into the game\'s ARM7 (unused)')


if __name__ == '__main__':
    main()
