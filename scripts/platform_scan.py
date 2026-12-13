"""List what the USA game code needs from the platform: every library routine
the game calls directly and every hardware address it touches itself.

This is the boundary a native port has to reimplement. Library routines are
recognised from the function index (matched library sources), the SDK
reference symbols and SDK-style names; everything else counts as game code.

Writes docs/platform_layer_usa.tsv (one row per boundary item) and
docs/platform_layer_usa.md (summary by area).
"""
import collections, csv, re, struct
from modules import ROOT, modules
from small_function_context import calls

# Area by library path fragment or symbol prefix; first match wins.
AREAS = [
    ('network', r'dwc|wifi|gamespy|/wm|wcm|soc_|/soc|ssl|DWC|WM_|WCM_|SOC_|SOCL_|CPS_|NHTTP|gs[A-Z]|gt2|ghttp'),
    ('graphics', r'libgx|/gx|g2d|g3d|GX_|G2_|G2S_|G3_|G3X_|GXS_|NNS_G2d|NNS_G3d|NNSi_G|NNS_Gfd|gfd'),
    ('sound', r'libsnd|/snd|SND_|NNS_Snd|NNSi_Snd|snd_'),
    ('input', r'TP_|PAD_|KEY_|libspi|/spi|/tp'),
    ('files', r'libfs|/fs/|FS_|libcard|/card|CARD_|ROM_|NNS_Fnd.*Archive'),
    ('memory', r'libmi|/mi/|MI_|OS_Alloc|OS_Free|OS_.*Heap|OS_.*Arena|NNS_Fnd|fnd'),
    ('time', r'librtc|RTC_|OS_.*Tick|OS_.*Alarm|OS_.*Timer|OS_.*Time'),
    ('math', r'libfx|/fx|FX_|MATH_|msl/src/math|__ieee|__kernel|_s32_div|_u32_div|_ll_|_dadd|_dmul|_fadd|_f2d|_d2f|_ffix|_dfix|_flt|_dflt'),
    ('system', r'libos|/os/|OS_|libinit|crt0|__|std|msl'),
]
# Hardware regions; IO registers that a port is likely to meet are named.
REGIONS = [
    (0x04000000, 0x04001000, 'io'), (0x04100000, 0x04110000, 'io'),
    (0x05000000, 0x05000800, 'palette'), (0x06000000, 0x06900000, 'vram'),
    (0x07000000, 0x07000800, 'oam'),
]
IO = {
    0x04000000: 'DISPCNT', 0x04000004: 'DISPSTAT', 0x04000006: 'VCOUNT',
    0x04000008: 'BG0CNT', 0x0400000a: 'BG1CNT', 0x0400000c: 'BG2CNT', 0x0400000e: 'BG3CNT',
    0x04000010: 'BG0HOFS', 0x04000014: 'BG1HOFS', 0x04000018: 'BG2HOFS', 0x0400001c: 'BG3HOFS',
    0x04000020: 'BG2PA', 0x04000030: 'BG3PA', 0x04000040: 'WIN0H', 0x04000048: 'WININ',
    0x0400004a: 'WINOUT', 0x0400004c: 'MOSAIC', 0x04000050: 'BLDCNT', 0x04000052: 'BLDALPHA',
    0x04000054: 'BLDY', 0x04000060: 'DISP3DCNT', 0x04000064: 'DISPCAPCNT',
    0x040000b0: 'DMA0', 0x040000bc: 'DMA1', 0x040000c8: 'DMA2', 0x040000d4: 'DMA3',
    0x040000e0: 'DMAFILL', 0x04000100: 'TIMER0', 0x04000130: 'KEYINPUT', 0x04000132: 'KEYCNT',
    0x04000180: 'IPCSYNC', 0x04000184: 'IPCFIFOCNT', 0x04000188: 'IPCFIFOSEND',
    0x040001a0: 'AUXSPICNT', 0x04000204: 'EXMEMCNT', 0x04000208: 'IME', 0x04000210: 'IE',
    0x04000214: 'IF', 0x04000240: 'VRAMCNT_A', 0x04000247: 'WRAMCNT', 0x04000280: 'DIVCNT',
    0x04000290: 'DIV_NUMER', 0x04000298: 'DIV_DENOM', 0x040002a0: 'DIV_RESULT',
    0x040002b0: 'SQRTCNT', 0x040002b4: 'SQRT_RESULT', 0x040002b8: 'SQRT_PARAM',
    0x04000304: 'POWCNT1', 0x04000320: 'RDLINES_COUNT', 0x04000400: 'GXFIFO',
    0x04000600: 'GXSTAT', 0x04001000: 'DISPCNT_SUB', 0x04100000: 'IPCFIFORECV',
    0x04100010: 'CARD_DATA',
}


