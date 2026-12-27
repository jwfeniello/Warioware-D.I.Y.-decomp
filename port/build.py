"""Build the native port: every ARM9 function of the game, compiled for x86.

The DS memory map is reproduced inside the executable (see pe_reserve.py), so
the game's data, vtables and heap live at their original addresses. Each
decompiled function is compiled natively; every `target_XXXXXXXX` reference
becomes an absolute symbol at that DS address, and the runtime writes a jump
to the native code at each function's DS address. Nintendo's library code
comes from the library reconstructions under tools/ (the same files that
byte-match the cartridge), compiled whole, with their globals rebound to the
retail addresses recorded in sdk_sources.json.

    python port/build.py           -> build/port/wwdiy.exe
"""
import copy, csv, hashlib, json, os, re, struct, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'scripts'))
sys.path.append(str(ROOT / 'port'))
_argv, sys.argv = sys.argv, sys.argv[:1]
from modules import modules
from source_names import link_view, BLOCK as NAME_BLOCK
from src_layout import nonmatching as nonmatching_sources, is_asm, build_name, link_bytes, expand_shared
import locale


def link_text(path):
    # Decoded the way Path.read_text(errors='replace') reads a file here. The
    # shared declarations (include/wwdiy/decls) come in as the source's own,
    # so that the rewrites of its declarations below reach them.
    return expand_shared(link_bytes(path).decode(locale.getpreferredencoding(False), errors='replace'), path)
import importlib.util
_spec = importlib.util.spec_from_file_location('player_build', ROOT / 'player/build.py')
player_build = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(player_build)  # function_text, PASSTHROUGH
sys.argv = _argv
import ir
from coff import Coff

OUT = ROOT / 'build/port'
ZIG = ROOT / 'tools/python/ziglang/zig.exe'
TARGET = 'x86-windows-gnu'
SKIP_MODULES = {'ov030'}  # DS Download Play client (Thumb networking); not ported
COMMON = ['-target', TARGET, '-O1', '-w', '-fno-auto-import', '-mno-ms-bitfields', '-fno-omit-frame-pointer',
          '-include', str(ROOT / 'port/include/ds_abi.h'), '-fwrapv', '-fno-strict-aliasing', '-fsigned-char', '-msse2',
          '-mfpmath=sse', '-fno-builtin', '-ffunction-sections', '-fdata-sections',
          # Decompiled code leans on what CodeWarrior does with code that has
          # no defined meaning. Keep clang from drawing conclusions from it: a
          # null check after a use stays, a value never set is 0 instead of
          # anything, and a missing return only leaves the result open.
          '-fno-delete-null-pointer-checks', '-ftrivial-auto-var-init=zero', '-fno-strict-return',
          '-D__clz=__builtin_clz', '-Dvirtual=virtual __attribute__((cdecl))',
          '-Wno-error=implicit-int', '-Wno-error=implicit-function-declaration', '-Wno-error=int-conversion',
          '-Wno-error=incompatible-pointer-types', '-Wno-error=return-type']


# Library files define globals the link stage moves to their retail addresses
# (often only 4-byte aligned): no SSE, so no aligned vector stores to them.
LIB_FLAGS = ['-mno-sse', '-mno-sse2']


def common_for(flags):
    if '-mno-sse' in flags:  # a later -mno-sse does not undo -msse2
        return [f for f in COMMON if f not in ('-msse2', '-mfpmath=sse')]
    return COMMON


class Func:
    __slots__ = ('module', 'addr', 'mode', 'size', 'name', 'kind', 'impl', 'path', 'unit', 'returns', 'params')

    def __init__(self, module, addr, mode, size, name):
        self.module, self.addr, self.mode, self.size, self.name = module, addr, mode, size, name
        self.kind = self.impl = self.path = self.unit = None
        self.returns, self.params = 1, []


def gather():
    parts = {m.name: m for m in modules('usa') if m.name not in SKIP_MODULES}
    PARTS.update(parts)
    index = {(r['module'], int(r['address'], 16)): r
             for r in csv.DictReader(open(ROOT / 'data/functions.tsv'), delimiter='\t') if r['region'] == 'usa'}
    sdk = {k: v for k, v in json.loads((ROOT / 'data/sdk_sources.json').read_text()).items() if '_usa_' in k}
    # (GameSpy, data/gamespy_sources.json, served online services that are gone:
    # it is left to the interpreter.)
    nonmatching = {}
    for p in (q for q in nonmatching_sources('usa', '*_usa_*') if q.suffix in ('.c', '.cpp')):
        m = re.search(r'_(main|itcm|ov\d{3})_([0-9a-f]{8})_usa_', build_name(p))
        if m:
            nonmatching.setdefault((m.group(1), int(m.group(2), 16)), p)
    funcs = []
    for part in parts.values():
        for name, mode, size, addr in part.symbols:
            f = Func(part.name, addr, mode, size, name)
            key = f'{part.name}_{addr:08x}_usa_sdk'
            row = index.get((part.name, addr))
            if key in sdk:
                f.kind, f.impl, f.path = 'library', sdk[key]['function'], sdk[key]
            elif row and row['implementation'] and not row['source'].startswith('tools/'):
                f.kind, f.impl, f.path = 'function', row['implementation'], ROOT / row['source'].split('#')[0]
            elif (part.name, addr) in nonmatching:
                p = nonmatching[(part.name, addr)]
                m = re.search(rf'({part.name}_{addr:08x}_usa_\w+)\s*\(', link_view(link_text(p)))
                if m:
                    f.kind, f.impl, f.path = 'function', m.group(1), p
            if f.kind == 'function' and (is_asm(f.path) or
                                         re.search(r'\basm\s+\w[\w\s*]*\b' + re.escape(f.impl) + r'\s*\(', link_view(link_text(f.path)))):
                f.kind = 'asm'
            if f.kind is None:
                f.kind = 'missing'
            funcs.append(f)
    return parts, funcs


def cached_compile(text, suffix, flags, name, product='.o'):
    """Compile `text` natively; objects are cached by content and flags.
    `product` is '.o', or '.ll' for the intermediate code (ir.py)."""
    # The Cygwin i386 ABI (same COFF objects and mangling as MinGW) rather
    # than MinGW's: member functions are plain cdecl (MinGW passes `this` in
    # ECX and has the callee pop), and narrow return values are extended by
    # the callee as on ARM (decompiled callers often read a u16 result as an
    # int). The game calls everything by DS address, so one ABI must hold.
    flags = flags + ['-Xclang', '-triple', '-Xclang', 'i686-pc-windows-cygnus']
    key = hashlib.sha1((text + '\0' + suffix + '\0' + ' '.join(common_for(flags) + flags)).encode()).hexdigest()[:16]
    obj = OUT / 'obj' / f'{name}.{key}{product}'
    if obj.exists():
        return obj, None
    src = OUT / 'src' / f'{name}{suffix}'
    src.parent.mkdir(parents=True, exist_ok=True)
    for attempt in range(5):  # Windows sometimes refuses a write briefly (scanners)
        try:
            src.write_text(text, encoding='latin-1')
            break
        except OSError:
            import time
            time.sleep(0.5)
    lang = ['c++', '-std=gnu++14'] if suffix == '.cpp' else ['cc'] if suffix == '.ll' else ['cc', '-std=gnu89']
    obj.parent.mkdir(parents=True, exist_ok=True)
    r = subprocess.run([str(ZIG), *lang, *common_for(flags), *flags, *([] if product == '.ll' else ['-c']), str(src), '-o', str(obj)],
                       capture_output=True, text=True, encoding='latin-1')
    if r.returncode:
        return None, r.stderr[:12000]
    return obj, None


def _paren_end(text, i):
    depth = 0
    for j in range(i, len(text)):
        if text[j] == '(':
            depth += 1
        elif text[j] == ')':
            depth -= 1
            if not depth:
                return j + 1
    return -1


