"""Build the native DS sound stack for the player.

  build/player/snd7.dll   ARM7 side: Nintendo's sound driver (sequencer,
                          envelopes, channel allocation) + the sound chip model.
  build/player/snd9.lib   ARM9 side: SDK sound command layer + NitroSystem
                          sound archive player (linked into the player).

Nintendo's sources come from the official NitroSDK 4.2 plus 9 and NITRO-System
2007-11-26 archives (the versions this game uses), unpacked into build/sdk by
`unpack()` from WWDIY_SDK_ARCHIVE (default D:/TWL-SDK-Archive/download). They
are never copied into the repository. The ARM7-only driver files, which
Nintendo shipped only as binaries, come from the decompiled NitroSDK under
tools/NitroSDK.
"""
import os, re, subprocess, sys, zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SDK = ROOT / 'build/sdk'
OUT = ROOT / 'build/player/sound'
ZIG = ROOT / 'tools/python/ziglang/zig.exe'
TARGET = 'x86-windows-gnu'
ARCHIVE = Path(os.environ.get('WWDIY_SDK_ARCHIVE', 'D:/TWL-SDK-Archive/download'))
ARCHIVES = ['NitroSDK/NitroSDK-4_2-20071210.zip', 'NitroSDK/NitroSDK-4_2-patch-plus9-20090511.zip',
            'NitroSystem/NNS_Library-20071126.zip', 'NitroSystem/NNS_Library-patch1-20071126.zip']
NITRO = SDK / 'NitroSDK'
NNS = SDK / 'NitroSystem'
PATCH_INC = [SDK / 'NitroSDK-4_2-patch-plus9-090511/NitroSDK/include',
             SDK / 'NITRO-System-Library-071126-patch1/NitroSystem/include']
COMMUNITY_ARM7 = ROOT / 'tools/NitroSDK/libraries/snd/src/ARM7'


def unpack():
    if (NITRO / 'build/libraries/snd').exists():
        return
    for name in ARCHIVES:
        with zipfile.ZipFile(ARCHIVE / name) as z:
            for n in z.namelist():
                if '/include/' in n or '/build/libraries/snd/' in n or '/build/libraries/fnd/' in n:
                    z.extract(n, SDK)


def overlay(cpu):
    """Point the hardware register base at the host's register array."""
    d = OUT / f'overlay{cpu}'
    src = NITRO / f'include/nitro/hw/ARM{cpu}/mmap_global.h'
    dst = d / f'nitro/hw/ARM{cpu}/mmap_global.h'
    dst.parent.mkdir(parents=True, exist_ok=True)
    text = src.read_text(encoding='latin-1')
    if cpu == 7:
        text = text.replace('#define HW_IOREG                0x04000000',
                            'extern unsigned char snd7_io[];\n#define HW_IOREG ((u32)snd7_io - 0x400)')
    dst.write_text(text, encoding='latin-1')
    return d


def compile_c(src, obj, flags):
    obj.parent.mkdir(parents=True, exist_ok=True)
    r = subprocess.run([str(ZIG), 'cc', '-target', TARGET, '-O2', '-std=gnu99', '-w', '-fwrapv',
                        '-fno-strict-aliasing', *flags, '-c', str(src), '-o', str(obj)],
                       capture_output=True, text=True)
    if r.returncode:
        sys.exit(f'compile failed: {src}\n{r.stderr[-3000:]}')
    return obj


def build():
    unpack()
    common = NITRO / 'build/libraries/snd/common/src'
    base = ["-DPLATFORM_INTRINSIC_FUNCTION_BIT_CLZ32=__builtin_clz", "-DSDK_ASSERT(x)=", "-DSDK_MINMAX_ASSERT(x,a,b)=", '-DSDK_TS', '-DSDK_FINALROM', '-DSDK_CW', '-Wno-error=implicit-function-declaration',
            '-Wno-error=implicit-int', '-Wno-error=int-conversion', '-Wno-error=incompatible-pointer-types']
    inc = [*PATCH_INC, NITRO / 'include', NNS / 'include']
    # ---- ARM7 ----
    f7 = ['-DSDK_ARM7', f'-I{overlay(7)}', *[f'-I{p}' for p in inc], f'-I{ROOT / "player/sound"}', *base]
    patched = OUT / 'arm7src'
    patched.mkdir(parents=True, exist_ok=True)
    srcs = []
    for f in sorted(COMMUNITY_ARM7.glob('*.c')):
        text = f.read_text(encoding='latin-1')
        if f.name == 'snd_channel.c':
            # Tell the chip model about channel reprogramming (see chip.c).
            text = '#include "chip.h"\n' + text
            for fn in ('SND_SetupChannelPcm', 'SND_SetupChannelPsg', 'SND_SetupChannelNoise', 'SND_StopChannel'):
                text = re.sub(rf'(\n(?:void|BOOL) {fn}\([^)]*\)\s*\{{)', r'\1 snd7_chip_touch(chNo);', text)
        (patched / f.name).write_text(text, encoding='latin-1')
        srcs.append(patched / f.name)
    srcs += [common / n for n in ('snd_util.c', 'snd_bank.c', 'snd_work.c', 'snd_alarm.c', 'snd_command.c',
                                  'snd_data.c')]
    srcs += [ROOT / 'player/sound/chip.c', ROOT / 'player/sound/os_stub.c', ROOT / 'player/sound/arm7_main.c',
             ROOT / 'player/sound/sys_stub.c']
    # snd_util.c reads the pitch/volume tables from the ARM7 BIOS on TS
    # hardware; without SDK_TS it uses the same tables compiled in.
    objs = [compile_c(s, OUT / 'obj7' / (s.stem + '.o'),
                      [*f7, '-USDK_TS'] if s.name == 'snd_util.c' else f7) for s in srcs]
    dll = ROOT / 'build/player/snd7.dll'
    r = subprocess.run([str(ZIG), 'cc', '-target', TARGET, '-shared', *map(str, objs), '-o', str(dll)],
                       capture_output=True, text=True)
    if r.returncode:
        sys.exit('snd7 link failed:\n' + r.stderr[-4000:])
    print('built', dll)
    return build9(base, inc)


def build9(base, inc):
    """ARM9 side, returned as objects for the player to link."""
    common = NITRO / 'build/libraries/snd/common/src'
    f9 = ['-DSDK_ARM9', f'-I{overlay(9)}', f'-I{NNS / "build/libraries/fnd/include"}', *[f'-I{p}' for p in inc], f'-I{ROOT / "player/sound"}', *base]
    srcs = [NITRO / 'build/libraries/snd/ARM9/src/snd_interface.c']
    srcs += [common / n for n in ('snd_main.c', 'snd_command.c', 'snd_alarm.c', 'snd_work.c', 'snd_util.c',
                                  'snd_bank.c', 'snd_data.c')]
    # Streams and output effects are unused by microgames (and need CodeWarrior extensions).
    srcs += sorted(p for p in (NNS / 'build/libraries/snd/src').glob('*.c') if p.name not in ('output_effect.c', 'sndarc_stream.c', 'stream.c'))
    srcs += sorted(p for p in (NNS / 'build/libraries/fnd/src').glob('*.c') if p.name != 'archive.c')
    srcs += [ROOT / 'player/sound/os_stub.c', ROOT / 'player/sound/arm9_main.c', ROOT / 'player/sound/arm9_stub.c']
    return [compile_c(s, OUT / 'obj9' / (s.stem + ('_nns' if 'NitroSystem' in str(s) else '') + '.o'), f9)
            for s in srcs]


if __name__ == '__main__':
    build()
