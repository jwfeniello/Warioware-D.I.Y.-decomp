"""Compile one function through LLVM's intermediate code (LLVM IR).

build.py compiles most functions from their text. Three things cannot be said
in C++ source, so a function that needs one of them comes here: its whole
file is compiled to IR, everything but the function and its inline helpers is
taken out, and the text of the IR is changed before it becomes x86 code.

* Pointers to member functions. CodeWarrior stores {function, 2 * adjustment
  + virtual}, x86 compilers {function + virtual, adjustment}, and the game's
  tables hold CodeWarrior's form. `member_pointers` makes the code read and
  write that form.
* Arguments that are missing in the C because the ARM register already held
  the value. `fill_arguments` adds what the retail code has in the register
  (arm_flow.py); a value it cannot name is an error, never a guess.
* Structs returned by value: ARM returns more than 4 bytes through a pointer
  in the first argument, which the callee must not pop.
"""
import re

import arm_flow

EMIT = ['-S', '-emit-llvm', '-g0', '-fno-discard-value-names', '-Xclang', '-disable-llvm-passes']
NAME = r'(?:"[^"]+"|[\w.$]+)'
DS_NAME = re.compile(r'(?:target|method)_([0-9a-f]{8})')
IMPL_NAME = re.compile(r'^(main|itcm|ov\d{3})_([0-9a-f]{8})_(?:usa|eur)_\w+$')


IN_MEMORY = set()  # (module, address) of the functions that return a struct through a pointer


class Unsupported(Exception):
    """The function has to stay in the interpreter; the text says why."""


class WordStruct(Unsupported):
    """The code returns structs of one word: they belong in a register."""


def split_top(text):
    """Pieces of `text` between commas outside brackets."""
    out, depth, cur, quoted = [], 0, '', False
    for ch in text:
        if ch == '"':
            quoted = not quoted
        if not quoted:
            if ch in '([{<':
                depth += 1
            elif ch in ')]}>':
                depth -= 1
        if ch == ',' and not depth and not quoted:
            out.append(cur.strip())
            cur = ''
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def closing(text, i):
    """Index after the bracket that closes the one at text[i]."""
    depth, quoted = 0, False
    for j in range(i, len(text)):
        ch = text[j]
        if ch == '"':
            quoted = not quoted
        elif not quoted and ch in '([{':
            depth += 1
        elif not quoted and ch in ')]}':
            depth -= 1
            if not depth:
                return j + 1
    raise Unsupported('unbalanced brackets in the IR')


class Module:
    """The IR of one file, cut into its top-level entities."""

    def __init__(self, text):
        self.head, self.types, self.globals, self.functions = [], {}, {}, {}
        self.declares, self.tail, self.order = {}, [], []
        lines = text.split('\n')
        i = 0
        while i < len(lines):
            line = lines[i]
            if line.startswith('define '):
                j = i
                while lines[j] != '}':
                    j += 1
                name = re.search(r'@(' + NAME + r')\(', line)[1]
                self.functions[name] = lines[i:j + 1]
                i = j + 1
                continue
            m = re.match(r'@(' + NAME + r') = (.*)', line)
            if m:
                self.globals[m[1]] = m[2]
            elif re.match(r'%(' + NAME + r') = type ', line):
                n, _, t = line[1:].partition(' = type ')
                self.types[n] = t
            elif line.startswith('declare '):
                self.declares[re.search(r'@(' + NAME + r')\(', line)[1]] = line
            elif line.startswith(('source_filename', 'target ')):
                self.head.append(line)
            elif line.startswith(('attributes ', '!')):
                self.tail.append(line)
            i += 1

    def size_align(self, t):
        t = t.strip()
        if t in ('ptr', 'i32', 'float'):
            return 4, 4
        if t in ('i64', 'double'):
            return 8, 8
        if t in ('i8', 'i1'):
            return 1, 1
        if t == 'i16':
            return 2, 2
        m = re.fullmatch(r'\[(\d+) x (.*)\]', t)
        if m:
            s, a = self.size_align(m[2])
            return int(m[1]) * s, a
        if t.startswith('%'):
            return self.size_align(self.types[t[1:]])
        packed = t.startswith('<{')
        if packed or t.startswith('{'):
            at, most = 0, 1
            inner = t.strip('<>').strip()[1:-1]
            for p in split_top(inner):
                s, a = self.size_align(p)
                if packed:
                    a = 1
                at = (at + a - 1) // a * a + s
                most = max(most, a)
            return (at + most - 1) // most * most, most
        raise Unsupported('size of ' + t)

    def words(self, argument):
        """Stack words an argument of a call takes."""
        m = re.search(r'\bbyval\(', argument)
        if m:
            t = argument[m.end():closing(argument, m.end() - 1) - 1]
            return (self.size_align(t)[0] + 3) // 4
        t = re.match(r'(ptr|i\d+|float|double)\b', argument)
        if not t:
            raise Unsupported('argument type ' + argument[:40])
        return {'i64': 2, 'double': 2}.get(t[1], 1)