def extract_definition(text, impl):
    """(prelude, definition) for `impl`, for files the line-based extractor
    cannot read (several definitions on a line). Other function bodies in the
    prelude become prototypes."""
    for m in re.finditer(r'\b' + re.escape(impl) + r'\s*\(', text):
        end = _paren_end(text, m.end() - 1)
        k = end
        while 0 <= k < len(text) and text[k] in ' \t\r\n':
            k += 1
        if end < 0 or k >= len(text) or text[k] != '{':
            continue
        start = max(text.rfind(c, 0, m.start()) for c in ';}\n') + 1
        body = text[start:_block_end(text, k)]
        prelude, pos, out = text[:start], 0, []
        for b in re.finditer(r'\)\s*\{', prelude):
            if b.start() < pos:
                continue
            close = _block_end(prelude, b.end() - 1)
            out.append(prelude[pos:b.start() + 1] + ';')
            pos = close
        out.append(prelude[pos:])
        return ''.join(out), body
    return None


def split_args(s):
    """Top-level comma-separated pieces of an argument or parameter list."""
    parts, depth, cur = [], 0, ''
    for ch in s:
        if ch in '([{':
            depth += 1
        elif ch in ')]}':
            depth -= 1
        if ch == ',' and depth == 0:
            parts.append(cur)
            cur = ''
        else:
            cur += ch
    if cur.strip():
        parts.append(cur)
    return [p.strip() for p in parts]


def definition_parameters(text, impl):
    """The parameters of `impl`'s definition in `text` as written (None if not
    found, or the string '...' for a variadic function)."""
    for m in re.finditer(r'\b' + re.escape(impl) + r'\s*\(', text):
        end = _paren_end(text, m.end() - 1)
        k = end
        while 0 <= k < len(text) and text[k] in ' \t\r\n':
            k += 1
        if end < 0 or k >= len(text) or text[k] != '{':
            continue
        params = split_args(text[m.end():end - 1])
        if params in ([], ['void']):
            return []
        if any(p == '...' for p in params):
            return '...'
        return params
    return None


def definition_params(text, impl):
    """The names alone."""
    params = definition_parameters(text, impl)
    if not isinstance(params, list):
        return params
    names = []
    for p in params:
        fp = re.search(r'\(\s*\*\s*(\w+)\s*\)', p)
        ident = re.findall(r'[A-Za-z_]\w*', p)
        names.append(fp.group(1) if fp else (ident[-1] if ident else '0'))
    return names


ONE_WORD = re.compile(r'(?:const |volatile |register |struct |enum |unsigned |signed )*(?:[usv][us]?(?:8|16|32)|fx16|fx32|BOOL|int|char|short|long|unsigned|signed|'
                      r'size_t|SOCKET|gsi_bool|GPEnum|\w+(?:Handle|Mode|Type|Enum|Bool|Result|Id|ID))\b')


@lru_cache(maxsize=None)
def library_text(source):
    return re.sub(r'/\*.*?\*/|//[^\n]*', ' ', (ROOT / source).read_text(encoding='latin-1'), flags=re.S)


def library_arity(f):
    """The number of parameters of a library function, or None when one may
    take more than a word (64 bits, a struct) or the count is open."""
    params = definition_parameters(library_text(f.path['source']), f.impl)
    if not isinstance(params, list):
        return None
    return len(params) if all(re.search(r'[*[(]', p) or ONE_WORD.match(p.strip()) for p in params) else None


ARITY = {}  # (module, DS address) -> parameter count of the decompiled definition
WORDS = {}  # the same in registers: a parameter of 64 bits takes two
_ARITY_BY_ADDR = {}


# Functions with a struct for a result. x86 returns a small one in registers and
# pops the pointer to a larger one; the game does neither, so these and their
# callers go through the intermediate code, which follows the game (ir.py).
STRUCT_RETURNS = set()
PLAIN_RESULT = re.compile(r'\b(?:void|[usv][us]?(?:8|16|32|64)|bool|BOOL|char|short|int|long|signed|unsigned|float|double|fx\d+|f32|f64|uchar|uint|ushort|undefined\d*|'
                          r'size_t|enum|\w+(?:Result|Error|ErrCode|Mode|State|Type|Kind|Bool|Callback|Handle)(?<!TransferCallback))\b')


def returns_struct(text, impl):
    for m in re.finditer(r'\b' + re.escape(impl) + r'\s*\(', text):
        end = _paren_end(text, m.end() - 1)
        if end < 0 or not re.match(r'\s*\{', text[end:]):
            continue
        head = re.split(r'[;}{]|\*/|"C"|#[^\n]*\n', text[max(0, m.start() - 200):m.start()])[-1]
        head = re.sub(r'\b(?:static|extern|inline|const|register|volatile)\b', '', head).strip()
        return bool(head) and not re.search(r'[*&]', head) and not PLAIN_RESULT.search(head)
    return False


def callee_arity(module, addr):
    """Parameter count of the function a call from `module` reaches at `addr`.
    Overlays loaded at the same address share addresses, so prefer the
    caller's own module, then the always-loaded code, then any module when
    all of them agree."""
    for key in ((module, addr), ('main', addr), ('itcm', addr)):
        if key in ARITY:
            return ARITY[key]
    counts = _ARITY_BY_ADDR.get(addr, ())
    return next(iter(counts)) if len(counts) == 1 else None


@lru_cache(maxsize=None)
def words_taken(module, addr):
    """How many arguments a call must give the function at `addr`: its
    parameters, and any further register its retail code reads. None if
    nothing is known about it."""
    known = callee_arity(module, addr)
    if ir.arm_flow._module_of(module, addr) is None:
        return known
    read = [i for i in ir.arm_flow.needed(module, addr) if i < 4]
    words = next((WORDS[k] for k in ((module, addr), ('main', addr), ('itcm', addr)) if k in WORDS), known or 0)
    return (known or 0) + max(0, max(read) + 1 - words if read else 0)


HLE_NAMES = sorted({n for p in (ROOT / 'port/runtime').glob('*.c')
                    for n in re.findall(r'HLE_FN\((\w+)\)', p.read_text(encoding='latin-1')) if n != 'name'})


def remove_definition(text, name):
    """Turn the definition of `name` into a declaration."""
    for m in re.finditer(r'\b' + re.escape(name) + r'\s*\(', text):
        end = _paren_end(text, m.end() - 1)
        k = end
        while 0 <= k < len(text) and text[k] in ' \t\r\n':
            k += 1
        if end < 0 or k >= len(text) or text[k] != '{':
            continue
        return text[:end] + ';' + text[_block_end(text, k):]
    return text

NARROW_UNSIGNED = r'\b(?:unsigned\s+char|unsigned\s+short|u8|u16|uint8_t|uint16_t|byte|ushort|undefined1|undefined2)\b'
NARROW_SIGNED = r'\b(?:signed\s+char|short|char|s8|s16|int8_t|int16_t|sbyte)\b(?!\s*\*)'


NARROW_RET = (r'\b((?:unsigned\s+char|unsigned\s+short|signed\s+char|char|short|u8|u16|s8|s16|uint8_t|uint16_t|'
              r'int8_t|int16_t|unsigned\s+short\s+int|short\s+int))\s+')


PARTS = {}  # module name -> module (base, data): the retail code


def keeps_r0(f):
    """True if the retail ARM code of `f` is a leaf that never writes r0, so
    its callers get their own first argument back (CodeWarrior constructors
    return `this` this way; the C is often written `void`)."""
    m = PARTS.get(f.module)
    if not m or f.mode != 'arm' or not f.size:
        return False
    o = f.addr - m.base
    if o < 0 or o + f.size > len(m.data):
        return False
    for k in range(o, o + f.size, 4):
        w = struct.unpack_from('<I', m.data, k)[0]
        cond = w >> 28
        if cond == 0xf:
            return False                      # blx imm and other unconditionals
        if (w & 0x0e000000) == 0x0a000000:
            if w & 0x01000000:
                return False                  # bl: a call
            continue                          # b
        if (w & 0x0ffffff0) == 0x012fff10:
            if (w & 15) != 14:
                return False                  # bx to anything but lr
            continue
        if (w & 0x0ffffff0) == 0x012fff30:
            return False                      # blx reg
        if (w & 0x0e000000) == 0x08000000:    # ldm/stm
            if (w & 0x00100000) and (w & 1):
                return False
            continue
        if (w & 0x0c000000) == 0x04000000:    # ldr/str
            if (w & 0x00100000) and (w >> 12 & 15) == 0:
                return False
            if (w & 0x00200000) and (w >> 16 & 15) == 0:
                return False                  # writeback to r0
            if not (w & 0x01000000) and (w >> 16 & 15) == 0:
                return False                  # post-indexed base r0
            continue
        if (w & 0x0e000090) == 0x00000090 and (w & 0x60):  # ldrh/strh/ldrsb/ldrsh
            if (w & 0x00100000) and (w >> 12 & 15) == 0:
                return False
            if ((w & 0x00200000) or not (w & 0x01000000)) and (w >> 16 & 15) == 0:
                return False
            continue
        if (w & 0x0fc000f0) == 0x00000090 or (w & 0x0f8000f0) == 0x00800090:  # mul/mla, long mul
            if (w >> 16 & 15) == 0 or ((w & 0x00800000) and (w >> 12 & 15) == 0):
                return False
            continue
        if (w & 0x0c000000) == 0x00000000:    # data processing
            opc = w >> 21 & 15
            if 8 <= opc <= 11:
                continue                      # tst/teq/cmp/cmn
            if (w >> 12 & 15) == 0:
                return False
            continue
        if (w & 0x0e000000) == 0x0c000000 or (w & 0x0f000000) == 0x0e000000:
            if (w & 0x0f100010) == 0x0e100010 and (w >> 12 & 15) == 0:
                return False                  # mrc to r0
            continue
        return False                          # anything unrecognised
    return True