# Words in our own names for library routines, checked before neighbours.
NAME_AREAS = [
    ('input', r'Touch|Mic|Key|Pad'), ('files', r'File|Fs|Rom|Card|Archive'),
    ('sound', r'Snd|Sound|Track|Seq|Wave|Channel'), ('memory', r'Heap|Alloc|Free|Mem|Copy|Fill|Arena'),
    ('time', r'Rtc|Tick|Alarm|Timer|Date'), ('system', r'Irq|Thread|Mutex|Cast|Array|Exception'),
    ('graphics', r'Vram|Oam|Bg|Palette|Gx|Render|Sprite|Cell|Texture|Display|Graphics'),
    ('network', r'Wm|Wcm|Wireless|Socket|Dwc'), ('math', r'Div|Sqrt|Float|Fx|Sin|Cos|Atan'),
]


def name_area(name):
    if name.startswith('func_'):
        return None
    return next((a for a, p in NAME_AREAS if re.search(p, name)), None)


def area_of(text):
    for area, pattern in AREAS:
        if re.search(pattern, text):
            return area
    return 'other'


def region_of(v):
    return next((r for lo, hi, r in REGIONS if lo <= v < hi), None)


def io_name(v):
    best = max((a for a in IO if a <= v and v - a < 0x10), default=None)
    if best is None:
        return f'io_{v:08x}'
    return IO[best] + (f'+{v - best:#x}' if v != best else '')