def references(text):
    return set(re.findall(r'@(' + NAME + r')', text))


def keep_function(mod, impl):
    """Reduce the module to `impl` and the inline helpers it uses. Returns the
    name of its symbol."""
    own = [n for n in mod.functions if n == impl] or [n for n in mod.functions if re.search(r'(?<![A-Za-z0-9_])' + re.escape(impl) + r'(?!\w)', n)
           or re.search(r'\d' + re.escape(impl) + r'(?![a-z0-9])', n)]
    if len(own) != 1:
        raise Unsupported('definition not found in the IR')
    own = own[0]
    keep, work, external = {own}, [own], {}
    used_globals = set()
    while work:
        n = work.pop()
        for r in references('\n'.join(mod.functions[n]) if n in mod.functions else mod.globals[n]):
            if r in keep or r in used_globals:
                continue
            if r in mod.functions:
                head = mod.functions[r][0]
                if re.match(r'define (internal|linkonce_odr|weak_odr|available_externally)', head) and not DS_NAME.search(r):
                    keep.add(r)
                    work.append(r)
                else:
                    external[r] = 'declare void @' + r + '(...)'
            elif r in mod.globals:
                used_globals.add(r)
                work.append(r)
    for n in keep - {own}:
        head = re.sub(r'^define (?:internal|linkonce_odr|weak_odr|available_externally)', 'define internal', mod.functions[n][0])
        mod.functions[n][0] = re.sub(r' comdat(?:\([^)]*\))?', '', re.sub(r'\bhidden ', '', head))
    mod.functions[own][0] = re.sub(r' comdat(?:\([^)]*\))?', '',
                                   re.sub(r'^define (?:internal|linkonce_odr|weak_odr) ', 'define ', mod.functions[own][0]))
    everything = [l for lines in mod.functions.values() for l in lines[1:]] + list(mod.globals.values())
    mod.functions = {n: mod.functions[n] for n in mod.functions if n in keep}
    kept, own_variables = {}, []
    for n in mod.globals:
        if n not in used_globals:
            continue
        g = mod.globals[n]
        if re.match(r'(?:external|extern_weak)\b', g):
            kept[n] = g
        elif DS_NAME.search(n):
            kept[n] = 'external global i8'  # defined by the file: the DS address is the variable
        elif re.match(r'(?:private|internal)\b.*?\bconstant\b', g):
            kept[n] = g
        elif re.match(r'(?:dso_local )?(?:local_unnamed_addr )?(?:unnamed_addr )?constant\b', g):
            kept[n] = 'internal ' + re.sub(r'^dso_local ', '', g)
        elif re.match(r'internal global\b', g) and 'zeroinitializer' not in g and only_read(everything, n):
            kept[n] = g.replace('global', 'constant', 1)
        else:
            own_variables.append(n)
            kept[n] = 'external global i8'
    mod.globals = kept
    mod.own_variables = own_variables
    mod.declares.update({n: d for n, d in external.items() if n not in mod.declares})
    return own


def member_pointers(lines):
    """Change the handling of pointers to member functions from the x86 to
    CodeWarrior's form. clang names the values of every such operation, so
    each is found by name."""
    out = []
    for line in lines:
        m = re.match(r'(\s*)(%(?:memptr\.adj|src\.adj)\d*) = extractvalue \{ i32, i32 \} (.*), 1(.*)', line)
        if m and 'memptr' in m[2]:
            out.append(f'{m[1]}{m[2]}.raw = extractvalue {{ i32, i32 }} {m[3]}, 1')
            out.append(f'{m[1]}{m[2]} = ashr i32 {m[2]}.raw, 1')
            continue
        m = re.match(r'(\s*%\S+ = )and i32 (%memptr\.ptr(\d*)), 1(.*)', line)
        if m:
            out.append(f'{m[1]}and i32 ' + adjustment_of(out, m[2]) + f'.raw, 1{m[4]}')
            continue
        m = re.match(r'(\s*%\S+ = )sub i32 (%memptr\.ptr\d*), 1(.*)', line)
        if m:
            out.append(f'{m[1]}sub i32 {m[2]}, 0{m[3]}')
            continue
        m = re.match(r'(\s*%adj\d* = (?:add|sub) nsw i32 %src\.adj\d*, )(-?\d+)(.*)', line)
        if m:
            out.append(f'{m[1]}{2 * int(m[2])}{m[3]}')
            continue
        out.append(member_constants(line))
    return out


