"""Apply function names (module address Name per line) to the USA symbols.txt files.
Only replaces placeholder func_ names unless --rename; duplicate names get an _<address> suffix."""
import re, sys, collections
from pathlib import Path
ROOT = Path(__file__).resolve().parents[1]
CONF = ROOT / 'config/usa/arm9'

def folder(module):
    if module == 'main': return CONF
    if module in ('itcm', 'dtcm'): return CONF / module
    return CONF / 'overlays' / module

def main(path):
    wanted = collections.defaultdict(dict)
    for line in open(path):
        p = line.split()
        if len(p) >= 3 and re.fullmatch(r'[A-Za-z_][A-Za-z0-9_]*', p[2]):
            wanted[p[0]][int(p[1], 16)] = p[2]
    taken = collections.Counter()
    files = {m: (folder(m) / 'symbols.txt') for m in wanted}
    for f in set(CONF.rglob('symbols.txt')):
        for n in re.findall(r'^(\S+) kind:', f.read_text(), re.M): taken[n] += 1
    count = collections.Counter(n for d in wanted.values() for n in d.values())
    applied = 0
    for m, f in files.items():
        text = f.read_text()
        def sub(mo):
            nonlocal applied
            name, rest, addr = mo.group(1), mo.group(2), int(mo.group(3), 16)
            new = wanted[m].get(addr)
            if not new or not (name.startswith('func_') or RENAME): return mo.group(0)
            if count[new] > 1 or taken[new] - (name == new): new = f'{new}_{addr:08x}'
            applied += 1
            return new + rest
        text = re.sub(r'^(\S+)( kind:function\S* addr:(0x[0-9a-f]+).*)$', sub, text, flags=re.M)
        f.write_text(text)
    print('applied', applied)

RENAME = '--rename' in sys.argv  # also replace existing (structural) names
main(sys.argv[1])