def return_this(text, f, cpp):
    """A `void` definition of a function that hands its first argument back
    (see keeps_r0) returns it."""
    m = re.search(r'(extern\s+"C"\s+)?\bvoid\s+' + re.escape(f.impl) + r'\s*\(', text)
    if not m:
        return text
    end = _paren_end(text, m.end() - 1)
    k = end
    while 0 <= k < len(text) and text[k].isspace():
        k += 1
    if end < 0 or k >= len(text) or text[k] != '{':
        return text
    names = definition_params(text, f.impl)
    if not isinstance(names, list) or not names:
        return text
    if any(re.fullmatch(r'\w+|.*\*', p) for p in definition_parameters(text, f.impl)):
        return text  # unnamed parameters
    params = text[m.end():end - 1]
    body_name = f.impl + '__body'
    text = text[:m.start()] + 'static void ' + body_name + '(' + params + ')' + text[end:]
    text = re.sub(r'\b' + re.escape(f.impl) + r'(?=\s*\()', body_name, text)
    nl = chr(10)
    text += nl + ('extern "C" ' if cpp else '') + 'int ' + f.impl + '(' + params + ') { ' + body_name + '(' + ', '.join(names) + '); return (int)(unsigned long)(' + names[0] + '); }' + nl
    return text


def plain_narrow_types(text):
    """Nintendo's own names for narrow types (fx16, GXRgb, ...) replaced by the
    plain ones that widen_return and narrow_on_entry look for. Without it
    FX_Atan2, an fx16, returned an angle with junk in the upper half."""
    known = {'u8': 'u8', 'u16': 'u16', 's8': 's8', 's16': 's16'}
    typedef = re.compile(r'\btypedef\s+(u8|u16|s8|s16|\w+)\s+(\w+)\s*;')
    for m in typedef.finditer(text):
        if m.group(1) in known and m.group(2) not in known:
            known[m.group(2)] = known[m.group(1)]
    names = [n for n in known if n not in ('u8', 'u16', 's8', 's16')]
    if not names:
        return text
    text = typedef.sub(lambda m: '' if m.group(2) in names else m.group(0), text)
    return re.sub(r'\b(?:' + '|'.join(map(re.escape, names)) + r')\b', lambda m: known[m.group(0)], text)


def widen_return(text, name):
    """On ARM a function returns a narrow value extended to the full register,
    and decompiled callers often read it as an int. Return the full width:
    every declaration of `name` returns int, and the definition's returns
    narrow first."""
    pattern = re.compile(NARROW_RET + r'(' + re.escape(name) + r'\s*\()')
    m = pattern.search(text)
    if not m:
        return text
    narrow = m.group(1)
    wide = 'unsigned int' if re.match(r'unsigned|u8|u16|uint', narrow) else 'int'
    text = pattern.sub(lambda mm: wide + ' ' + mm.group(2), text)
    # The definition's body: cast every returned value to the narrow type.
    for d in re.finditer(r'\b' + re.escape(name) + r'\s*\(', text):
        end = _paren_end(text, d.end() - 1)
        k = end
        while 0 <= k < len(text) and text[k] in ' \t\r\n':
            k += 1
        if end < 0 or k >= len(text) or text[k] != '{':
            continue
        close = _block_end(text, k)
        body = re.sub(r'\breturn\s+([^;]+);', lambda r: f'return ({narrow})({r.group(1)});', text[k:close])
        return text[:k] + body + text[close:]
    return text


def tail_return(text, name, cpp=False):
    """A function decompiled as `void` whose last statement is a call: on ARM
    its caller still receives that call's result in r0 (a tail call), and
    callers rely on it. Return the call's result."""
    pattern = re.compile(r'\bvoid\s+(' + re.escape(name) + r'\s*\()')
    for d in re.finditer(r'\b' + re.escape(name) + r'\s*\(', text):
        end = _paren_end(text, d.end() - 1)
        k = end
        while 0 <= k < len(text) and text[k] in ' \t\r\n':
            k += 1
        if end < 0 or k >= len(text) or text[k] != '{':
            continue
        if not re.search(r'\bvoid\s+$', text[:d.start()]):
            return text
        close = _block_end(text, k) - 1  # the closing brace
        body = text[k + 1:close].rstrip()
        if not body.endswith(';'):
            return text
        start = max(body.rfind(';', 0, len(body) - 1), body.rfind('{'), body.rfind('}')) + 1
        last = body[start:-1].strip()
        if not re.fullmatch(r'(?:\([^()]*\)\s*)?target_[0-9a-f]{8}\s*\(.*\)', last, re.S):
            return text
        # Call through a pointer typed to return int: whatever the callee is
        # declared as, what it leaves in EAX is what our caller receives.
        call = re.match(r'(?:\([^()]*\)\s*)?(target_[0-9a-f]{8})\s*(\(.*\))', last, re.S)
        # Its parameter types stay: they cut the arguments down.
        if cpp:
            pointer = f'wwdiy_returns_int({call.group(1)})'
        else:
            pointer = f'((int (*)({declared_parameters(text[:d.start()], call.group(1))})){call.group(1)})'
        new_body = body[:start] + f'\n  return {pointer}{call.group(2)};'
        text = text[:k + 1] + new_body + '\n' + text[close:]
        return (RETURNS_INT if cpp else '') + pattern.sub(r'int \1', text)
    return text


RETURNS_INT = """template <class R, class... A> static inline __attribute__((always_inline)) auto wwdiy_returns_int(R (*f)(A...)) -> int (*)(A...) { return (int (*)(A...))f; }
template <class R, class... A> static inline __attribute__((always_inline)) auto wwdiy_returns_int(R (*f)(A..., ...)) -> int (*)(A..., ...) { return (int (*)(A..., ...))f; }
"""


def declared_parameters(text, target):
    """The parameters in the declaration of `target` that C `text` has at file
    scope or includes, as written; '' if there is none, or a complicated one."""
    names = [target] + re.findall(r'^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+' + target + r'[ \t]*$', text, re.M)
    plain = DIRECTIVE.sub('', re.sub(r'/\*.*?\*/|//[^\n]*', ' ', text, flags=re.S))
    pieces, pos = [], 0
    for m in re.finditer(r'\)\s*\{', plain):  # without the bodies of inline functions
        if m.start() >= pos:
            pieces.append(plain[pos:m.end() - 1])
            pos = _block_end(plain, m.end() - 1)
    here = ''.join(pieces) + plain[pos:]
    found = re.search(r'\b(?:' + '|'.join(names) + r')\s*\(\s*([^()]*?)\s*\)\s*[;,]', here)
    if not found:
        headers = ' '.join(header_text(h) for h in re.findall(r'#include "([^"]+)"', text))
        found = re.search(r'\b(?:' + '|'.join(names) + r')\s*\(\s*([^()]*?)\s*\)\s*;', headers)
    return re.sub(r'\s+', ' ', found.group(1)) if found else ''


