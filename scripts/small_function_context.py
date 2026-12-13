"""Dump context (source + callers + callees) for small unnamed USA game functions, for naming."""
import csv, re, struct, sys, collections
from modules import ROOT, modules

def lib(r):
    a = int(r['address'], 16); s = r['implementation'] + r['source']
    return any(k in s for k in ('sdk', 'gamespy', 'tools/')) or r['module'] == 'ov030' or \
        (r['module'] == 'main' and 0x02050000 <= a < 0x02088000)

def source_text(spec, impl):
    path, _, anchor = spec.partition('#')
    try:
        lines = (ROOT / path).read_text(errors='replace').splitlines()
    except OSError:
        return ''
    if anchor.startswith('L'):
        i = int(anchor[1:]) - 1
    else:
        i = next((k for k, l in enumerate(lines) if impl in l or anchor in l), 0)
    out = []
    depth = 0; seen = False
    for l in lines[i:i + MAX_LINES]:
        out.append(l); depth += l.count('{') - l.count('}'); seen |= '{' in l
        if seen and depth <= 0: break
    return '\n'.join(out)

def calls(parts):
    """caller-module/address -> callees, by scanning ARM BL/BLX and Thumb BL pairs."""
    edges = []
    for m in parts:
        for name, mode, size, addr in m.symbols:
            off = addr - m.base; code = m.data[off:off + size]
            if mode == 'arm':
                for k in range(0, len(code) - 3, 4):
                    w = struct.unpack_from('<I', code, k)[0]
                    if (w & 0x0f000000) == 0x0b000000 or (w & 0xfe000000) == 0xfa000000:
                        d = ((w & 0xffffff) ^ 0x800000) - 0x800000
                        t = addr + k + 8 + d * 4 + (((w >> 24) & 1) * 2 if (w >> 28) == 0xf else 0)
                        edges.append((m.name, addr, t))
            else:
                for k in range(0, len(code) - 3, 2):
                    h1, h2 = struct.unpack_from('<HH', code, k)
                    if (h1 & 0xf800) == 0xf000 and (h2 & 0xe800) == 0xe800:
                        d = (((h1 & 0x7ff) << 12 | (h2 & 0x7ff) << 1) ^ 0x400000) - 0x400000
                        t = addr + k + 4 + d
                        if (h2 & 0xf800) == 0xe800: t &= ~3
                        edges.append((m.name, addr, t))
    return edges

MAX_LINES = 90

def main(max_bytes=int(sys.argv[1]) if len(sys.argv) > 1 else 47):
    # Optional: min_bytes, comma-separated modules, 'all' to include already-named functions.
    global MAX_LINES
    min_bytes = int(sys.argv[2]) if len(sys.argv) > 2 else 0
    only = set(sys.argv[3].split(',')) if len(sys.argv) > 3 and sys.argv[3] != '-' else None
    include_named = len(sys.argv) > 4 and sys.argv[4] == 'all'
    if include_named: MAX_LINES = 400
    rows = list(csv.DictReader(open(ROOT / 'data/functions.tsv'), delimiter='\t'))
    usa = [r for r in rows if r['region'] == 'usa']
    parts = list(modules('usa'))
    names = {}
    for m in parts:
        for n, _, _, a in m.symbols: names[(m.name, a)] = n
    by_addr = collections.defaultdict(list)
    for m in parts:
        for n, _, _, a in m.symbols: by_addr[a].append((m.name, n))
    # Overlays share address ranges, so resolve a call inside the caller's own module
    # first, then in the always-loaded main/itcm/dtcm.
    extent = {m.name: (m.base, m.base + len(m.data)) for m in parts}
    def resolve(mod, t):
        lo, hi = extent[mod]
        if lo <= t < hi and (mod, t) in names: return mod
        return next((m for m in ('main', 'itcm', 'dtcm') if (m, t) in names), None)
    callers = collections.defaultdict(list); callees = collections.defaultdict(list)
    for mod, src, t in calls(parts):
        tm = resolve(mod, t)
        if tm is None: continue
        callers[(tm, t)].append(names.get((mod, src), hex(src)))
        callees[(mod, src)].append(names[(tm, t)])
    for r in usa:
        a = int(r['address'], 16)
        sym = names.get((r['module'], a), r['symbol'])
        if (not include_named and not sym.startswith('func_')) or lib(r) or not min_bytes <= int(r['bytes']) <= max_bytes: continue
        if only and r['module'] not in only: continue
        print(f"### {r['module']} {r['address']} {sym} {r['bytes']}B")
        print('callers:', ', '.join(sorted(set(callers[(r['module'], a)]))[:8]))
        print('callees:', ', '.join(sorted(set(callees[(r['module'], a)]))[:8]))
        print(source_text(r['source'], r['implementation']))
        print()

main()
