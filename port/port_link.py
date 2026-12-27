"""Link stage of the native port (called from build.py).

1. Library objects: every global or static the retail code keeps at a known
   address is turned into a reference to `_target_XXXXXXXX`, so the native
   library uses the game's memory exactly where the cartridge code does.
   Addresses come from sdk_sources.json (symbol -> address for each matched
   function) and, for statics, from the Metrowerks object of the same file.
2. Every `target_XXXXXXXX` (and bound library name) still undefined becomes an
   absolute symbol at its DS address (abs.s).
3. port_table.c lists every ARM9 function: native code, a runtime replacement
   (HLE_FN in port/runtime), or the ARM interpreter.
4. Link and reserve the DS address range in the executable.
"""
import json
import re
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

from coff import Coff

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / 'build/port'
ZIG = ROOT / 'tools/python/ziglang/zig.exe'
TARGET = 'x86-windows-gnu'
MODULE_ID = {'main': 0, 'itcm': 1, 'dtcm': 2}
TARGET_RE = re.compile(r'(?:target|method)_([0-9a-f]{8})')
TYPE_INFO = re.compile(r'_ZTI\d+Rtti_([0-9a-f]{8})$')  # the game's own type information, for dynamic_cast
# Standard C names the library code also uses: the host C library serves them
# (same behaviour), so they are not redirected to the game's copies.
LIBC = set('''memcpy memmove memset memcmp memchr strlen strcpy strncpy strcmp strncmp strcat strncat strchr
strrchr strstr sprintf snprintf vsprintf vsnprintf printf atoi atol abs labs malloc free calloc realloc qsort
bsearch tolower toupper isalpha isdigit isspace isupper islower isxdigit isalnum isprint ispunct strtol strtoul
atexit exit abort rand srand wcslen sscanf'''.split())
# Every name the host C runtime exports: the game's MSL defines many of them
# (fopen, fread, ...), and those must not replace the host's.
for _def in (ROOT / 'tools/python/ziglang/lib/libc/mingw/lib-common').glob('*.def*'):
    if _def.name.startswith(('api-ms-win-crt', 'ucrtbase', 'msvcrt')):
        for _line in _def.read_text(errors='replace').splitlines():
            _m = re.match(r'\s*([A-Za-z_]\w*)', _line)
            if _m and _m.group(1) not in ('LIBRARY', 'EXPORTS', 'F_X86_ANY', 'F_ARM_ANY', 'F_X64', 'F_I386', 'DATA'):
                LIBC.add(_m.group(1))


def module_id(name):
    return MODULE_ID[name] if name in MODULE_ID else 3 + int(name[2:])


def mwcc_symbols(source, version, mode):
    """{name: (section, offset)} for data in the Metrowerks object of a file."""
    from elftools.elf.elffile import ELFFile
    lib = source.split('/')[1]
    rel = Path(source).relative_to(Path('tools') / lib).with_suffix('.o')
    path = ROOT / 'build/sdk' / version.replace('/', '_') / mode / lib / rel
    if not path.exists():
        return {}, {}
    result, sections = {}, {}
    with path.open('rb') as f:
        elf = ELFFile(f)
        for s in elf.get_section_by_name('.symtab').iter_symbols():
            idx = s['st_shndx']
            if not isinstance(idx, int) or idx == 0:
                continue
            sec = elf.get_section(idx).name
            if s['st_info']['type'] == 'STT_SECTION':
                sections[sec] = idx
            elif s['st_info']['type'] == 'STT_OBJECT' and s.name and not s.name.startswith('@'):
                result[s.name] = (sec, s['st_value'])
    return result, sections