@lru_cache(maxsize=None)
def header_text(name):
    """include/<name> without comments and directives, after the headers it includes."""
    path = ROOT / 'include' / name
    if not path.is_file():
        return ''
    text = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', path.read_text(errors='replace'), flags=re.S)
    return ' '.join(header_text(h) for h in re.findall(r'#include "([^"]+)"', text)) + DIRECTIVE.sub('', text)


def widen_declarations(prelude):
    """A narrow result: a function widens it to the whole register, and its
    callers use the register as it is, whatever type they declare. Parameters
    keep their declared types: the caller is the one to cut a value down to a
    narrow parameter, on ARM and here (see widen_params)."""
    parts = DIRECTIVE.split(prelude)
    for i in range(0, len(parts), 2):
        parts[i] = re.sub(NARROW_RET + r'(?=target_[0-9a-f]{8}(?:_a\d+)?\s*\([^;{]*;)',
                          lambda m: 'unsigned int ' if re.match(NARROW_UNSIGNED, m[0]) else 'int ', parts[i])
    return ''.join(parts)


def narrow_on_entry(text, name):
    """For the libraries, whose types are Nintendo's own: a narrow parameter
    arrives as a full register and the function narrows it itself. Decompiled
    callers sometimes pass a wider value than the retail caller did (which
    narrowed it before the call); a native callee would trust its caller to
    have done so. Declarations get the full-width type to match."""
    out, pos, changed = [], 0, False
    for m in re.finditer(r'\b' + re.escape(name) + r'\s*\(', text):
        if m.start() < pos:
            continue
        end = _paren_end(text, m.end() - 1)
        if end < 0:
            continue
        params = split_args(text[m.end():end - 1])
        k = end
        while k < len(text) and text[k] in ' \t\r\n':
            k += 1
        is_def = k < len(text) and text[k] == '{'
        new, prologue = [], []
        for p in params:
            narrow = re.search(NARROW_UNSIGNED, p) or re.search(NARROW_SIGNED, p)
            if '*' in p or '[' in p or '(' in p or not narrow:
                new.append(p)
                continue
            wide = 'unsigned int' if re.search(NARROW_UNSIGNED, p) else 'int'
            ident = re.findall(r'[A-Za-z_]\w*', p)
            pname = ident[-1] if ident and ident[-1] not in ('u8', 'u16', 's8', 's16', 'char', 'short') else None
            if is_def and pname:
                new.append(f'{wide} {pname}__wide')
                prologue.append(f'{p} = ({narrow.group(0)}){pname}__wide;')
            else:
                new.append(re.sub(NARROW_SIGNED, 'int', re.sub(NARROW_UNSIGNED, 'unsigned int', p)))
        if new == params:
            continue
        changed = True
        head = text[pos:m.end()] + ', '.join(new) + ')'
        if is_def and prologue:
            out.append(head + text[end:k + 1] + ' ' + ' '.join(prologue))
            pos = k + 1
        else:
            out.append(head)
            pos = end
    if not changed:
        return text
    out.append(text[pos:])
    return ''.join(out)


def widen_params(body, impl):
    """A parameter is a whole ARM register: MWCC leaves extending a narrow
    argument to the caller and never truncates it again, and decompiled
    callers sometimes pass more than the declared type holds. Give narrow
    scalar parameters the full register width."""
    m = re.search(r'\b' + re.escape(impl) + r'\s*\(', body)
    if not m:
        return body
    end = _paren_end(body, m.end() - 1)
    if end < 0:
        return body
    params = split_args(body[m.end():end - 1])
    out = []
    for p in params:
        if '*' in p or '[' in p or '(' in p:
            out.append(p)
            continue
        p2 = re.sub(NARROW_UNSIGNED, 'unsigned int', p)
        p2 = re.sub(NARROW_SIGNED, 'int', p2)
        out.append(p2)
    return body[:m.end()] + ', '.join(out) + body[end - 1:]


DIRECTIVE = re.compile(r'(^[ \t]*#(?:[^\n]*\\\r?\n)*[^\n]*(?:\n|\Z))', re.M)


def fill_passthrough(prelude, body, own_params, cpp, dropped=None, module=None, declared=None):
    """ARM passes r0-r3 through untouched: decompiled code often calls a
    function with fewer arguments than it takes, relying on the caller's own
    arguments still being in those registers. Spell them out."""
    patched = set()
    prototypes = set(re.findall(r'\btarget_([0-9a-f]{8})\s*\(\s*[^\s()][^()]*\)\s*;', DIRECTIVE.sub('', prelude)))

    def fill(text):
        out, pos = [], 0
        for m in re.finditer(r'\btarget_([0-9a-f]{8})\s*\(', text):
            if m.start() < pos:
                continue  # an argument of the call before: done with it
            end = _paren_end(text, m.end() - 1)
            if end < 0:
                continue
            # The callee's definition gives its parameters; its code can read
            # more, which it only passes on. Where neither is known (an entry
            # inside another routine, as of the 64-bit division), the
            # declaration in the source decides; without one, r0-r3 are filled.
            known = words_taken(module, int(m.group(1), 16))
            arity = known if known is not None else 0 if cpp or m.group(1) in prototypes else 4
            if known is None and declared and m.group(1) in declared:
                arity = declared[m.group(1)]
            inside = fill(text[m.end():end - 1])
            args = split_args(inside)
            if known is not None and len(args) < known and dropped is not None:
                dropped.append(m.group(1))
            if len(args) < arity:
                # A missing argument is whatever the caller itself received in that
                # position (the untouched register on ARM): read from its frame.
                extra = [own_params[i] if own_params and i < len(own_params) else f'WWDIY_PT({i})'
                         for i in range(len(args), arity)]
                inside += (', ' if args else '') + ', '.join(extra)
                patched.add(m.group(1))
            out.append(text[pos:m.end()] + inside + ')')
            pos = end
        return ''.join(out) + text[pos:]

    body = fill(body)
    if not patched:
        return prelude, body
    prelude = '#define WWDIY_PT(i) (((unsigned int *)__builtin_frame_address(0))[2 + (i)])\n' + prelude
    # Their declarations must accept the arguments: make them unprototyped
    # (C) or variadic (C++).
    # (Macros stay as they are: what looks like a declaration there is a call.)
    parts = DIRECTIVE.split(prelude)
    for a in patched:
        for i in range(0, len(parts), 2):
            parts[i] = re.sub(r'(\btarget_' + a + r')\s*\([^()]*\)(?=\s*[;,])', r'\1(...)' if cpp else r'\1()', parts[i])
    return ''.join(parts), body


def helper_calls(prelude, body, module):
    """Calls with missing arguments in the macros and inline functions of
    `prelude` that `body` uses, directly or through one another."""
    helpers = {}
    parts = DIRECTIVE.split(prelude)
    for directive in parts[1::2]:
        m = re.match(r'[ \t]*#[ \t]*define[ \t]+(\w+)', directive)
        if m:
            helpers[m.group(1)] = directive[m.end():]
    plain = ''.join(parts[::2])
    for m in re.finditer(r'\b(\w+)\s*\([^;{}]*\)\s*(?:const\s*)?\{', plain):
        helpers.setdefault(m.group(1), plain[m.end():_block_end(plain, m.end() - 1)])
    used, work = set(), [body]
    while work:
        for word in set(re.findall(r'\w+', work.pop())) & helpers.keys() - used:
            used.add(word)
            work.append(helpers[word])
    missing = []
    for name in used:
        text = helpers[name]
        for m in re.finditer(r'\btarget_([0-9a-f]{8})\s*\(', text):
            end = _paren_end(text, m.end() - 1)
            known = words_taken(module, int(m.group(1), 16))
            if end > 0 and known is not None and len(split_args(text[m.end():end - 1])) < known:
                missing.append(m.group(1))
    return missing