def adjustment_of(out, pointer):
    """The `memptr.adj` value read together with this `memptr.ptr`: the last
    one before it."""
    for line in reversed(out):
        m = re.match(r'\s*(%memptr\.adj\d*) = ashr', line)
        if m:
            return m[1]
    raise Unsupported('pointer to member without adjustment')


def member_constants(text):
    """The same for constants: {5, 0} is the virtual function in the second
    slot on x86, {4, 1} in the game."""
    def change(m):
        pointer, adj = m[1], int(m[2])
        if re.fullmatch(r'-?\d+', pointer) and int(pointer) & 1:
            return f'{{ i32, i32 }} {{ i32 {int(pointer) - 1}, i32 {2 * adj + 1} }}'
        return f'{{ i32, i32 }} {{ i32 {pointer}, i32 {2 * adj} }}'
    return re.sub(r'\{ i32, i32 \} \{ i32 (-?\d+|ptrtoint \(ptr @' + NAME + r' to i32\)), i32 (-?\d+) \}', change, text)


CALL = re.compile(r'(\s*)(%\S+ = )?((?:tail |musttail |notail )?(?:call|invoke) )(.*)')


def parse_call(line):
    """(indent, result, keyword, type, callee, [arguments], rest) or None."""
    m = CALL.match(line)
    if not m:
        return None
    rest = m[4]
    c = re.search(r'([@%]' + NAME + r')\(', rest)
    if not c:
        return None
    end = closing(rest, c.end() - 1)
    return m[1], m[2] or '', m[3], rest[:c.start()], c[1], split_top(rest[c.end():end - 1]), rest[end:]


def fill_arguments(mod, lines, func, arity):
    """Give every call of a known function all the arguments it reads."""
    sites = {}
    for site in arm_flow.call_values(func.module, func.addr, func.size):
        sites.setdefault(site[1] & ~1, []).append(site)
    parsed = [parse_call(l) for l in lines]
    counts, seen = {}, {}
    for p in parsed:
        d = DS_NAME.search(p[4]) if p else None
        if d:
            counts[d[1]] = counts.get(d[1], 0) + 1
    out, entry, previous, number = [], set(), None, 0
    for line, p in zip(lines, parsed):
        if re.match(r'\S+:', line):
            previous = None  # a new basic block
        d = DS_NAME.search(p[4]) if p and p[4].startswith('@') else None
        if not d:
            if p and not p[4].startswith('@llvm.'):
                previous = (len(out), None)
            out.append(line)
            continue
        address = int(d[1], 16) & ~1
        order = seen.get(d[1], 0)
        seen[d[1]] = order + 1
        indent, result, keyword, kind, callee, args, rest = p
        have = sum(mod.words(a) for a in args)
        need = {i for i in arm_flow.needed(func.module, address) if i >= have}
        total = max([arity(address) or 0] + [i + 1 for i in need])
        here = sites.get(address, [])
        for i in range(have, total):
            if i not in need:
                args.append('i32 0')
                continue
            values = [(s[2] + s[3])[i] if i < 8 else None for s in here]
            if values and all(v == values[0] for v in values):
                value = values[0]
            elif len(values) == counts[d[1]]:
                value = values[order]
            else:
                value = None
            if value and value[0] == 'in':
                entry.add(value[1])
                args.append(f'i32 %wwdiy.in{value[1]}')
            elif value and value[0] == 'const':
                args.append(f'i32 {value[1]}')
            elif value == arm_flow.LEFT:
                args.append('i32 0')
            else:
                known = None
                if value and value[0] == 'ret' and previous and previous[1] is not None:
                    number += 1
                    known = returned(out, previous, value[1], sites, f'%wwdiy.ret{number}')
                elif i < 2 and i == have:
                    known = tested_value(out)
                if not known and i in arm_flow.needed(func.module, address, True):
                    raise Unsupported(f'argument {i} of {callee}: the retail code does not say what it is')
                args.append(known or 'i32 0')
        previous = (len(out), address)
        kind = re.sub(r'\s*\([^()]*\)\s*$', ' ', kind)  # the callee's type: the arguments decide
        out.append(f'{indent}{result}{keyword}{kind}{callee}(' + ', '.join(args) + ')' + rest)
    if entry:
        at = next(i for i, l in enumerate(out) if re.match(r'\S+:', l)) + 1
        code = ['  %wwdiy.fp = call ptr @llvm.frameaddress.p0(i32 0)']
        for i in sorted(entry):
            code += [f'  %wwdiy.p{i} = getelementptr i8, ptr %wwdiy.fp, i32 {8 + 4 * i}',
                     f'  %wwdiy.in{i} = load volatile i32, ptr %wwdiy.p{i}, align 4']
        out[at:at] = code
        mod.declares['llvm.frameaddress.p0'] = 'declare ptr @llvm.frameaddress.p0(i32 immarg)'
    return out