def unit_addresses(fs):
    """Name -> DS address for the data and functions a library file uses."""
    bindings = {}
    for f in fs:
        for name, addr in f.path.get('bindings', {}).items():
            bindings.setdefault(name, addr)
    # The layout of the variables comes from a version that is known to have
    # them at a retail address; versions of a file can differ in it.
    laid_out = [(f.path['version'], f.path['mode']) for f in fs
                if any(n in ('.bss', '.data', '.sbss', '.sdata', '.rodata') for n in f.path.get('bindings', {}))]
    unit = fs[0].path['unit_version']
    version, mode = unit if unit in laid_out or not laid_out else max(laid_out, key=laid_out.count)
    data, _ = mwcc_symbols(fs[0].path['source'], version, mode)
    # Section bases: from a section-relative binding, or a named object.
    base = {}
    for name, addr in bindings.items():
        if name.startswith('.') and name in ('.bss', '.data', '.sbss', '.sdata', '.rodata'):
            base.setdefault(name, addr)
    for name, (sec, off) in data.items():
        if name in bindings and sec not in base:
            base[sec] = bindings[name] - off
    addresses = {n: a for n, a in bindings.items() if not n.startswith(('.', '@'))}
    for name, (sec, off) in data.items():
        if sec in base:
            addresses.setdefault(name, base[sec] + off)
    return addresses


def static_local_name(native):
    """clang names a function's static local `func.var`."""
    m = re.fullmatch(r'_?\w+\.(\w+)', native)
    return m.group(1) if m else None


def rebind_library(obj, addresses, functions, out):
    """Patch one library object; returns {function name: native symbol}."""
    c = Coff(obj.read_bytes())
    natives = {}
    mw_locals = defaultdict(list)
    for name in addresses:
        if '$' in name:
            mw_locals[name.split('$')[0]].append(name)
    for s in list(c.symbols):
        if s.storage not in (2, 3) or s.name.startswith('.') or s.name.startswith('@'):
            continue
        cname = s.name[1:] if s.name.startswith('_') else s.name
        if s.section > 0 and c.is_code(s):
            if cname in functions:
                if s.storage == 3:
                    c.make_external(s, f'_port_{functions[cname]}')
                natives[cname] = s.name
            continue
        if s.section > 0:  # data defined here
            addr = addresses.get(cname)
            if addr is None:
                local = static_local_name(cname)
                cands = mw_locals.get(local, []) if local else []
                if len(cands) == 1:
                    addr = addresses[cands[0]]
            if addr is not None:
                c.make_undefined(s, f'_target_{addr:08x}')
        elif s.section == 0 and s.storage == 2:  # undefined reference
            addr = addresses.get(cname)
            if addr is not None and cname not in functions:
                c.make_undefined(s, f'_target_{addr:08x}')
    out.write_bytes(c.save())
    return natives


def runtime_hle_names():
    names = set()
    for p in (ROOT / 'port/runtime').glob('*.c'):
        names |= set(re.findall(r'HLE_FN\((\w+)\)', p.read_text(encoding='latin-1')))
    return names


