"""Print better names for structurally-named forwarders (thunks, tail calls) after the
function they branch to, as `module address Name` lines for apply_names.py --rename."""
import re, struct
from modules import modules

STRUCTURAL = re.compile(r'(DoNothing|TailCall\w*|\w*Thunk\w*|CallMainThunk|CallWithArg\d*|CallGlobal\w*|CallMember\w*|CallVirtual\w*|Forward\w*)(_[0-9a-f]{8})?$')
PLACEHOLDER = re.compile(r'(func_|__sinit)|' + STRUCTURAL.pattern)

def branch_targets(m, addr, size, mode):
    code = m.data[addr - m.base: addr - m.base + size]
    out = []
    if mode == 'arm':
        for k in range(0, len(code) - 3, 4):
            w = struct.unpack_from('<I', code, k)[0]
            if (w >> 28) == 0xe and (w & 0x0e000000) == 0x0a000000:  # always B/BL
                d = ((w & 0xffffff) ^ 0x800000) - 0x800000
                out.append(addr + k + 8 + d * 4)
    else:
        for k in range(0, len(code) - 3, 2):
            h1, h2 = struct.unpack_from('<HH', code, k)
            if (h1 & 0xf800) == 0xf000 and (h2 & 0xe800) == 0xe800:
                d = (((h1 & 0x7ff) << 12 | (h2 & 0x7ff) << 1) ^ 0x400000) - 0x400000
                t = addr + k + 4 + d
                out.append(t & ~3 if (h2 & 0xf800) == 0xe800 else t)
    return [t for t in out if not (addr <= t < addr + size)]

parts = list(modules('usa'))
main_like = [m for m in parts if m.name in ('main', 'itcm', 'dtcm')]
for m in parts:
    names = {a: n for n, _, _, a in m.symbols}
    for n, mode, size, a in m.symbols:
        if not (STRUCTURAL.match(n) or n.startswith(('Thunk_', 'Call_'))) or n.startswith('DoNothing') or size > 48: continue
        ts = set(branch_targets(m, a, size, mode))
        if len(ts) != 1: continue
        t = ts.pop()
        lo, hi = m.base, m.base + len(m.data)
        target = (names.get(t) if lo <= t < hi else None) or next((x for p in main_like for x, _, _, b in p.symbols if b == t), None)
        if target and not PLACEHOLDER.match(target):
            base = re.sub(r'_[0-9a-f]{8}$', '', target)
            new = ('Thunk_' if 'Thunk' in n else 'Call_') + base
            if re.sub(r'_[0-9a-f]{8}$', '', n) != new:
                print(m.name, f'{a:08x}', new)