def between_functions(lines, start):
    """What stands between the functions before line `start`: macros, types,
    declarations and static inline helpers. The definitions are left out;
    function_text's prelude ends at the first of them."""
    text = re.sub(r'/\*.*?\*/|//[^\n]*', lambda m: re.sub(r'[^\n]', ' ', m.group(0)),
                  '\n'.join(lines[:start]), flags=re.S)
    kept, chunk, depth = [], [], 0
    joined = False
    for line in text.split('\n'):
        if joined or (not depth and not ''.join(chunk).strip() and line.lstrip().startswith('#')):
            kept.append(line)
            joined = line.rstrip().endswith('\\')
            continue
        chunk.append(line)
        depth += line.count('{') - line.count('}')
        whole = '\n'.join(chunk).strip()
        if depth or not whole or whole[-1] not in ';}':
            continue
        head = whole.split('{')[0]
        definition = ('{' in whole and whole[-1] == '}' and '(' in head and '=' not in head
                      and not re.match(r'(struct|union|enum|typedef)\b', head))
        if not definition or re.match(r'static\s+(__)?inline', head):
            kept += chunk
        chunk = []
    return kept


@lru_cache(maxsize=None)
def header_arity(name):
    """{address: parameters} of the functions include/<name> declares, with
    the headers it includes."""
    path = ROOT / 'include' / name
    if not path.is_file():
        return {}
    text = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', path.read_text(errors='replace'), flags=re.S)
    found = {}
    for other in re.findall(r'#include "([^"]+)"', text):
        found.update(header_arity(other))
    for m in re.finditer(r'\b[A-Za-z_][\w \*]*\btarget_([0-9a-f]{8})\s*\(', text):
        end = _paren_end(text, m.end() - 1)
        inside = text[m.end():end - 1].strip()
        if end > 0 and inside and '...' not in inside and re.match(r'\s*[;,]', text[end:]):
            found[m.group(1)] = 0 if inside == 'void' else len(split_args(inside))
    return found


def static_init_unit(f):
    """The start-up function of a file with layout tables. CodeWarrior converts
    the tables' pointers to member functions when the overlay starts; clang
    does it while compiling. So the tables are compiled, and each handler in
    the object (a relocation, with its adjustment in the next word) becomes
    the two stores the game's function makes."""
    text = link_view(link_text(f.path))
    text = re.sub(r'^(extern "C" \{ )const (?=\w+ target_[0-9a-f]{8}\[)', r'\1', text, flags=re.M)
    # A handler copied from another module's data is not known here: a method
    # of this name stands for it.
    copied = re.findall(r'^extern "C" BaseMethod target_([0-9a-f]{8});', text, re.M)
    for a in copied:
        text = re.sub(rf'^extern "C" BaseMethod target_{a};', '', text, flags=re.M)
        text = re.sub(rf'\btarget_{a}\b', f'&Base::copied_{a}', text)
        text = text.replace('struct Base {', f'struct Base {{ void copied_{a}();', 1)
    tables, err = cached_compile(text, '.cpp', [f'-I{ROOT / "include"}', f'-I{ROOT}'], f.impl + '_tables')
    if err:
        return None, err
    names, stores = set(), []
    for table, offset, handler, adjustment in handler_words(Coff(tables.read_bytes())):
        place = f'((unsigned *)(target_{table} + {offset}))'
        kind, address = re.search(r'(method|copied)_([0-9a-f]{8})', handler).groups()
        names |= {f'target_{table}', f'target_{address}'}
        if kind == 'copied':
            stores += [f'{place}[{i}] = ((unsigned *)target_{address})[{i}];' for i in (0, 1)]
        else:
            stores += [f'{place}[0] = (unsigned)target_{address};', f'{place}[1] = {2 * adjustment};']
    if not stores:
        return None, 'no handlers in the tables'
    code = ''.join(f'extern unsigned char {n}[];\n' for n in sorted(names))
    return cached_compile(code + f'void {f.impl}(void) {{\n    ' + '\n    '.join(stores) + '\n}\n', '.c', [], f.impl)


def handler_words(obj):
    """(table, offset, method's symbol, adjustment) for each pointer to member
    in the tables (target_ variables) of an object."""
    at = {s.section: s for s in obj.symbols if s.section > 0 and re.fullmatch(r'_target_[0-9a-f]{8}', s.name)}
    symbols = {s.index: s for s in obj.symbols}
    for i in range(obj.nsec):
        if i + 1 not in at:
            continue
        header = 20 + obj.optsz + 40 * i
        raw, relocations = struct.unpack_from('<II', obj.data, header + 20)
        count, = struct.unpack_from('<H', obj.data, header + 32)
        for k in range(count):
            offset, symbol, _ = struct.unpack_from('<IIH', obj.data, relocations + 10 * k)
            yield at[i + 1].name[8:], offset, symbols[symbol].name, struct.unpack_from('<i', obj.data, raw + offset + 4)[0]


def function_unit(f):
    """Compile one function; declarations between the functions of its file
    are tried first, and left out if they do not compile on their own. What
    does not work from the text goes through the intermediate code."""
    if f.impl.endswith('_globalinit'):
        return static_init_unit(f)
    unit = build_function_unit(f, True)
    if not unit[0]:
        unit = build_function_unit(f, False)
    if not unit[0]:
        through = ir_function_unit(f)
        if through[0]:
            return through
        unit = None, f'{unit[1]}\n--- through the intermediate code:\n{through[1]}'
    return unit


@lru_cache(maxsize=None)
def transfers():
    """Functions that are the same code as another one with other addresses
    in it (scripts/transfer_matches.py): {name: {source: its function,
    bindings: {name in it: address here}}}."""
    return json.loads((ROOT / 'data/transfer_sources.json').read_text())


def ir_function_unit(f):
    """Compile one function from its whole file through LLVM IR (ir.py)."""
    shared = transfers().get(f.impl)
    original, bindings, name = f, {}, f.impl
    if shared:
        f, bindings = copy.copy(f), shared['bindings']
        f.impl = shared['source']
    if f.impl.startswith('_ZThn'):
        return this_thunk(f, name)
    # The text the game's compiler gets; or, where a declaration in a shared
    # header needs a change for clang, with those declarations written out.
    tried = []
    for source in (link_bytes(f.path).decode(locale.getpreferredencoding(False), errors='replace'), link_text(f.path)):
        obj, err = through_ir(f, source, bindings, name, original)
        if obj:
            return obj, None
        tried.append(err)
    return None, tried[0] if tried[0] == tried[1] else "\n".join(tried)


def through_ir(f, source, bindings, name, original):
    """ir_function_unit for one form of the source."""
    text = link_view(source)
    # Headers use the readable names: map them the way the build does.
    block = NAME_BLOCK.search(source)
    text = (block.group(1) if block else '') + text
    cpp = f.path.suffix == '.cpp'
    text = widen_definition(text, f.impl)
    text = tail_return(text, f.impl, cpp)
    if keeps_r0(f):
        text = return_this(text, f, cpp)
    text = widen_return(text, f.impl)
    text = volatile_registers(text)
    flags = [f'-I{ROOT / "include"}', f'-I{ROOT}', f'-I{ROOT / "port/include"}']
    code = None
    # ARM returns a struct of one word in r0 and a larger one in memory; the
    # x86 options know "all in memory" and "up to two words in registers".
    for option in ('-fpcc-struct-return', '-freg-struct-return'):
        for attempt in range(8):
            listing, err = cached_compile(text, f.path.suffix, flags + [option, *ir.EMIT], f.impl, '.ll')
            if not err:
                break
            if "redefinition of" in err and '-std=gnu99' not in flags and not cpp:
                # `for (int i ...)` twice: C89 clang keeps i alive after the loop
                flags += ['-std=gnu99', '-Wno-implicit-function-declaration', '-Wno-implicit-int']
                continue
            accepted = relaxed(text, err)
            if accepted == text:
                break
            text = accepted
        if err:
            return None, err
        try:
            code = ir.rewrite(listing.read_text(encoding='latin-1'), f, lambda a: callee_arity(f.module, a), bindings,
                              name if name != f.impl else None)
            break
        except ir.WordStruct:
            continue
        except ir.Unsupported as e:
            return None, str(e)
    if not code:
        return None, 'returns structs of one word and larger ones'
    # (zig leaves its own -O1 out for .ll files.)
    if (f.module, f.addr) in ir.IN_MEMORY:
        original.returns, original.params = 0, [1, *original.params]
    return cached_compile(code, '.ll', ['-Xclang', '-O1'], name)


VOLATILE_READ = """template <class T> static inline T wwdiy_volatile_read(const volatile void *p) {
  T value;
  for (unsigned i = 0; i < sizeof(T) / 4; ++i) ((unsigned *)&value)[i] = ((const volatile unsigned *)p)[i];
  return value;
}
"""