def wide_results(mod, lines):
    """A narrow result of another function: it comes widened to the whole
    register and the retail caller uses the register as it is, whatever type
    its declaration gives."""
    wide, out = {}, []
    for line in lines:
        p = parse_call(line)
        t = re.search(r'\b(zeroext |signext )i(1|8|16) (\([^()]*\) ?)?$', p[3]) if p else None
        if t and p[1] and not p[4].startswith('@llvm.') and p[4][1:] not in mod.functions and 'invoke' not in p[2]:
            name = p[1].split()[0]
            quoted = name[:-1] + '.wide"' if name.endswith('"') else name + '.wide'
            out.append(line.replace(p[1] + p[2], quoted + ' = ' + p[2], 1).replace(t[0], 'i32 ' + (t[3] or ''), 1))
            out.append(f'{p[0]}{name} = icmp ne i32 {quoted}, 0' if t[2] == '1' else f'{p[0]}{name} = trunc i32 {quoted} to i{t[2]}')
            wide[name] = quoted
            continue
        c = re.match(r'(\s*%\S+ = )(?:zext|sext) i(?:8|16) (%\S+) to i32(.*)', line)
        if c and c[2] in wide:
            line = f'{c[1]}add i32 {wide[c[2]]}, 0{c[3]}'
        out.append(line)
    return out


def returned(out, previous, call, sites, name):
    """The result of the call before, which retail code made at `call`, as an
    argument; the line of that call gets a result if it has none."""
    at, target = previous
    if not any(s[0] == call and s[1] & ~1 == target for l in sites.values() for s in l):
        return None
    indent, result, keyword, kind, callee, args, rest = parse_call(out[at])
    t = re.search(r'(void|ptr|i\d+)(\s*\([^()]*\))?\s*$', kind)
    if not t or t[1] not in ('void', 'i32', 'ptr'):
        return None
    if t[1] != 'void':
        return f'{t[1]} {result[:-3]}'
    out[at] = (f'{indent}{name} = {keyword}{kind[:t.start(1)]}i32{kind[t.end(1):]}{callee}('
               + ', '.join(args) + ')' + rest)
    return 'i32 ' + name


def tested_value(out):
    """The value whose test led to the block being written, as in
    `if (object->next) release();`: it is still in its register."""
    at = next((i for i in range(len(out) - 1, -1, -1) if re.match(r'\S+:', out[i])), None)
    if at is None or any(parse_call(l) for l in out[at + 1:]):
        return None
    label = re.match(r'([^\s:]+):', out[at])[1]
    jumps = [l for l in out[:at] if re.search(r'label %' + re.escape(label) + r'(?![\w.])', l)]
    if len(jumps) != 1:
        return None
    m = re.match(r'\s*br i1 (%\S+), label', jumps[0])
    if not m:
        return None
    for l in out[:at]:
        t = re.match(r'\s*' + re.escape(m[1]) + r' = icmp (?:ne|eq) (ptr|i32) (%\S+), (?:null|-?\d+)$', l)
        if t:
            return f'{t[1]} {t[2]}'
    return None


def returned_size(mod, line):
    """Size of the struct a definition or call returns in memory, or 0."""
    m = re.search(r'\bsret\(', line)
    return mod.size_align(line[m.end():closing(line, m.end() - 1) - 1])[0] if m else 0


