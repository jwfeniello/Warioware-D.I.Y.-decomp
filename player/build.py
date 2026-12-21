"""Build the native microgame player from the decompiled engine.

Collects every engine and game-data function a microgame needs (the call
closure of the engine entry points), compiles each one's decompiled C/C++
natively for 32-bit Windows (the engine structs assume 32-bit pointers), and
links them with the host layer in this folder: window, input, rendering and
the handful of DS library routines the engine calls.

    python player/build.py          -> build/player/wwdiy_player.exe
"""
import csv, re, struct, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'scripts'))
sys.argv = sys.argv[:1]  # small_function_context reads argv at import
from modules import modules
from small_function_context import calls
from source_names import link_view
from src_layout import find, nonmatching, link_text


def source_text(path):
    """A source with its link names (target_XXXXXXXX, ..._usa_...), as compiled."""
    return link_view(link_text(path))

OUT = ROOT / 'build/player'
ZIG = ROOT / 'tools/python/ziglang/zig.exe'
TARGET = 'x86-windows-gnu'

# Engine entry points the host calls.
ROOTS = [('itcm', 0x01ffae8c), ('itcm', 0x01ff9e48), ('itcm', 0x01ff9ccc), ('main', 0x020346c0),
         # The microgame screen's sound methods (Display slots 15-17, 19, 20).
         ('main', 0x02033c84), ('main', 0x02033ed4), ('main', 0x02033f14), ('main', 0x0203411c),
         ('main', 0x02034144)]
# Library code starts here in main; calls into it go to Nintendo's libraries
# (sound) or to platform.c instead of the decomp.
LIBRARY = 0x02088000
# Library routines supplied by host/platform.c instead of the decomp.
HOST = {0x020b3f68, 0x020b4174, 0x0209561c, 0x020b68d0, 0x020a7c48, 0x0208f860, 0x02032284,
        0x02095568, 0x020a8c44,
        0x02005ba4}  # PlaySoundEffect: m2c lost its arguments; host.cpp has it
# Our symbol names that differ from the NitroSystem API name.
LIBRARY_NAMES = {'NNS_SndPlayerSetTrackPan': 'NNS_SndPlayerSetTrackPan'}
# Behaviour-checked (not byte-matching) sources for functions without an exact one.
EXTRA = {
    0x01ff90e4: 'mw_calls_typed_size_itcm_01ff90e4_usa_ResetMicrogameObjectState_arm.cpp',
    0x01ffc2e4: 'mw_calls_typed_size_itcm_01ffc2e4_usa_Function_arm.cpp',
}
# m2c sometimes drops arguments that ARM passes through unchanged in r0-r3;
# the DS code is still right, but a native call needs them spelled out.
PASSTHROUGH = {
    'main_02030a34_usa_m2c_sweep_sp2p4_byte': [('if (target_02030964() == 0)', 'if (target_02030964(arg0, arg1) == 0)')],
}
DEF = re.compile(r'^[A-Za-z_][\w \*]*?\b((?:itcm|main)_[0-9a-f]{8}_usa_\w*)\s*\(([^;{]*)$|^[A-Za-z_][\w \*]*?\b((?:itcm|main)_[0-9a-f]{8}_usa_\w*)\s*\([^;]*\)\s*\{?\s*$')


def closure(parts, names):
    ext = {m.name: (m.base, m.base + len(m.data)) for m in parts}

    def res(mod, t):
        lo, hi = ext[mod]
        if lo <= t < hi and (mod, t) in names:
            return mod
        return next((x for x in ('main', 'itcm', 'dtcm') if (x, t) in names), None)

    graph = {}
    for mod, src, t in calls(parts):
        tm = res(mod, t)
        if tm:
            graph.setdefault((mod, src), set()).add((tm, t))
    seen, stack = set(), list(ROOTS)
    while stack:
        k = stack.pop()
        if k in seen:
            continue
        seen.add(k)
        if k[1] not in HOST and not (k[0] == 'main' and k[1] >= LIBRARY):
            stack.extend(graph.get(k, ()))
    return sorted(k for k in seen if k[1] not in HOST)