def relaxed(text, err):
    """`text` with what CodeWarrior accepts and clang does not written in
    another way, going by clang's errors; unchanged if there is nothing to do."""
    # `f(...)` in a shared header, which C has only from C23 on
    for header in set(re.findall(r'include[/\\](wwdiy/[\w/]+\.h):\d+:\d+: error: ISO C requires a named parameter', err)):
        declared = (ROOT / 'include' / header).read_text(encoding='utf-8').replace('(...)', '()')
        text = text.replace(f'#include "{header}"', declared)
    lines = text.split('\n')
    # case labels that jump past `int found = 0;`
    for n in re.findall(r':(\d+):\d+: note: jump bypasses variable initialization', err):
        i = int(n) - 1
        lines[i] = re.sub(r'^(\s*)(?:const\s+)?((?:\w+\s+)+?\**\s*)(\w+)\s*=\s*', r'\1\2\3; \3 = ', lines[i])
    # a function given as `void *`, or a callback with other parameter types:
    # every argument is a word, so the declaration need not name them
    for name, n in re.findall(r"no matching function for call to '(\w+)'.*?:(\d+):\d+: note: candidate function not viable", err, re.S):
        i = int(n) - 1
        m = re.search(r'\b' + name + r'\s*\(', lines[i])
        if m:
            rest = '\n'.join(lines[i:])
            end = _paren_end(rest, m.end() - 1)
            if rest[end:end + 1] == ';':
                lines[i:] = (rest[:m.end()] + '...)' + rest[end:]).split('\n')
    text = '\n'.join(lines)
    # copying a struct out of volatile memory
    for t in set(re.findall(r"no matching constructor for initialization of '(\w+)'", err)):
        text = re.sub(r'\*\s*\((?:volatile\s+' + t + '|' + t + r'\s+volatile)\s*\*\)\s*(&?\w+(?:(?:\.|->)\w+|\[\w+\])*)',
                      f'wwdiy_volatile_read<{t}>((const volatile void *)(\\1))', text)
        if VOLATILE_READ not in text and 'wwdiy_volatile_read<' in text:
            text = VOLATILE_READ + text
    return text


def this_thunk(f, name):
    """The entry of a virtual function for a second base class: it moves
    `this` back to the whole object and jumps on: ldr ip, =-offset;
    add r0, r0, ip; b target."""
    offset = re.match(r'_ZThn(\d+)_', f.impl)[1]
    m = PARTS[f.module]
    words = struct.unpack_from(f'<{f.size // 4}I', m.data, f.addr - m.base)
    if len(words) != 4 or words[2] >> 24 != 0xea or words[3] != -int(offset) & 0xffffffff:
        return None, 'a thunk of another shape'
    target = f.addr + 16 + ((words[2] & 0xffffff ^ 0x800000) - 0x800000) * 4
    text = (f'int target_{target:08x}(char *);\n'
            f'int {name}(char *self) {{ return target_{target:08x}(self - {offset}); }}\n')
    return cached_compile(text, '.c', [], name)


def widen_definition(text, impl):
    """widen_params for the definition and the prototypes of `impl` in a whole
    file, and only for the four parameters that arrive in registers: a narrow
    one on the stack is loaded with its own size by the retail code too."""
    out, pos = [], 0
    for m in re.finditer(r'\b' + re.escape(impl) + r'\s*\(', text):
        end = _paren_end(text, m.end() - 1)
        if m.start() < pos or end < 0 or not re.match(r'\s*[{;]', text[end:end + 200]):
            continue
        if not re.search(r'[\w*&]\s*$', text[max(0, m.start() - 40):m.start()]) or re.search(r'\breturn\s*$', text[:m.start()][-40:]):
            continue  # a call
        params = split_args(text[m.end():end - 1])
        words, new = 0, []
        for p in params:
            wide = re.search(r'\b(?:long\s+long|u64|s64|double|f64)\b', p) and '*' not in p
            if words < 4 and not re.search(r'[*\[(]', p):
                p = re.sub(NARROW_SIGNED, 'int', re.sub(NARROW_UNSIGNED, 'unsigned int', p))
            words += 2 if wide else 1
            new.append(p)
        out.append(text[pos:m.end()] + ', '.join(new) + ')')
        pos = end
    return ''.join(out) + text[pos:]


def volatile_registers(text):
    """Hardware registers: MWCC re-reads them in a polling loop either way,
    but a native compiler would hoist a plain load out of it."""
    return re.sub(r'\(\s*((?:const\s+)?(?:unsigned\s+|signed\s+)?[A-Za-z_]\w*)\s*\*\s*\)\s*(\(?\s*0x0?4[0-9a-fA-F]{6}[uU]?)',
                  r'(volatile \1 *)\2', text)


ALIAS_MACRO = re.compile(r'^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+((?:target|method)_[0-9a-f]{8})(?:_a\d+)?[ \t]*(?:/[/*].*)?$', re.M)


@lru_cache(maxsize=None)
def header_aliases(name):
    """{macro: target_ name} of include/<name> and the headers it includes."""
    path = ROOT / 'include' / name
    if not path.is_file():
        return {}
    text = path.read_text(errors='replace')
    found = {}
    for other in re.findall(r'#include "([^"]+)"', text):
        found.update(header_aliases(other))
    found.update(ALIAS_MACRO.findall(text))
    return found


def without_aliases(source):
    """`source` with the names that are macros for an address replaced by it,
    so that the rewrites below see every call for what it is."""
    names = {}
    for header in re.findall(r'#include "([^"]+)"', source):
        names.update(header_aliases(header))
    names.update(ALIAS_MACRO.findall(source))
    if not names:
        return source
    source = ALIAS_MACRO.sub('', source)
    return re.sub(r'\b(?:' + '|'.join(names) + r')\b', lambda m: names[m[0]], source)


def build_function_unit(f, between):
    source = without_aliases(link_view(link_text(f.path)))
    # (Some USA entries point at a source written for the European build; its
    # target_ addresses are European, so such a function is left to the
    # interpreter rather than compiled.)
    lines = source.splitlines()
    try:
        prelude, body = player_build.function_text(lines, f.impl)
        if between:
            start = next(i for i in range(len(lines)) if lines[i:i + len(body)] == body)
            prelude = prelude + between_functions(lines, start)[len(between_functions(lines, len(prelude))):]
        prelude, body = '\n'.join(prelude), '\n'.join(body)
        if definition_parameters(body, f.impl) is None:  # found in a comment
            raise StopIteration
    except StopIteration:
        found = extract_definition(source, f.impl)
        if not found:
            return None, 'definition not found'
        prelude, body = found
    if f.addr in STRUCT_RETURNS or any(int(a, 16) in STRUCT_RETURNS for a in re.findall(r'\btarget_([0-9a-f]{8})', body)):
        return None, 'returns or gets a struct'
    # Aliases (target_XXXXXXXX_aNNN steer MWCC; natively they are the
    # function itself) go first, so every rewrite below sees plain names.
    # A declaration can continue over several lines: it ends at its ';'.
    # At file scope it stays when the plain name is not declared too, and
    # becomes that declaration once the suffix is removed (code may take the
    # function's address, which needs a declaration even in C). Inside the
    # function body it always goes: the argument filling below would treat it
    # as a call.
    alias_decl = re.compile(r'^.*extern [^;{]*\b(target_[0-9a-f]{8})_a\d+\([^;]*;.*\n?', re.M)
    rest = alias_decl.sub('', prelude) + alias_decl.sub('', body)

    def keep_alias(m):
        return '' if re.search(r'\b' + m.group(1) + r'\b(?!_a)', rest) else m.group(0)
    # (Its parameter types still count: C has no other declaration then.)
    local = {m.group(1): m.group(0).strip() for m in reversed(list(alias_decl.finditer(body)))
             if f.path.suffix == '.c' and not re.search(r'\b' + m.group(1) + r'\s*\(', prelude)}
    prelude, body = alias_decl.sub(keep_alias, prelude), alias_decl.sub('', body)
    prelude += ''.join('\n' + line for line in local.values())
    prelude = re.sub(r'(target_[0-9a-f]{8})_a\d+', r'\1', prelude)
    body = re.sub(r'(target_[0-9a-f]{8})_a\d+', r'\1', body)
    body = widen_params(body, f.impl)
    prelude = widen_params(prelude, f.impl)
    prelude = widen_declarations(prelude)
    own = definition_params(body, f.impl)
    dropped = []
    prelude, body = fill_passthrough(prelude, body, own if isinstance(own, list) else [], f.path.suffix == '.cpp', dropped, f.module,
                                     {k: v for h in re.findall(r'#include "([^"]+)"', source) for k, v in header_arity(h).items()})
    dropped += helper_calls(prelude, body, f.module)
    if dropped and not os.environ.get('PORT_GUESS_ARGS'):
        # The argument lives in a register the C does not say how it was
        # set (r0 often holds something the caller loaded just before):
        # only the retail code knows. The interpreter runs it exactly.
        return None, 'call drops arguments (runs in the interpreter)'
    text = prelude + '\n' + body + '\n'
    if f.path.suffix == '.cpp' and re.search(r'::\s*\*|->\*|\)\s*\.\*|&\s*[A-Za-z_]\w*::\w+', text):
        # Pointers to members: CodeWarrior uses the ARM C++ ABI layout (the
        # virtual flag in the adjustment word), x86 Itanium another, and the
        # game's tables hold ARM-layout values. The interpreter runs these.
        return None, 'pointer to member (runs in the interpreter)'
    text = widen_declarations(text)
    text = tail_return(text, f.impl, f.path.suffix == '.cpp')
    if keeps_r0(f):
        text = return_this(text, f, f.path.suffix == '.cpp')
    text = widen_return(text, f.impl)
    text = volatile_registers(text)
    for old, new in player_build.PASSTHROUGH.get(f.impl, ()):
        text = text.replace(old, new)
    text = re.sub(r'^.*extern [^;]*target_[0-9a-f]{8}_a\d+\(.*\n', '', text, flags=re.M)
    text = re.sub(r'(target_[0-9a-f]{8})_a\d+', r'\1', text)
    flags = [f'-I{ROOT / "include"}', f'-I{ROOT}', f'-I{ROOT / "port/include"}']
    return cached_compile(text, f.path.suffix, flags, f.impl)