def word_structs(mod, lines):
    """Calls that get a struct of one word in memory get it in the result
    register instead, where ARM functions return it."""
    out, number = [], 0
    for line in lines:
        size = returned_size(mod, line)
        p = parse_call(line) if 0 < size <= 4 else None
        if not p or p[4][1:] in mod.functions:  # helpers inside the module agree among themselves
            out.append(line)
            continue
        indent, _, keyword, kind, callee, args, rest = p
        if size == 3 or 'void' not in kind:
            raise Unsupported('returns a struct of an odd size')
        number += 1
        name, place = f'%wwdiy.word{number}', args[0].split()[-1]
        out.append(f'{indent}{name} = {keyword}i32 {callee}({", ".join(args[1:])}){rest}')
        if size < 4:
            out.append(f'{indent}{name}.t = trunc i32 {name} to i{8 * size}')
            name += '.t'
        out.append(f'{indent}store i{8 * size} {name}, ptr {place}, align 1')
    return out


def drop_sret(line):
    """Without the attribute the callee leaves the hidden pointer on the
    stack, as every other caller expects."""
    m = re.search(r'\bsret\(', line)
    while m:
        line = line[:m.start()] + line[closing(line, m.end() - 1):].lstrip()
        m = re.search(r'\bsret\(', line)
    return line


def only_read(lines, name):
    """Does the file do nothing but load the variable? Then it is a table that
    was left without a `const`."""
    use = re.compile(r'@' + re.escape(name) + r'(?![\w.$])')
    return all(re.match(r'\s*%\S+ = load ', l) for l in lines if use.search(l))


def variable_addresses(mod, func, used):
    """{variable the file defines without its address: target_ name}. The
    retail code has the address among its constants; with one such variable,
    it is the one constant the IR does not explain."""
    if not mod.own_variables:
        return {}
    named = {int(m[1], 16) for m in map(DS_NAME.search, used) if m}
    left = [a for a in arm_flow.pool_addresses(func.module, func.addr, func.size) if a not in named]
    if len(mod.own_variables) != 1 or len(left) != 1:
        raise Unsupported('the file defines the variable ' + ', '.join(mod.own_variables))
    return {mod.own_variables[0]: f'target_{left[0]:08x}'}


def bind(text, bindings):
    """The IR with the addresses of another function made from the same source."""
    table = {n[7:]: f'{a:08x}' for n, a in bindings.items() if n.startswith('target_')}
    return re.sub(r'(?<=target_)[0-9a-f]{8}', lambda m: table.get(m[0], m[0]), text)


def rewrite(text, func, arity, bindings=None, name=None):
    """The IR of `func` alone, ready to compile; called `name` if given."""
    mod = Module(bind(text, bindings) if bindings else text)
    own = keep_function(mod, func.impl)
    if 0 < returned_size(mod, mod.functions[own][0]) <= 4:
        if any(returned_size(mod, l) > 4 for lines in mod.functions.values() for l in lines[1:]):
            raise Unsupported('returns a struct of one word and gets larger ones')
        raise WordStruct('returns a struct of one word')
    if returned_size(mod, mod.functions[own][0]):
        IN_MEMORY.add((func.module, func.addr))
    for n, lines in mod.functions.items():
        lines = [drop_sret(l) for l in word_structs(mod, member_pointers(lines))]
        mod.functions[n] = wide_results(mod, fill_arguments(mod, lines, func, arity) if n == own else lines)
    body = '\n'.join('\n'.join(l) for l in mod.functions.values())
    tables = {n: member_constants(g) for n, g in mod.globals.items()}
    used = references(body + '\n'.join(tables.values()))
    # Another function of the project: by its DS address.
    rename = variable_addresses(mod, func, used)
    for r in used:
        m = IMPL_NAME.match(r)
        if m and r not in mod.functions:
            rename[r] = f'target_{m[2]}'
    declares = {n: drop_sret(d) for n, d in mod.declares.items() if n in used and n not in rename and n not in mod.functions}
    for n in rename.values():
        if n not in declares and n not in tables:
            if n in [rename[v] for v in mod.own_variables]:
                tables[n] = 'external global i8'
            else:
                declares[n] = f'declare void @{n}(...)'
    parts = mod.head + [f'%{n} = type {t}' for n, t in mod.types.items()]
    parts += [f'@{n} = {g}' for n, g in tables.items() if n not in mod.own_variables] + [body] + list(declares.values())
    parts += [l for l in mod.tail if l.startswith('attributes ') or '!' in l and not l.startswith('!llvm.dbg')]
    text = '\n'.join(parts) + '\n'
    if rename:
        text = re.sub(r'@(' + '|'.join(map(re.escape, rename)) + r')\b', lambda m: '@' + rename[m[1]], text)
    if name:
        text = re.sub(r'@' + re.escape(own) + r'(?![\w.$])', '@' + name, text)
    return re.sub(r' comdat(?=[, \n])', '', text)