def function_text(lines, impl):
    """Return (prelude, definition) for `impl` in a source file."""
    start = next(i for i, l in enumerate(lines) if re.search(r'\b' + impl + r'\s*\(', l) and ';' not in l
                 and not l.lstrip().startswith(('//', '#')))
    first_def = next((i for i, l in enumerate(lines) if DEF.match(l)), start)
    prelude = lines[:min(first_def, start)]
    depth, seen, body = 0, False, []
    for l in lines[start:]:
        body.append(l)
        depth += l.count('{') - l.count('}')
        seen |= '{' in l
        if seen and depth <= 0:
            break
    return prelude, body


def fake_io(text):
    # The divider/square-root registers (0x04000280-0x040002bf) become a host
    # array. Other constants such as 0x4000000 are ordinary numbers.
    return re.sub(r'\b0x0?40002([89ab][0-9a-fA-F])\b', lambda m: f'((unsigned)wwdiy_io + 0x2{m.group(1)})', text)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    parts = list(modules('usa'))
    names = {(m.name, a): n for m in parts for n, _, _, a in m.symbols}
    index = {(r['module'], int(r['address'], 16)): r
             for r in csv.DictReader(open(ROOT / 'data/functions.tsv'), delimiter='\t') if r['region'] == 'usa'}
    funcs = closure(parts, names)
    impl_of, units = {}, []
    for mod, a in funcs:
        if mod == 'main' and a >= LIBRARY:
            name = names[(mod, a)]
            impl_of[a] = LIBRARY_NAMES.get(name, name)
            continue
        if a in EXTRA:
            path = find(EXTRA[a])   # by build name
            impl = re.search(r'((?:itcm|main)_[0-9a-f]{8}_usa_\w+)\s*\(', source_text(path)).group(1)
        elif index.get((mod, a), {}).get('implementation'):
            r = index[(mod, a)]
            impl, path = r['implementation'], ROOT / r['source'].split('#')[0]
        else:
            # Not byte-matching: use the behaviour-checked source.
            hits = [h for h in nonmatching('usa', f'*_{mod}_{a:08x}_usa_*') if h.suffix in ('.c', '.cpp')]
            if not hits:
                sys.exit(f'no source for {mod} {a:08x} {names[(mod, a)]}')
            path = hits[0]
            impl = re.search(rf'({mod}_{a:08x}_usa_\w+)\s*\(', source_text(path)).group(1)
        impl_of[a] = impl
        units.append((a, impl, path))
    defines = [f'-Dtarget_{a:08x}={impl}' for a, impl in impl_of.items()]
    # Each function becomes its own translation unit: the file's prelude
    # (types, prototypes) plus the one definition.
    gen = OUT / 'src'
    gen.mkdir(exist_ok=True)
    data_refs = set()
    jobs = []
    for a, impl, path in units:
        lines = source_text(path).splitlines()
        prelude, body = function_text(lines, impl)
        text = '#include "fake_io.h"\n' + '\n'.join(prelude + body) + '\n'
        for old, new in PASSTHROUGH.get(impl, ()):
            assert old in text, (impl, old)
            text = text.replace(old, new)
        # Some matching sources call an alias (target_XXXXXXXX_aNNN) of a
        # function to steer the compiler; natively it is the function itself.
        text = re.sub(r'^.*extern [^;]*target_[0-9a-f]{8}_a\d+\(.*\n', '', text, flags=re.M)
        text = re.sub(r'(target_[0-9a-f]{8})_a\d+', r'\1', text)
        text = fake_io(text)
        data_refs |= set(re.findall(r'target_([0-9a-f]{8})', text))
        unit = gen / f'{impl}{path.suffix}'
        unit.write_text(text)
        jobs.append(unit)
    # Data the engine reads (tables, random state) comes from the ROM image.
    # Symbol addresses (functions and data) bound each table's size.
    starts = sorted({int(m.group(1), 16) for f in (ROOT / 'config/usa/arm9').rglob('symbols.txt')
                     if 'overlays' not in f.parts for m in re.finditer(r'addr:0x([0-9a-f]+)', f.read_text())})
    data = ['/* Generated by player/build.py: engine data copied from the USA ROM. */']
    for ref in sorted(data_refs):
        a = int(ref, 16)
        if a in impl_of or a in HOST:
            continue
        m = next((m for m in parts if m.name in ('main', 'itcm', 'dtcm') and m.base <= a < m.base + len(m.data) + 0x200000), None)
        if m is None:
            continue
        i = starts.index(a) if a in starts else None
        n = min((starts[i + 1] - a) if i is not None and i + 1 < len(starts) else 4, 0x4000)
        off = a - m.base
        blob = m.data[off:off + n] if off < len(m.data) else b''
        blob = blob + bytes(n - len(blob))
        data.append(f'__attribute__((aligned(4))) unsigned char target_{ref}[{n}] = {{{",".join(map(str, blob))}}};')
    # Microgame palettes: background and objects (GPBaseB/GPBaseO.NCLR, palette 0).
    for name, file in (('bg', 'GPBaseB'), ('obj', 'GPBaseO')):
        nclr = (ROOT / f'extract/usa/files/E/Menu/GPB/{file}.NCLR').read_bytes()
        colors = struct.unpack_from('<16H', nclr, 0x28)
        data.append(f'unsigned short wwdiy_palette_{name}[16] = {{{",".join(map(str, colors))}}};')
    (gen / 'rom_data.c').write_text('\n'.join(data) + '\n')
    jobs.append(gen / 'rom_data.c')
    jobs += [ROOT / 'player/platform.c', ROOT / 'player/host.cpp']
    sys.path.insert(0, str(ROOT / 'player/sound'))
    import build_sound
    sound_objs = build_sound.build()
    flags = ['-target', TARGET, '-O1', '-w', '-fwrapv', '-fno-strict-aliasing', '-fsigned-char',
             '-D__clz=__builtin_clz', '-Wno-error=implicit-int', '-Wno-error=implicit-function-declaration', '-Wno-error=int-conversion', '-Wno-error=incompatible-pointer-types', f'-I{ROOT / "include"}', f'-I{ROOT / "player"}', f'-I{ROOT}', *defines]
    objs = []

    def compile_one(src):
        obj = OUT / 'obj' / (src.stem + '.o')
        obj.parent.mkdir(exist_ok=True)
        lang = ['c++', '-std=gnu++14'] if src.suffix == '.cpp' else ['cc', '-std=gnu89']
        r = subprocess.run([str(ZIG), lang[0], lang[1], *flags, '-c', str(src), '-o', str(obj)],
                           capture_output=True, text=True)
        if r.returncode:
            return src, r.stderr[-3000:]
        return obj, None

    with ThreadPoolExecutor(4) as pool:
        for obj, err in pool.map(compile_one, jobs):
            if err:
                sys.exit(f'compile failed: {obj}\n{err}')
            objs.append(obj)
    exe = OUT / 'wwdiy_player.exe'
    # Loaded above 0x02000000: the SDK sound code tells command-list pointers
    # from small messages by comparing against the DS main memory base.
    r = subprocess.run([str(ZIG), 'c++', '-target', TARGET, *map(str, objs), *map(str, sound_objs),
                        '-o', str(exe), '-lgdi32', '-luser32', '-lwinmm', '-Wl,--image-base=0x20000000'],
                       capture_output=True, text=True)
    if r.returncode:
        sys.exit('link failed:\n' + r.stderr[-4000:])
    print(f'{len(units)} decompiled functions -> {exe}')


if __name__ == '__main__':
    main()