def main():
    parts = list(modules('usa'))
    names, sizes, modes = {}, {}, {}
    for m in parts:
        for n, mode, size, a in m.symbols:
            names[(m.name, a)] = n; sizes[(m.name, a)] = size; modes[(m.name, a)] = mode
    library = {}
    for r in csv.DictReader(open(ROOT / 'data/functions.tsv'), delimiter='\t'):
        if r['region'] != 'usa':
            continue
        text = r['implementation'] + ' ' + r['source']
        if any(k in text for k in ('sdk', 'Nitro', 'GameSpy', 'tools/')):
            library[(r['module'], int(r['address'], 16))] = r['source'].split('#')[-1] + ' ' + r['source']
    for r in csv.DictReader(open(ROOT / 'config/usa/sdk-reference-symbols.tsv'), delimiter='\t'):
        library.setdefault((r['module'], int(r['address'], 16)), r['symbol'] + ' ' + r['library'])
    sdk_name = re.compile(r'^(GX|G2|G2S|G3|G3X|GXS|OS|MI|FS|CARD|SND|TP|PAD|RTC|FX|MATH|NNS|NNSi|WM|WCM|SOC|DWC|CPS|SPI|PM|CTRDG|STD|SVC|CP)_')
    for key, n in names.items():
        if key not in library and sdk_name.match(n):
            library[key] = n
    # Networking (ov030, main 0x02050000-0x02087fff) is library code too, as
    # is everything in main from 0x02088000 (SDK, NitroSystem, runtime).
    for key, n in names.items():
        mod, a = key
        if key not in library and (mod == 'ov030' or (mod == 'main' and 0x02050000 <= a < 0x02088000)):
            library[key] = n + ' network'
        elif key not in library and mod == 'main' and a >= 0x02088000:
            library[key] = n
    # Unidentified library routines take the area of the nearest identified
    # routine before them in the same module (libraries are linked in blocks).
    known = sorted((k, area_of(v)) for k, v in library.items() if area_of(v) != 'other')
    import bisect
    def nearest(key):
        i = bisect.bisect_right(known, (key, '~')) - 1
        return known[i][1] if i >= 0 and known[i][0][0] == key[0] else 'other'
    area = {k: (area_of(v) if area_of(v) != 'other' else name_area(names.get(k, '')) or nearest(k))
            for k, v in library.items()}

    extent = {m.name: (m.base, m.base + len(m.data)) for m in parts}

    def resolve(mod, t):
        lo, hi = extent[mod]
        if lo <= t < hi and (mod, t) in names:
            return mod
        return next((m for m in ('main', 'itcm', 'dtcm') if (m, t) in names), None)

    used = collections.defaultdict(set)  # boundary routine -> game callers
    for mod, src, t in calls(parts):
        if (mod, src) in library:
            continue
        tm = resolve(mod, t)
        if tm and (tm, t) in library:
            used[(tm, t)].add((mod, src))

    hardware = collections.defaultdict(set)  # (region, name) -> game functions
    for m in parts:
        for n, mode, size, a in m.symbols:
            if (m.name, a) in library:
                continue
            code = m.data[a - m.base:a - m.base + size]
            for k in range((-a) % 4, len(code) - 3, 4):
                v = struct.unpack_from('<I', code, k)[0]
                region = region_of(v)
                if region:
                    label = io_name(v) if region == 'io' else region
                    hardware[(region, label)].add((m.name, a))

    rows = []
    for key, callers in used.items():
        rows.append(('routine', area[key], names[key], key[0], f'{key[1]:08x}',
                     len(callers), len({c[0] for c in callers})))
    for (region, label), funcs in hardware.items():
        area = {'palette': 'graphics', 'vram': 'graphics', 'oam': 'graphics'}.get(region)
        if not area:
            area = ('graphics' if re.match(r'(DISP|BG|WIN|MOSAIC|BLD|GX|RDLINES|POWCNT|VRAMCNT|DISPCAP)', label)
                    else 'input' if label.startswith('KEY')
                    else 'math' if label.startswith(('DIV', 'SQRT'))
                    else 'memory' if label.startswith(('DMA', 'WRAM', 'EXMEM'))
                    else 'system')
        rows.append(('hardware', area, label, '', '', len(funcs), len({f[0] for f in funcs})))
    rows.sort(key=lambda r: (r[1], r[0], -r[5], r[2]))

    out = ROOT / 'docs/platform_layer_usa.tsv'
    with open(out, 'w', newline='') as f:
        w = csv.writer(f, delimiter='\t', lineterminator='\n')
        w.writerow(['kind', 'area', 'name', 'module', 'address', 'game_callers', 'game_modules'])
        w.writerows(rows)

    by_area = collections.defaultdict(list)
    for r in rows:
        by_area[r[1]].append(r)
    order = ['graphics', 'input', 'sound', 'files', 'memory', 'time', 'math', 'system', 'network', 'other']
    lines = ['# Platform layer (USA)', '',
             'What the game code uses from the DS directly: library routines it calls and hardware',
             'addresses it reads or writes itself. A native port reimplements these and keeps the game',
             'code unchanged. Generated by `scripts/platform_scan.py`; the full list is',
             '[platform_layer_usa.tsv](platform_layer_usa.tsv).', '',
             f"In total the game calls **{sum(r[0] == 'routine' for r in rows)} library routines** and touches "
             f"**{sum(r[0] == 'hardware' for r in rows)} hardware addresses** itself. Routines are counted only "
             'where game code calls them directly; what they call in turn stays inside the library.',
             'Unnamed (`func_`) library routines get the area of the nearest identified routine linked',
             'before them, so their area is a best guess.', '',
             '| Area | Library routines | Hardware addresses | Game call sites |', '| --- | ---: | ---: | ---: |']
    for a in order:
        rs = by_area.get(a, [])
        if rs:
            lines.append(f"| {a} | {sum(r[0] == 'routine' for r in rs)} | {sum(r[0] == 'hardware' for r in rs)} | "
                         f"{sum(r[5] for r in rs)} |")
    for a in order:
        rs = by_area.get(a, [])
        if not rs:
            continue
        lines += ['', f'## {a}', '', '| Kind | Name | Used by (functions) | Modules |', '| --- | --- | ---: | ---: |']
        for r in rs[:40]:
            lines.append(f'| {r[0]} | `{r[2]}` | {r[5]} | {r[6]} |')
        if len(rs) > 40:
            lines.append(f'| | ... {len(rs) - 40} more in the TSV | | |')
    (ROOT / 'docs/platform_layer_usa.md').write_text('\n'.join(lines) + '\n')
    print({a: len(by_area[a]) for a in order if a in by_area})


if __name__ == '__main__':
    main()
