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
    for l in lines[i:i + 120]:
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

def main(max_bytes=int(sys.argv[1]) if len(sys.argv) > 1 else 47):
    rows = list(csv.DictReader(open(ROOT / 'functions.tsv'), delimiter='\t'))
    usa = [r for r in rows if r['region'] == 'usa']
    parts = list(modules('usa'))
    names = {}
    for m in parts:
        for n, _, _, a in m.symbols: names[(m.name, a)] = n
    by_addr = collections.defaultdict(list)
    for m in parts:
        for n, _, _, a in m.symbols: by_addr[a].append((m.name, n))
    callers = collections.defaultdict(list); callees = collections.defaultdict(list)
    for mod, src, t in calls(parts):
        callers[t].append(names.get((mod, src), hex(src)))
        for tm, tn in by_addr.get(t, [])[:1]:
            callees[(mod, src)].append(tn)
    for r in usa:
        a = int(r['address'], 16)
        sym = names.get((r['module'], a), r['symbol'])
        if not sym.startswith('func_') or lib(r) or int(r['bytes']) > max_bytes: continue
        print(f"### {r['module']} {r['address']} {sym} {r['bytes']}B")
        print('callers:', ', '.join(sorted(set(callers[a]))[:8]))
        print('callees:', ', '.join(sorted(set(callees[(r['module'], a)]))[:8]))
        print(source_text(r['source'], r['implementation']))
        print()

main()