def library_flags(info):
    """Native flags and staged source for a library reconstruction unit."""
    from sdk_objects import build as sdk_build
    args, env, source = sdk_build(ROOT / info['source'], info['mode'], info['version'], compile_inputs=True)
    flags = [f'-I{ROOT / "port/include/sdk"}']
    it = iter(args[1:])
    for a in it:
        a = str(a)
        if a.startswith('-D'):
            flags.append(a)
        elif a == '-i':
            flags.append(f'-I{next(it)}')
        elif a in ('-prefix', '-include'):
            flags += ['-include', str(next(it))]
    # Assembly in the sources is removed after preprocessing (strip_asm);
    # those routines run in the interpreter or the runtime instead.
    flags += ['-DSDK_PORT', '-DSDK_ASSERT(x)=', '-DSDK_ASSERTMSG(...)=', '-DSDK_NULL_ASSERT(x)=',
              '-DSDK_MINMAX_ASSERT(...)=', '-DSDK_ALIGN4_ASSERT(x)=', '-DSDK_ALIGN2_ASSERT(x)=',
              '-DSDK_ASSERT_ON_COMPILE(...)=', '-DSDK_WARNING(...)=', '-DPLATFORM_INTRINSIC_FUNCTION_BIT_CLZ32=__builtin_clz']
    # Inline what is marked inline, as the retail build did: the functions
    # then make the same calls, and check_native.py can compare them.
    flags.append('-finline-hint-functions')
    if '/gs/' in Path(source).as_posix():  # GameSpy: the Nintendo DS sockets, not those of Windows
        flags += ['-U_WIN32', '-UWIN32', '-U__WIN32', '-U__WIN32__']
    return Path(source), flags


def plain_c(text):
    """CodeWarrior's C as clang accepts it: assembly routines leave ordinary
    prototypes, `((T *)p)++` changes p itself, and no symbol is weak."""
    text = re.sub(r'\basm\s+(?=[\w*\s]+\([^;{}]*\)\s*;)', '', text)
    text = re.sub(r'__attribute__\s*\(\(weak\)\)', '', text)  # port_link.py looks for ordinary symbols
    return re.sub(r'\(\(((?:const\s+)?\w+\s*\*+)\s*\)\s*(\*?\w+)\)\s*(\+\+|--|\+=|-=|=(?!=))', r'(*(\1 *)&\2)\3', text)


def shared_statics(text):
    """Mark a file's static variables as used from outside: functions the game
    has from elsewhere write them too, so clang must not take a variable this
    file only reads for a constant."""
    out, depth, pos = [], 0, 0
    for m in re.finditer(r'[{}]|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|\bstatic\b', text):
        if m[0] in '{}':
            depth += 1 if m[0] == '{' else -1
        elif m[0] == 'static' and not depth:
            head = re.match(r'[^;={(]*(\(\s*\*)?(.)', text[m.end():m.end() + 400], re.S)
            if head and (head[1] or head[2] != '('):
                out.append(text[pos:m.end()] + ' __attribute__((used))')
                pos = m.end()
    return ''.join(out) + text[pos:]


def without_static(text, names):
    for name in names:
        text = re.sub(r'\bstatic\s+(?:inline\s+|__inline\s+)?([^;{}()=]*?\b' + re.escape(name) + r'\s*\()', r'\1', text)
    return text


def _block_end(text, i):
    """Index after the brace block starting at text[i] == '{'."""
    depth = 0
    for j in range(i, len(text)):
        if text[j] == '{':
            depth += 1
        elif text[j] == '}':
            depth -= 1
            if not depth:
                return j + 1
    return len(text)


def struct_result(text, name, struct):
    """ARM returns a struct of more than 4 bytes through a pointer the caller
    passes first; this i386 ABI uses edx:eax, and game code calls by the ARM
    rule. Spell the pointer out in a library function and its callers."""
    text = re.sub(rf'\breturn\s+{name}\s*\(([^;]*)\)\s*;',
                  rf'{{ {struct} wwdiy_r; {name}(&wwdiy_r, \1); return wwdiy_r; }}', text)
    text = re.sub(rf'\b{struct}\s+(\w+)\s*=\s*{name}\s*\(([^;]*)\)\s*;', rf'{struct} \1; {name}(&\1, \2);', text)
    m = re.search(rf'\b{struct}\s+{name}\s*\([^;{{]*\)\s*\{{', text)
    if m:
        end = _block_end(text, m.end() - 1)
        body = re.sub(r'\breturn\s+(\w+)\s*;', r'{ *wwdiy_out = \1; return; }', text[m.end():end])
        text = text[:m.end()] + body + text[end:]
    return re.sub(rf'\b{struct}\s+{name}\s*\(', f'void {name}({struct} *wwdiy_out, ', text)


def strip_asm(text):
    """Remove CodeWarrior assembly from preprocessed C.

    `asm T f(...) { ... }` becomes the prototype `T f(...);` (the routine is
    supplied by the interpreter or the runtime); an `asm { clz a, b }` block
    becomes the builtin; any other inline block traps if it is ever reached.
    """
    out, pos = [], 0
    for m in re.finditer(r'\b(?:asm|__asm)\b', text):
        if m.start() < pos:
            continue
        k = m.end()
        while k < len(text) and text[k] in ' \t\r\n':
            k += 1
        if k < len(text) and text[k] == '(':
            continue  # GCC-style asm(...) statement: leave to the compiler
        if k < len(text) and text[k] == '{':
            end = _block_end(text, k)
            body = text[k + 1:end - 1].strip()
            clz = re.fullmatch(r'clz\s+(\w+)\s*,\s*(\w+)\s*;?', body)
            repl = f'{clz[1]} = {clz[2]} ? __builtin_clz({clz[2]}) : 32;' if clz else '__builtin_trap();'
            out.append(text[pos:m.start()] + repl)
            pos = end
            continue
        brace = text.find('{', k)
        semi = text.find(';', k)
        if brace < 0 or (0 <= semi < brace):
            continue  # a declaration such as `asm void f(void);`
        out.append(text[pos:m.start()] + text[k:brace].rstrip() + ';\n')
        pos = _block_end(text, brace)
    out.append(text[pos:])
    return ''.join(out)