def link(parts, funcs, units, arity):
    sys.path.insert(0, str(ROOT / 'scripts'))
    rebound = OUT / 'rebound'
    rebound.mkdir(exist_ok=True)
    symbol_of = {}       # (module, addr) -> native symbol
    object_of = {}       # (module, addr) -> object file
    objects = set()
    all_addresses = {}
    # Every library name with a known retail address: bindings of all matched
    # functions, then the function names of the symbol lists. The file also
    # holds the European version's functions, whose addresses differ.
    for impl, info in json.loads((ROOT / 'data/sdk_sources.json').read_text()).items():
        if '_usa_' not in impl:
            continue
        for n, a in info.get('bindings', {}).items():
            if not n.startswith(('.', '@')):
                all_addresses.setdefault(n, a)
    for f in funcs:
        if f.kind == 'library':
            all_addresses.setdefault(f.impl, f.addr)
    for line in (ROOT / 'config/usa/sdk-reference-symbols.tsv').read_text().splitlines()[1:]:
        p = line.split('\t')
        all_addresses.setdefault(p[3], int(p[1], 16))
    for f in funcs:
        all_addresses.setdefault(f.name, f.addr)
    # Linker-generated constants of the retail build (from its memory layout).
    overlay_end = max(p.base + len(p.data) + p.bss for p in parts.values() if p.name.startswith('ov'))
    main_end = max(overlay_end, 0x021de4e0)
    all_addresses.update({
        # The heap starts after the highest overlay (ov030), as in retail's
        # OS_GetInitArenaLo; any lower and loading the network code overwrites it.
        'SDK_MAIN_ARENA_LO': 0x02256900, 'SDK_SECTION_ARENA_EX_START': 0x023e0000,
        'SDK_SECTION_ARENA_DTCM_START': 0x027e0080, 'SDK_SECTION_ARENA_ITCM_START': 0x01ffe240,
        'SDK_AUTOLOAD_DTCM_START': 0x027e0000, 'SDK_SYS_STACKSIZE': 0, 'SDK_IRQ_STACKSIZE': 0x400,
        'SDK_OVERLAYTABLE_DIGEST': 0, 'SDK_OVERLAY_DIGEST': 0})
    # ---- library units ----
    for key, fs in units.items():
        obj = fs[0].unit
        if not obj:
            continue
        addresses = unit_addresses(fs)
        for n, a in addresses.items():
            all_addresses.setdefault(n, a)
        functions = {f.impl: f'{f.module}_{f.addr:08x}' for f in fs}
        out = rebound / obj.name
        natives = rebind_library(obj, addresses, functions, out)
        objects.add(out)
        for f in fs:
            if f.impl in natives:
                sym = natives[f.impl]
                symbol_of[(f.module, f.addr)] = sym
                object_of[(f.module, f.addr)] = out
    # ---- per-function units ----
    for f in funcs:
        if f.kind != 'function' or not f.unit:
            continue
        c = Coff(f.unit.read_bytes())
        changed = False
        sym = None
        for s in c.symbols:
            if s.section > 0 and s.storage == 2 and c.is_code(s) and f.impl in s.name:
                sym = s.name
            elif s.section > 0 and s.storage == 2 and not c.is_code(s) and TARGET_RE.search(s.name):
                c.make_undefined(s, s.name)  # a prelude defined DS data: use the DS address
                changed = True
        if not sym:
            continue
        out = f.unit
        if changed:
            out = rebound / f.unit.name
            out.write_bytes(c.save())
        objects.add(out)
        symbol_of[(f.module, f.addr)] = sym
        object_of[(f.module, f.addr)] = out
    # What check_native.py needs to compare each native function with the
    # retail code: its object and symbol, what it returns, and the addresses
    # behind the names the objects leave undefined.
    (OUT / 'units.json').write_text(json.dumps({
        'units': [(f'{f.module}:{f.addr:x} {f.name}', f.module, f.addr, f.size, f.mode, symbol_of[(f.module, f.addr)],
                   str(object_of[(f.module, f.addr)]), f.returns, f.params) for f in funcs if (f.module, f.addr) in symbol_of],
        'narrow': {f'{f.addr:x}': f.returns for f in funcs if f.returns not in (0, 1, 2)},
        'declared': {f'{a:x}': n for (m, a), n in arity.items()},
        'names': {n: a for n, a in all_addresses.items() if n not in LIBC}}))
    # ---- runtime ----
    hle = runtime_hle_names()
    name_index = defaultdict(list)
    for f in funcs:
        name_index[f.name].append(f)
        if f.kind == 'library':
            name_index[f.impl].append(f)
    ref = defaultdict(set)
    for line in (ROOT / 'config/usa/sdk-reference-symbols.tsv').read_text().splitlines()[1:]:
        p = line.split('\t')
        ref[p[3]].add((p[0], int(p[1], 16)))
    by_addr = {(f.module, f.addr): f for f in funcs}
    hle_of = {}
    for name in hle:
        # (The reference list has a few names at two addresses: a routine's own name counts first.)
        targets = [(f.module, f.addr) for f in name_index.get(name, [])] + [
            k for k in ref.get(name, ()) if k in by_addr and by_addr[k].name not in hle]
        if not targets:
            print('warning: HLE_FN for unknown routine', name)
        for k in targets:
            hle_of[k] = f'_hle_{name}'
    # ---- function table ----
    lines = ['/* Generated by port/build.py. */', '#include "ds.h"']
    entries = []
    for f in sorted(funcs, key=lambda f: (module_id(f.module), f.addr)):
        key = (f.module, f.addr)
        if key in hle_of:
            kind, sym = 'FN_HLE', hle_of[key]
        elif key in symbol_of:
            kind, sym = 'FN_NATIVE', symbol_of[key]
        else:
            kind, sym = 'FN_INTERP', None
        ref_name = 'n%d' % len(entries)
        if sym:
            lines.append(f'extern char {ref_name}[] __asm__("{sym}");')
        entries.append(f'{{{module_id(f.module)}, {kind}, {int(f.mode == "thumb")}, 0x{f.addr:08x}, 0x{f.size:x}, '
                       f'{ref_name if sym else 0}, "{f.name}"}}')
    lines.append('const PortFunc port_funcs[] = {\n  ' + ',\n  '.join(entries) + '\n};')
    lines.append(f'const int port_func_count = {len(entries)};')
    # Calls into the middle of another function (extra entry points of the
    # runtime's 64-bit division): the interpreter runs them.
    import bisect
    starts = defaultdict(list)
    for f in funcs:
        starts[f.module].append((f.addr, f.size))
    for v in starts.values():
        v.sort()
    mid = set()
    for rel in [ROOT / 'config/usa/arm9/relocs.txt', ROOT / 'config/usa/arm9/itcm/relocs.txt',
                *sorted((ROOT / 'config/usa/arm9/overlays').glob('*/relocs.txt'))]:
        for m in re.finditer(r'from:0x(\w+) kind:(\w+) to:0x(\w+) module:(\w+)', rel.read_text()):
            if 'call' not in m.group(2) and 'branch' not in m.group(2):
                continue
            to, mod, fr = int(m.group(3), 16) & ~1, m.group(4), int(m.group(1), 16)
            st = starts.get(mod)
            if not st:
                continue
            i = bisect.bisect_right(st, (to, 1 << 40)) - 1
            j = bisect.bisect_right(st, (fr, 1 << 40)) - 1
            if i >= 0 and st[i][0] != to and to < st[i][0] + st[i][1] and (rel.parent.name != mod or i != j):
                mid.add((module_id(mod), to))
    lines.append('const u32 port_entries[][2] = {' + ', '.join(f'{{{m}, 0x{a:08x}}}' for m, a in sorted(mid)) + (', ' if mid else '') + '{0, 0}};')
    lines.append(f'const int port_entry_count = {len(mid)};')
    gen = OUT / 'gen'
    gen.mkdir(exist_ok=True)
    (gen / 'port_table.c').write_text('\n'.join(lines) + '\n')
    want = ['OSi_ThreadInfo', 'OS_IRQTable', 'OSi_IrqThreadQueue']
    (gen / 'port_symbols.h').write_text(''.join(f'#define SYM_{n} 0x{all_addresses[n]:08x}u\n' for n in want if n in all_addresses))
    from collections import Counter
    print('function table:', Counter(e.split(', ')[1] for e in entries))
    # ---- runtime objects ----
    runtime = sorted((ROOT / 'port/runtime').glob('*.c')) + sorted((ROOT / 'port/runtime').glob('*.s'))
    robjs = []
    for src in runtime + [gen / 'port_table.c']:
        o = OUT / 'runtime' / (src.stem + '.o')
        o.parent.mkdir(exist_ok=True)
        r = subprocess.run([str(ZIG), 'cc', '-target', TARGET, '-O2', '-g', '-std=gnu11', '-fno-strict-aliasing', '-fwrapv', '-fno-auto-import',
                            f'-I{ROOT / "port/runtime"}', f'-I{gen}', '-c', str(src), '-o', str(o)],
                           capture_output=True, text=True)
        if r.returncode:
            sys.exit(f'runtime compile failed: {src}\n{r.stderr[-3000:]}')
        robjs.append(o)
    # ---- absolute symbols for everything still undefined ----
    thumb = {f.addr for f in funcs if f.mode == 'thumb'}
    defined, undefined = set(), set()
    dedup = OUT / 'dedup'
    dedup.mkdir(exist_ok=True)
    final = []
    # Runtime first, so its definitions win; then a symbol defined again
    # (the same header helper or library file compiled twice) becomes a
    # reference to the first definition. COMDAT sections are left to the linker.
    # Calls by name to a replaced routine (library code calling its own file's
    # functions directly) go to the replacement too; the original stays
    # reachable as NAME__native.
    hle_names = sorted(n for n in hle if n != 'name' and n not in LIBC)  # the runtime uses the host's own
    alias = gen / 'hle_alias.s'
    alias.write_text('.text\n' + ''.join(f'.globl _{n}\n_{n}:\n jmp _hle_{n}\n' for n in hle_names))
    ao = OUT / 'runtime/hle_alias.o'
    subprocess.run([str(ZIG), 'cc', '-target', TARGET, '-c', str(alias), '-o', str(ao)], check=True)
    robjs.append(ao)
    hle_set = set(hle_names)
    runtime_set = set(robjs)
    for o in robjs + sorted(objects):
        c = Coff(o.read_bytes())
        changed = False
        for s in c.symbols:
            if s.storage == 2 and s.section > 0:
                bare = s.name[1:] if s.name.startswith('_') else s.name
                if o not in runtime_set and bare in hle_set and f'_{bare}__native' not in defined:
                    c.make_external(s, f'_{bare}__native')
                    defined.add(f'_{bare}__native')
                    changed = True
                elif o not in runtime_set and bare in LIBC:
                    # The game's own C library routine: reachable by its DS
                    # address, but the host C library keeps the plain name.
                    c.make_external(s, f'__game_{bare}{len(final)}')
                    changed = True
                elif s.name in defined and not c.mergeable(s):
                    c.make_external(s, f'{s.name}__dup{len(final)}')
                    changed = True
                else:
                    defined.add(s.name)
            elif s.storage == 2 and s.section == 0 and s.value == 0:
                undefined.add(s.name)
        if changed:
            o = dedup / o.name
            o.write_bytes(c.save())
        final.append(o)
    objects = set(final) - set(robjs)
    lines = []
    unresolved = []
    for name in sorted(undefined - defined):
        m = TARGET_RE.search(name) or TYPE_INFO.search(name)
        bare = name[1:] if name.startswith('_') else name
        if m:
            addr = int(m.group(1), 16)
        elif bare in all_addresses and bare not in LIBC:
            addr = all_addresses[bare]
        else:
            unresolved.append(name)
            continue
        if addr in thumb:
            addr |= 1
        lines.append(f'.globl {name}\n.set {name}, 0x{addr:08x}')
    (gen / 'abs.s').write_text('\n'.join(lines) + '\n')
    (OUT / 'unresolved.txt').write_text('\n'.join(unresolved) + '\n')
    print('absolute symbols:', len(lines), 'unresolved:', len(unresolved))
    o = OUT / 'runtime/abs.o'
    subprocess.run([str(ZIG), 'cc', '-target', TARGET, '-c', str(gen / 'abs.s'), '-o', str(o)], check=True)
    exe = OUT / 'wwdiy.exe'
    rsp = OUT / 'link.rsp'

    def run_link(extra):
        rsp.write_text('\n'.join(f'"{p.as_posix()}"' for p in sorted(objects) + robjs + [o] + extra))
        return subprocess.run([str(ZIG), 'cc', '-target', TARGET, f'@{rsp}', '-o', str(exe), '-lgdi32', '-luser32', '-ldbghelp', '-lcomdlg32', '-lshell32', '-lgdiplus',
                               '-lwinmm', '-Wl,--image-base=0x00400000'], capture_output=True, text=True)

    r = run_link([])
    reported = set(re.findall(r'undefined symbol: ([^\r\n]+)', r.stderr))
    # lld prints C++ names demangled; nothing in the C runtime is Itanium-mangled.
    missing = sorted(n for n in unresolved if n in reported or n.startswith('__Z'))
    (OUT / 'link1.log').write_text(r.stderr)
    if missing:
        # Names nothing defines (networking internals, unit-test code) get a
        # stub that reports the name if it is ever called.
        stubs = ['.text']
        for i, n in enumerate(missing):
            stubs += [f'.globl "{n}"', f'"{n}":', f'pushl $unres{i}', 'call _port_unresolved']
        stubs.append('.section .rdata')
        stubs += [f'unres{i}: .asciz "{n}"' for i, n in enumerate(missing)]
        stub = gen / 'unresolved.s'
        stub.write_text('\n'.join(stubs) + '\n')
        so = OUT / 'runtime/unresolved.o'
        subprocess.run([str(ZIG), 'cc', '-target', TARGET, '-c', str(stub), '-o', str(so)], check=True)
        (OUT / 'unresolved.txt').write_text('\n'.join(missing) + '\n')
        print('stubbed', len(missing), 'undefined names (build/port/unresolved.txt)')
        r = run_link([so])
    if r.returncode:
        (OUT / 'link.log').write_text(r.stderr)
        sys.exit('link failed (build/port/link.log):\n' + r.stderr[-3000:])
    import pe_reserve
    pe_reserve.reserve(str(exe))
    print('linked', exe)