def library_unit(key, fs):
    """Compile a library source file whole; `fs` are its functions in the game.
    Returns (key, object or None, error)."""
    info = fs[0].path
    try:
        source, flags = library_flags(info)
    except Exception as e:  # noqa: BLE001
        return key, None, f'flags: {e}'
    name = re.sub(r'\W', '_', f'{key[0]}_{key[1]}_{key[2]}')
    flags = [f'-I{source.parent}', *flags]
    pre = OUT / 'pre' / f'{name}.i'
    pre.parent.mkdir(parents=True, exist_ok=True)
    if not (os.environ.get('PORT_FAST') and pre.exists()):
        r = subprocess.run([str(ZIG), 'cc', *COMMON, '-std=gnu89', *flags, '-E', '-P', str(source), '-o', str(pre)],
                           capture_output=True, text=True, encoding='latin-1')
        if r.returncode:
            return key, None, 'preprocess: ' + r.stderr[-2000:]
    text = plain_c(strip_asm(pre.read_text(encoding='latin-1')))
    # Routines the runtime replaces (HLE_FN): drop the library's own
    # definition so that every call, including calls from the same file,
    # reaches the replacement.
    # The same for a function of this file that the game has from elsewhere
    # (another version of the file, or decompiled): the matched functions call
    # it at a known address, and this file's own may differ. PM_SetAmp once
    # waited for a lock at another version's address that way.
    own = {f.impl for f in fs}
    elsewhere = {n for f in fs for n in f.path.get('bindings', {}) if re.fullmatch(r'[A-Za-z_]\w*', n)} - own
    for other in sorted(elsewhere | set(HLE_NAMES)):
        if other in text:
            text = remove_definition(text, other)
            text = re.sub(r'\bstatic\s+(?:inline\s+|__inline\s+)?([^;{}()=]*?\b' + re.escape(other) + r'\s*\()',
                          r'\1', text)
    # Functions the cartridge has at their own address must stay ordinary
    # global functions: clang may inline away, or change the calling
    # convention of, a static one, and other code reaches them by address.
    for f in fs:
        f.returns = result_type(text, f.impl)
        f.params = parameter_kinds(text, f.impl)
    text = plain_narrow_types(text)
    for f in fs:
        text = widen_return(text, f.impl)
        text = narrow_on_entry(text, f.impl)
        text = re.sub(r'\bstatic\s+(?:inline\s+|__inline\s+)?([^;{}()=]*?\b' + re.escape(f.impl) + r'\s*\()',
                      r'\1', text)
    text = shared_statics(struct_result(text, 'NNSi_G2dFontGetTextRect', 'NNSG2dTextRect'))
    obj, err = cached_compile(text, '.c', LIB_FLAGS, name)
    mixed = set(re.findall(r"static declaration of '(\w+)' follows non-static", err or ''))
    if mixed:
        obj, err = cached_compile(without_static(text, mixed), '.c', LIB_FLAGS, name)
    return key, obj, err


NARROW_RESULTS = [('u8', r'unsigned\s+char|u8|bool|uint8_t|byte|uchar|undefined1'), ('u16', r'unsigned\s+short|u16|uint16_t|ushort|undefined2'),
                  ('s8', r'signed\s+char|char|s8|int8_t'), ('s16', r'short|s16|int16_t|fx16')]


def result_type(text, impl):
    """What a function returns, for check_native.py: 0 nothing, 1 a word, 2 two
    words, 'u8' .. 's16' a narrow integer, or 'float' or 'double' (another
    register on x86)."""
    m = re.search(r'([A-Za-z_][\w\s\*]*?)\b' + re.escape(impl) + r'\s*\(', text)
    if not m or '*' in m[1]:
        return 1
    if m[1].split()[-1:] == ['void']:
        return 0
    if re.search(r'\b(?:float|f32|double|f64)\b', m[1]):
        return 'float' if re.search(r'\b(?:float|f32)\b', m[1]) else 'double'
    if re.search(r'long\s+long|\b(?:u64|s64|fx64|uint64_t|int64_t)\b', m[1]):
        return 2
    return narrow_kind(m[1]) or 1


def narrow_kind(text):
    return next((kind for kind, words in NARROW_RESULTS if re.search(r'\b(?:' + words + r')\b', text)), None)


def parameter_kinds(text, impl):
    """One entry per word of the arguments: 1, or the kind of a narrow integer."""
    kinds = []
    params = definition_parameters(text, impl)
    for p in params if isinstance(params, list) else []:
        if re.search(r'[*\[(&]', p):
            kinds.append(1)
        elif re.search(r'long\s+long|\b(?:u64|s64|fx64|uint64_t|int64_t|double|f64)\b', p):
            kinds += [1, 1]
        else:
            kinds.append(narrow_kind(p.rsplit(None, 1)[0]) or 1)
    return kinds


def collect(funcs):
    """What the functions take and return: ARITY, WORDS, STRUCT_RETURNS and
    each one's `returns` and `params`."""
    texts = {}
    for f in funcs:
        if f.kind != 'function':
            continue
        if f.path not in texts:
            texts[f.path] = link_view(link_text(f.path))
        impl = transfers()[f.impl]['source'] if f.impl in transfers() else f.impl
        f.returns = result_type(texts[f.path], impl)
        f.params = parameter_kinds(texts[f.path], impl)
        if impl.endswith('_globalinit'):
            f.returns = 0  # made by the compiler: the file has no definition to read
        if returns_struct(texts[f.path], impl):
            STRUCT_RETURNS.add(f.addr)
        params = definition_params(texts[f.path], impl)
        if isinstance(params, list):
            ARITY.setdefault((f.module, f.addr), len(params))
            WORDS.setdefault((f.module, f.addr), len(f.params))
    for f in funcs:
        if f.kind == 'library' and (f.module, f.addr) not in ARITY:
            count = library_arity(f)
            if count is not None:
                ARITY[(f.module, f.addr)] = count
    for (m, a), n in ARITY.items():
        _ARITY_BY_ADDR.setdefault(a, set()).add(n)
    ir.arm_flow.differential.DECLARED.update({a: n for (_, a), n in ARITY.items()})


def main():
    parts, funcs = gather()
    from collections import Counter
    print('functions:', Counter(f.kind for f in funcs))
    collect(funcs)
    jobs = [f for f in funcs if f.kind == 'function']
    print('parameter counts:', len(ARITY), 'struct results:', len(STRUCT_RETURNS))
    # Library units: one per (source, version), compiled whole.
    # One object per library source file (the same file is matched under
    # several compiler versions; natively they are the same code).
    by_file = {}
    for f in funcs:
        if f.kind == 'library':
            by_file.setdefault(f.path['source'], []).append(f)
    units = {}
    for source, fs in by_file.items():
        version = Counter((f.path['version'], f.path['mode']) for f in fs).most_common(1)[0][0]
        rep = next(f for f in fs if (f.path['version'], f.path['mode']) == version)
        for f in fs:
            f.path = dict(f.path, unit_version=version)
        units[(source, *version)] = fs
        units[(source, *version)].sort(key=lambda f: f is not rep)
    print('library units:', len(units))
    failures = {}

    def run_function(f):
        obj, err = function_unit(f)
        return f, obj, err

    limit = int(os.environ.get('PORT_LIMIT', '0')) or None
    with ThreadPoolExecutor(int(os.environ.get('PORT_JOBS', '4'))) as pool:
        done = 0
        for f, obj, err in pool.map(run_function, jobs[:limit]):
            done += 1
            if err:
                failures[f'{f.module} {f.addr:08x} {f.impl}'] = err
            f.unit = obj
        for key, obj, err in pool.map(lambda key: library_unit(key, units[key]), list(units)[:limit]):
            if err:
                failures['unit ' + ' '.join(key)] = err
            for f in units[key]:
                f.unit = obj
    (OUT / 'failures.txt').write_text(''.join(f'=== {k}\n{v}\n' for k, v in sorted(failures.items())),
                                      encoding='latin-1')
    print('compiled; failures:', len(failures))
    import port_link
    port_link.link(parts, funcs, units, ARITY)


if __name__ == '__main__':
    main()
