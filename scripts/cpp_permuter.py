"""Search for the source shape of a near-miss USA function by random rewrites.

usage: python scripts/cpp_permuter.py main:201a870 ov012:21e43a8 ...
           [--source FILE] [--seconds 60] [--jobs 5] [--seed N] [--resume] [--every | --types]

For each function this takes its draft (src/usa/<area>/_nonmatching, or
--source), rewrites the function's body at random (statement order, where
locals are declared, temporaries, operand order, integer types, loop forms,
inline accessors ...) and keeps what brings the compiled code closer to retail.
A result with the retail bytes is right whatever the rewrite was, so nothing
checks that a step keeps the meaning.

It also changes how the called functions are declared: void or int results, and
the parameter types of data/matches where a matched source defines the callee.
A result that nothing uses still takes a temporary, which moves instructions
and registers further on; often two declarations have to change together.

tools/decomp-permuter does the same for C; this one reads the C++ drafts, and
is much faster because it compiles about a hundred variants per run of the
compiler: starting it takes far longer than compiling a function.

The best source of each function is written to build/cpp-permuter/<function>/
(best.cpp, macros expanded) with its score, and exact.cpp when it is exact.
Carry the change over to the readable draft by hand. --resume goes on from the
best.cpp of an earlier run (give another --seed). --every goes through all
single rewrites of a state, nearest first, instead of random ones: better for
drafts that differ in a few instructions. --types tries only declarations, up
to three at a time: the called functions and the types of the integer locals
(flags are often bool, and it can take two of them to see the difference).
"""
import argparse
import difflib
import hashlib
import itertools
import os
import random
import re
import struct
import subprocess
import sys
import threading
import time
from concurrent.futures import ProcessPoolExecutor, as_completed
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import differential
from modules import ROOT, modules
from src_layout import build_copy
from verify import backend_flags, mw_optimization, mw_version

OUT = ROOT / "build/cpp-permuter"
CW = ROOT / "tools/cw/mwccarm"
BATCH = 100
POPULATION = 14

TOKEN = re.compile(
    r"""\s+|//[^\n]*|/\*.*?\*/|("(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|0[xX][0-9a-fA-F]+[uUlL]*|\d+\.\d*[fF]?|\d+[uUlL]*"""
    r"""|[A-Za-z_]\w*|->\*|\.\*|<<=|>>=|\.\.\.|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|::|.)""", re.S)
OPEN, CLOSE = {"(": ")", "[": "]", "{": "}"}, {")", "]", "}"}
IDENT = re.compile(r"[A-Za-z_]\w*$")
KEYWORDS = {"if", "else", "for", "while", "do", "switch", "case", "default", "return", "break", "continue",
            "goto", "sizeof", "new", "delete", "static_cast", "reinterpret_cast", "const_cast", "this",
            "true", "false", "struct", "union", "enum", "class", "typedef", "extern", "operator", "__typeof__"}
BUILTIN = {"int", "unsigned", "signed", "char", "short", "long", "bool", "void", "const", "volatile"}
INTEGERS = ["int", "unsigned int", "short", "unsigned short", "unsigned char", "signed char", "long", "unsigned long", "bool"]
HELPERS = """
#pragma always_inline on
template <class T> static inline T PermValue(T x) { return x; }
template <class T> static inline T PermRead(const T &x) { return x; }
template <class T> static inline T &PermRef(T &x) { return x; }
template <class T> static inline volatile T &PermVolatile(T &x) { return (volatile T &)x; }
"""
# The helpers at the top of a result, also as an earlier version of this script wrote them.
OLD_HELPERS = re.compile(r"\A\s*#pragma always_inline on\n(?:template <class T> static inline [^\n]*Perm[^\n]*\n)+")


def tokens(text):
    return [m[1] for m in TOKEN.finditer(text) if m[1]]


def match(toks, i):
    """Index of the bracket that closes toks[i]."""
    depth = 0
    for j in range(i, len(toks)):
        if toks[j] in OPEN:
            depth += 1
        elif toks[j] in CLOSE:
            depth -= 1
            if not depth:
                return j
    raise ValueError("unbalanced")


def join(toks):
    return " ".join(toks)


# ---- statements ------------------------------------------------------------
# A statement is a list whose first item is its kind:
#   ["s", tokens]  ["b", statements]  ["lab", tokens]
#   ["if", cond, then, else or None]  ["while", cond, body]  ["do", body, cond]
#   ["for", init, cond, step, body]   ["switch", cond, body]

def parse_block(toks, i):
    out = []
    while toks[i] != "}":
        stmt, i = parse_statement(toks, i)
        out.append(stmt)
    return out, i + 1


def parse_statement(toks, i):
    t = toks[i]
    if t == "{":
        body, i = parse_block(toks, i + 1)
        return ["b", body], i
    if t in ("if", "while", "switch", "for"):
        end = match(toks, i + 1)
        head = toks[i + 2:end]
        if t == "for":
            parts, depth, cur = [], 0, []
            for x in head:
                depth += (x in OPEN) - (x in CLOSE)
                if x == ";" and not depth:
                    parts.append(cur)
                    cur = []
                else:
                    cur.append(x)
            parts.append(cur)
            body, i = parse_statement(toks, end + 1)
            return ["for", *parts, body], i
        body, i = parse_statement(toks, end + 1)
        if t == "if":
            other = None
            if i < len(toks) and toks[i] == "else":
                other, i = parse_statement(toks, i + 1)
            return ["if", head, body, other], i
        return [t, head, body], i
    if t == "do":
        body, i = parse_statement(toks, i + 1)
        end = match(toks, i + 1)
        return ["do", body, toks[i + 2:end]], end + 2
    if t in ("case", "default") or (IDENT.match(t) and toks[i + 1] == ":" and t not in KEYWORDS):
        j, depth = i, 0
        while toks[j] != ":" or depth:
            depth += (toks[j] in OPEN) + (toks[j] == "?") - (toks[j] in CLOSE)
            if toks[j] == ":" and depth:
                depth -= 1
            j += 1
        return ["lab", toks[i:j]], j + 1
    j, depth = i, 0
    while toks[j] != ";" or depth:
        depth += (toks[j] in OPEN) - (toks[j] in CLOSE)
        j += 1
    return ["s", toks[i:j]], j + 1


def show(stmt):
    k = stmt[0]
    if k == "s":
        return join(stmt[1]) + ";"
    if k == "b":
        return "{ " + " ".join(show(s) for s in stmt[1]) + " }"
    if k == "lab":
        return join(stmt[1]) + ":"
    if k == "if":
        then = show(stmt[2])
        if stmt[3] is not None and stmt[2][0] != "b":
            then = "{ " + then + " }"
        return f"if ({join(stmt[1])}) {then}" + (f" else {show(stmt[3])}" if stmt[3] is not None else "")
    if k in ("while", "switch"):
        return f"{k} ({join(stmt[1])}) {show(stmt[2])}"
    if k == "do":
        return f"do {show(stmt[1])} while ({join(stmt[2])});"
    return f"for ({join(stmt[1])}; {join(stmt[2])}; {join(stmt[3])}) {show(stmt[4])}"


def pretty(stmt, pad=0):
    """The same source with line breaks, for reading."""
    k, p = stmt[0], "  " * pad
    if k == "b":
        return p + "{\n" + "".join(pretty(s, pad + 1) for s in stmt[1]) + p + "}\n"
    if k in ("s", "lab"):
        return p + show(stmt) + "\n"
    if k == "if":
        return (p + f"if ({join(stmt[1])})\n" + pretty(stmt[2], pad + (stmt[2][0] != "b"))
                + (p + "else\n" + pretty(stmt[3], pad + (stmt[3][0] != "b")) if stmt[3] is not None else ""))
    if k in ("while", "switch"):
        return p + f"{k} ({join(stmt[1])})\n" + pretty(stmt[2], pad + (stmt[2][0] != "b"))
    if k == "do":
        return p + "do\n" + pretty(stmt[1], pad + (stmt[1][0] != "b")) + p + f"while ({join(stmt[2])});\n"
    return p + f"for ({join(stmt[1])}; {join(stmt[2])}; {join(stmt[3])})\n" + pretty(stmt[4], pad + (stmt[4][0] != "b"))


def copy(stmt):
    return [copy(x) if isinstance(x, list) else x for x in stmt]


def blocks(stmt, out=None):
    """Every statement list inside `stmt`."""
    out = [] if out is None else out
    if stmt[0] == "b":
        out.append(stmt[1])
        for s in stmt[1]:
            blocks(s, out)
    else:
        for x in stmt[1:]:
            if isinstance(x, list) and x and isinstance(x[0], str) and x[0] in ("s", "b", "if", "for", "while", "do", "switch", "lab") \
                    and (len(x) > 1 and (isinstance(x[1], list))):
                blocks(x, out)
    return out


def nodes(stmt, out=None):
    """Every statement with (parent list, index) for those that stand in a block."""
    out = [] if out is None else out
    for lst in blocks(stmt):
        for i, s in enumerate(lst):
            out.append((lst, i, s))
    return out


def expressions(stmt):
    """(holder list, index) of every token list in the statement tree."""
    out = []

    def walk(s):
        k = s[0]
        if k == "s":
            out.append((s, 1))
        elif k == "b":
            for x in s[1]:
                walk(x)
        elif k == "if":
            out.append((s, 1))
            walk(s[2])
            if s[3] is not None:
                walk(s[3])
        elif k in ("while", "switch"):
            out.append((s, 1))
            walk(s[2])
        elif k == "do":
            walk(s[1])
            out.append((s, 2))
        elif k == "for":
            out.extend([(s, 1), (s, 2), (s, 3)])
            walk(s[4])
    walk(stmt)
    return out


def declaration(toks):
    """(type tokens, name, initializer tokens or None) of a one-variable declaration."""
    i = 0
    if not toks or toks[0] in KEYWORDS - {"struct", "__typeof__"}:
        return None
    if toks[0] == "static" or toks[0] == "extern":
        return None
    if toks[0] == "__typeof__":
        i = match(toks, 1) + 1
    else:
        while i < len(toks) and toks[i] in BUILTIN | {"struct"}:
            i += 1
        builtin = any(t in BUILTIN - {"const", "volatile"} for t in toks[:i])
        if not builtin:
            if i >= len(toks) or not IDENT.match(toks[i]):
                return None
            i += 1
            while i + 1 < len(toks) and toks[i] == "::":
                i += 2
    while i < len(toks) and toks[i] in ("*", "&", "const", "volatile"):
        i += 1
    if i >= len(toks) or not IDENT.match(toks[i]) or toks[i] in KEYWORDS or i == 0:
        return None
    name = toks[i]
    if i + 1 == len(toks):
        return toks[:i], name, None
    if toks[i + 1] == "=":
        init = toks[i + 2:]
        depth = 0
        for t in init:
            depth += (t in OPEN) - (t in CLOSE)
            if t == "," and not depth:
                return None
        return toks[:i], name, init if init and init[0] != "{" else None
    return None


def split_declarators(stmt):
    """`int a, *b = x;` as one declaration each, in every block."""
    for lst in blocks(stmt):
        i = 0
        while i < len(lst):
            if lst[i][0] == "s" and "," in lst[i][1] and declaration(lst[i][1]) is None:
                toks, depth, parts, cur = lst[i][1], 0, [], []
                for t in toks:
                    depth += (t in OPEN) - (t in CLOSE)
                    if t == "," and not depth:
                        parts.append(cur)
                        cur = []
                    else:
                        cur.append(t)
                parts.append(cur)
                first = declaration(parts[0])
                if first and first[0][0] != "(":
                    base = list(first[0])
                    while base and base[-1] in ("*", "&"):
                        base.pop()
                    new = [["s", parts[0]]] + [["s", base + p] for p in parts[1:]]
                    if all(declaration(s[1]) for s in new):
                        lst[i:i + 1] = new
            i += 1


# ---- rewrites --------------------------------------------------------------

LOW = {"=", "?", ":", ",", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>="}
PRECEDENCE = {"||": 1, "&&": 2, "|": 3, "^": 4, "&": 5, "==": 6, "!=": 6, "<": 7, ">": 7, "<=": 7, ">=": 7,
              "<<": 8, ">>": 8, "+": 9, "-": 9, "*": 10, "/": 10, "%": 10}
FLIP = {"<": ">", ">": "<", "<=": ">=", ">=": "<=", "==": "==", "!=": "!="}


def binary_operators(toks, a, b):
    """[(index, operator)] of the loosest binary operators between a and b."""
    found, depth = [], 0
    for i in range(a, b):
        t = toks[i]
        if t in OPEN:
            depth += 1
        elif t in CLOSE:
            depth -= 1
        elif not depth:
            if t in LOW:
                return []
            if t in PRECEDENCE and i > a and (IDENT.match(toks[i - 1]) and toks[i - 1] not in KEYWORDS
                                              or toks[i - 1][0].isdigit() or toks[i - 1] in (")", "]")):
                if toks[i - 1] == ")" and t in ("*", "&", "-", "+"):
                    # `(T) *p` is a cast; a cast's parentheses hold only a type
                    j = i - 1
                    d = 0
                    while j >= a:
                        d += (toks[j] in CLOSE) - (toks[j] in OPEN)
                        if not d:
                            break
                        j -= 1
                    inner = toks[j + 1:i - 1]
                    if inner and inner[-1] == "*" or all(x in BUILTIN for x in inner):
                        continue
                found.append((i, t))
    if not found:
        return []
    low = min(PRECEDENCE[t] for _, t in found)
    return [(i, t) for i, t in found if PRECEDENCE[t] == low]


def spans(toks):
    """(start, end) of delimited pieces of an expression: call arguments,
    parenthesized groups, indexes, right-hand sides, whole calls."""
    out, stack = [], []
    for i, t in enumerate(toks):
        if t in OPEN:
            stack.append([i, i + 1])
        elif t in CLOSE:
            start, piece = stack.pop()
            if i > piece:
                out.append((piece, i))
            if piece != start + 1:
                pass
            if t == ")" and start and IDENT.match(toks[start - 1]) and toks[start - 1] not in KEYWORDS:
                out.append((start - 1, i + 1))
        elif t == "," and stack:
            if i > stack[-1][1]:
                out.append((stack[-1][1], i))
            stack[-1][1] = i + 1
        elif t in LOW - {",", "?", ":"} and not stack:
            out.append((i + 1, len(toks)))
    if toks and toks[0] == "return" and len(toks) > 1:
        out.append((1, len(toks)))
    # operands of the loosest operators of each piece
    for a, b in list(out) + [(0, len(toks))]:
        ops = binary_operators(toks, a, b)
        edges = [a] + [i for i, _ in ops] + [b]
        if ops:
            for k in range(len(edges) - 1):
                x = edges[k] + (k > 0)
                if edges[k + 1] > x:
                    out.append((x, edges[k + 1]))
            for k in range(2, len(edges) - 1):
                out.append((a, edges[k]))
    return [(a, b) for a, b in set(out) if b > a and toks[a] not in ("=",)]


def looks_like_type(piece):
    return not piece or piece[-1] in ("*", "&") or all(t in BUILTIN for t in piece)


class Every:
    """Stands in for random.Random and goes through all outcomes: each run of a
    rewrite follows self.path, and advance() turns to the next path."""
    FRACTIONS = (0.1, 0.45, 0.65, 0.95)

    def __init__(self):
        self.path, self.sizes, self.at = [], [], 0

    def start(self):
        self.at = 0

    def advance(self):
        del self.path[self.at:], self.sizes[self.at:]
        while self.path:
            self.path[-1] += 1
            if self.path[-1] < self.sizes[-1]:
                return True
            self.path.pop()
            self.sizes.pop()
        return False

    def one_of(self, n):
        if self.at == len(self.path):
            self.path.append(0)
            self.sizes.append(n)
        self.at += 1
        return self.path[self.at - 1]

    def choice(self, items):
        try:
            items = list(dict.fromkeys(items))
        except TypeError:
            items = list(items)
        return items[self.one_of(len(items))]

    def randrange(self, low, high=None):
        low, high = (0, low) if high is None else (low, high)
        if high <= low:
            raise ValueError("empty range")
        return low + self.one_of(high - low)

    def random(self):
        return self.FRACTIONS[self.one_of(len(self.FRACTIONS))]

    def sample(self, items, n):
        items, out = list(items), []
        if n == len(items) and n != 2:
            return items
        for _ in range(n):
            out.append(items.pop(self.one_of(len(items))))
        return out


class Rewriter:
    def __init__(self, rng, cpp, twins):
        self.rng, self.cpp, self.fresh, self.twins = rng, cpp, 0, twins
        weights = dict(move=16, split=8, merge=6, temp=12, inline=9, commute=9, flip=5, retype=8, swap_if=3,
                       loop=4, ternary=3, cast=5, compound=5, index=3, chain=3, unify=5, separate=3, group=4,
                       constant=3, hoist=6, order=8)
        if twins:
            weights.update(callee=18)
        if cpp:
            weights.update(value=4, read=6, ref=5, volatile=3, unwrap=3)
        self.kinds, self.weights = zip(*weights.items())

    def __call__(self, tree, steps):
        tree = copy(tree)
        done = []
        for _ in range(steps * 6):
            kind = self.rng.choices(self.kinds, self.weights)[0]
            try:
                changed = getattr(self, "do_" + kind)(tree)
            except (IndexError, ValueError):
                changed = False
            if changed:
                done.append(kind)
                if len(done) == steps:
                    break
        return tree, done

    def pick(self, items):
        items = list(items)
        return self.rng.choice(items) if items else None

    def every(self, tree, limit):
        """All single rewrites of a tree, at most `limit` of a kind."""
        chance, out, seen = self.rng, [], {show(tree)}
        for kind in self.kinds:
            found, self.rng = [], Every()
            for _ in range(limit * 4):
                self.rng.start()
                new = copy(tree)
                try:
                    changed = getattr(self, "do_" + kind)(new)
                except (IndexError, ValueError):
                    changed = False
                if changed:
                    text = show(new)
                    if text not in seen and len(text) < 60000:
                        seen.add(text)
                        found.append((new, kind))
                if not self.rng.advance():
                    break
            out += found if len(found) <= limit else chance.sample(found, limit)
        self.rng = chance
        return out

    def name(self, tree):
        text = show(tree)
        if isinstance(self.rng, Every):
            return next(f"v{n}" for n in range(1, 1000) if f"v{n}" not in text)
        while True:
            self.fresh = self.rng.randrange(1, 60)
            if f"v{self.fresh}" not in text:
                return f"v{self.fresh}"

    def expression(self, tree, minimum=1):
        items = [(h, i) for h, i in expressions(tree) if len(h[i]) >= minimum]
        return self.pick(items)

    # statement order
    def do_move(self, tree):
        lst = self.pick(b for b in blocks(tree) if len(b) > 1)
        if not lst:
            return False
        i = self.rng.randrange(len(lst))
        if lst[i][0] == "lab":
            return False
        reach = self.rng.choice((1, 1, 1, 2, 2, 3, 5, 9))
        j = max(0, min(len(lst) - 1, i + self.rng.choice((-reach, reach))))
        if i == j:
            return False
        lst.insert(j, lst.pop(i))
        return True

    # order of the declarations at the top of a block
    def do_order(self, tree):
        lst = self.pick(b for b in blocks(tree) if sum(s[0] == "s" and declaration(s[1]) is not None and "=" not in s[1] for s in b) > 1)
        if not lst:
            return False
        at = [i for i, s in enumerate(lst) if s[0] == "s" and declaration(s[1]) is not None and "=" not in s[1]]
        a, b = self.rng.sample(at, 2)
        if self.rng.random() < 0.5:
            lst[a], lst[b] = lst[b], lst[a]
        else:
            lst.insert(b, lst.pop(a))
        return True

    # `T x = e;` -> `T x; x = e;`, the declaration maybe further up
    def do_split(self, tree):
        found = [(l, i, declaration(s[1])) for l, i, s in nodes(tree) if s[0] == "s"]
        found = [(l, i, d) for l, i, d in found if d and d[2] is not None and "&" not in d[0] and d[0][0] != "const"]
        if not found:
            return False
        lst, i, (kind, name, init) = self.pick(found)
        lst[i] = ["s", [name, "="] + init]
        where = self.rng.random()
        if where < 0.45:
            tree[1].insert(self.rng.randrange(0, min(len(tree[1]), 8) + 1) if tree[1] is not lst else self.rng.randrange(0, i + 1),
                           ["s", kind + [name]])
        else:
            lst.insert(self.rng.randrange(0, i + 1), ["s", kind + [name]])
        return True

    # `T x; ... x = e;` -> `T x = e;`
    def do_merge(self, tree):
        found = [(l, i, declaration(s[1])) for l, i, s in nodes(tree) if s[0] == "s"]
        found = [(l, i, d) for l, i, d in found if d and d[2] is None and "=" not in l[i][1]]
        if not found:
            return False
        lst, i, (kind, name, _) = self.pick(found)
        for l, j, s in nodes(tree):
            if s[0] == "s" and s[1][:2] == [name, "="]:
                s[1][:0] = kind
                lst.pop(next(k for k, x in enumerate(lst) if x[1] == kind + [name]))
                return True
        for h, k in expressions(tree):
            if h[0] == "for" and k == 1 and h[1][:2] == [name, "="]:
                h[1][:0] = kind
                lst.pop(next(k for k, x in enumerate(lst) if x[1] == kind + [name]))
                return True
        return False

    # the declaration of a variable without a value moves to the function's top or into the block that uses it
    def do_hoist(self, tree):
        found = [(l, i, s) for l, i, s in nodes(tree) if s[0] == "s" and declaration(s[1]) and "=" not in s[1]]
        if not found:
            return False
        lst, i, s = self.pick(found)
        name = s[1][-1]
        if lst is not tree[1] and self.rng.random() < 0.5:
            tree[1].insert(self.rng.randrange(0, min(len(tree[1]), 10) + 1), lst.pop(i))
            return True
        users = [b for b in blocks(tree) if b is not lst and any(name in tokens(show(x)) for x in b)]
        target = self.pick(users)
        if target is None:
            return False
        lst.pop(i)
        target.insert(0, s)
        return True

    def statement_of(self, tree, holder):
        for l, i, s in nodes(tree):
            if s is holder:
                return l, i
        return None

    # a piece of an expression gets a variable of its own
    def do_temp(self, tree):
        spot = self.expression(tree, 2)
        if not spot:
            return False
        holder, k = spot
        toks = holder[k]
        place = self.statement_of(tree, holder)
        if place is None or holder[0] in ("while", "for", "do") and not (holder[0] == "for" and k == 1):
            return False
        d = declaration(toks) if holder[0] == "s" else None
        low = len(toks) - len(d[2]) if d and d[2] is not None else 0
        choice = self.pick((a, b) for a, b in spans(toks) if a >= low and not looks_like_type(toks[a:b])
                           and (b - a > 1 or toks[a][0].isdigit()) and not (a == low and b == len(toks) and d))
        if not choice:
            return False
        a, b = choice
        piece = toks[a:b]
        name = self.name(tree)
        if piece[0][0].isdigit() and len(piece) == 1:
            kind = [self.rng.choice(("int", "int", "unsigned"))]
        elif self.rng.random() < 0.25:
            kind = self.rng.choice(INTEGERS[:5]).split()
        else:
            kind = ["__typeof__", "("] + piece + [")"]
        everywhere = self.rng.random() < 0.4
        if everywhere:
            text = piece
            for h, x in expressions(tree):
                t = h[x]
                i = 0
                while i <= len(t) - len(text):
                    if t[i:i + len(text)] == text and not (h is holder and i == a):
                        t[i:i + len(text)] = [name]
                    i += 1
        toks = holder[k]
        if toks[a:b] == piece:
            toks[a:b] = [name]
        lst, i = place
        back = self.rng.choice((0, 0, 0, 1, 2)) if not everywhere else self.rng.choice((0, 1, 3))
        lst.insert(max(0, i - back), ["s", kind + [name, "="] + piece])
        return True

    # a variable gives way to its value
    def do_inline(self, tree):
        found = [(l, i, declaration(s[1])) for l, i, s in nodes(tree) if s[0] == "s"]
        found = [(l, i, d) for l, i, d in found if d and d[2]]
        plain = [(l, i, (None, s[1][0], s[1][2:])) for l, i, s in nodes(tree)
                 if s[0] == "s" and len(s[1]) > 2 and s[1][1] == "=" and IDENT.match(s[1][0])]
        choice = self.pick(found * 2 + plain)
        if not choice:
            return False
        lst, i, (kind, name, init) = choice
        value = ["("] + init + [")"] if len(init) > 1 else init
        mine = lst[i]
        uses = [(h, k, p) for h, k in expressions(tree) if h is not mine for p, t in enumerate(h[k])
                if t == name and (p == 0 or h[k][p - 1] not in (".", "->"))]
        if not uses:
            return False
        if self.rng.random() < 0.3:
            uses = [self.pick(uses)]
        for h, k, p in sorted(uses, key=lambda u: -u[2]):
            h[k][p:p + 1] = value
        if len(uses) > 0 and kind is not None and not any(name in h[k] for h, k in expressions(tree) if h is not mine):
            lst.remove(mine)
        elif kind is None and self.rng.random() < 0.7:
            lst.remove(mine)
        return True

    def operator_spot(self, tree, wanted):
        out = []
        for h, k in expressions(tree):
            toks = h[k]
            for a, b in spans(toks) + [(0, len(toks))]:
                ops = [o for o in binary_operators(toks, a, b) if o[1] in wanted]
                if ops:
                    out.append((toks, a, b, ops))
        return self.pick(out)

    def do_commute(self, tree):
        spot = self.operator_spot(tree, {"+", "*", "&", "|", "^", "==", "!=", "&&", "||"})
        if not spot:
            return False
        toks, a, b, ops = spot
        i, op = self.pick(ops)
        # the operand right of i ends at the next operator of the level
        end = min([j for j, _ in binary_operators(toks, a, b) if j > i] + [b])
        toks[a:end] = toks[i + 1:end] + [op] + toks[a:i]
        return True

    def do_group(self, tree):
        spot = self.operator_spot(tree, {"+", "-", "*", "|", "&"})
        if not spot:
            return False
        toks, a, b, ops = spot
        if len(ops) > 1:
            i, _ = ops[self.rng.randrange(0, len(ops) - 1)]
            if toks[i] == "-":
                return False
            end = ops[[j for j, _ in ops].index(i) + 2][0] if [j for j, _ in ops].index(i) + 2 < len(ops) else b
            toks[end:end] = [")"]
            toks[i + 1:i + 1] = ["("]
            return True
        # drop one pair of parentheses around an operand
        for i in range(a, b):
            if toks[i] == "(" and (i == a or toks[i - 1] in PRECEDENCE):
                j = match(toks, i)
                if not looks_like_type(toks[i + 1:j]):
                    del toks[j]
                    del toks[i]
                    return True
        return False

    def do_flip(self, tree):
        spot = self.operator_spot(tree, set(FLIP))
        if not spot:
            return False
        toks, a, b, ops = spot
        i, op = ops[0]
        if len(ops) != 1:
            return False
        right = toks[i + 1:b]
        style = self.rng.random()
        if style < 0.5 and len(right) == 1 and right[0].isdigit():
            n = int(right[0])
            new = {"<": ("<=", n - 1), "<=": ("<", n + 1), ">": (">=", n + 1), ">=": (">", n - 1),
                   "==": ("==", n), "!=": ("!=", n)}[op]
            if new[0] == op:
                return False
            toks[i:b] = [new[0], str(new[1])] if new[1] >= 0 else ["<" if op == "<" else op, right[0]]
            return True
        toks[a:b] = right + [FLIP[op]] + toks[a:i]
        return True

    def do_retype(self, tree):
        found = [(s, declaration(s[1])) for _, _, s in nodes(tree) if s[0] == "s"]
        found += [(h, declaration(h[1])) for h, k in expressions(tree) if h[0] == "for" and k == 1]
        found = [(s, d) for s, d in found if d and all(t in BUILTIN or t[:1] in "us" and t[1:].isdigit() for t in d[0])]
        if not found:
            return False
        s, d = self.pick(found)
        new = self.rng.choice(INTEGERS).split()
        if new == d[0]:
            return False
        s[1][:len(d[0])] = new
        return True

    def do_swap_if(self, tree):
        found = [s for _, _, s in nodes(tree) if s[0] == "if"]
        s = self.pick(found)
        if not s:
            return False
        if s[3] is not None:
            s[2], s[3] = s[3], s[2]
        elif self.rng.random() < 0.5:
            # if (a && b) x  ->  if (a) if (b) x
            ops = binary_operators(s[1], 0, len(s[1]))
            if ops and ops[0][1] == "&&":
                i = ops[0][0]
                s[1:] = [s[1][:i], ["if", s[1][i + 1:], s[2], None], None]
                return True
            return False
        else:
            s[2], s[3] = ["b", []], s[2]
        s[1] = ["!", "("] + s[1] + [")"] if s[1][:2] != ["!", "("] or match(s[1], 1) != len(s[1]) - 1 else s[1][2:-1]
        return True

    def do_loop(self, tree):
        found = [(l, i, s) for l, i, s in nodes(tree) if s[0] in ("for", "while", "do")]
        if not found:
            return False
        lst, i, s = self.pick(found)
        if s[0] == "for":
            style = self.rng.random()
            if style < 0.35 and s[1]:
                lst.insert(i, ["s", s[1]])
                s[1] = []
            elif style < 0.75 and s[2]:
                body = s[4][1] if s[4][0] == "b" else [s[4]]
                new = ["do", ["b", body + ([["s", s[3]]] if s[3] else [])], s[2]]
                lst[i:i + 1] = ([["s", s[1]]] if s[1] else []) + [new]
            else:
                body = s[4][1] if s[4][0] == "b" else [s[4]]
                new = ["while", s[2] or ["1"], ["b", body + ([["s", s[3]]] if s[3] else [])]]
                lst[i:i + 1] = ([["s", s[1]]] if s[1] else []) + [new]
        elif s[0] == "while":
            body = s[2][1] if s[2][0] == "b" else [s[2]]
            if self.rng.random() < 0.5:
                lst[i] = ["do", ["b", body], s[1]]
            elif body and body[-1][0] == "s":
                lst[i] = ["for", [], s[1], body[-1][1], ["b", body[:-1]]]
            else:
                return False
        else:
            body = s[1][1] if s[1][0] == "b" else [s[1]]
            if self.rng.random() < 0.5 and body and body[-1][0] == "s":
                lst[i] = ["for", [], s[2], body[-1][1], ["b", body[:-1]]]
            else:
                lst[i] = ["while", s[2], ["b", body]]
        return True

    def do_ternary(self, tree):
        found = []
        for l, i, s in nodes(tree):
            if s[0] == "if" and s[3] is not None:
                a, b = (x[1][0] if x[0] == "b" and len(x[1]) == 1 else x for x in (s[2], s[3]))
                if a[0] == b[0] == "s" and "=" in a[1] and "=" in b[1] and a[1][:a[1].index("=")] == b[1][:b[1].index("=")]:
                    found.append((l, i, s, a, b))
            if s[0] == "s" and "?" in s[1] and "=" in s[1] and declaration(s[1]) is None and s[1].index("=") < s[1].index("?"):
                found.append((l, i, s, None, None))
        if not found:
            return False
        l, i, s, a, b = self.pick(found)
        if a is not None:
            e = a[1].index("=")
            l[i] = ["s", a[1][:e + 1] + ["("] + s[1] + [")", "?", "("] + a[1][e + 1:] + [")", ":", "("] + b[1][e + 1:] + [")"]]
            return True
        toks = s[1]
        e, q = toks.index("="), toks.index("?")
        depth, c = 0, None
        for j in range(q + 1, len(toks)):
            depth += (toks[j] in OPEN) - (toks[j] in CLOSE)
            if toks[j] == ":" and not depth:
                c = j
                break
        if c is None:
            return False
        left = toks[:e + 1]
        l[i] = ["if", toks[e + 1:q], ["s", left + toks[q + 1:c]], ["s", left + toks[c + 1:]]]
        return True

    def wrap(self, tree, before, after, minimum=1):
        spot = self.expression(tree, minimum)
        if not spot:
            return False
        holder, k = spot
        toks = holder[k]
        d = declaration(toks) if holder[0] == "s" or holder[0] == "for" and k == 1 else None
        low = len(toks) - len(d[2]) if d and d[2] is not None else 0
        if d and d[2] is None:
            return False
        choice = self.pick((a, b) for a, b in spans(toks) if a >= low and not looks_like_type(toks[a:b]))
        if not choice:
            return False
        a, b = choice
        toks[a:b] = before + toks[a:b] + after
        return True

    def do_cast(self, tree):
        if self.rng.random() < 0.4:
            # drop a cast to an integer type
            found = []
            for h, k in expressions(tree):
                toks = h[k]
                for i, t in enumerate(toks):
                    if t == "(" and (i == 0 or not IDENT.match(toks[i - 1]) or toks[i - 1] in ("return",)):
                        j = match(toks, i)
                        inner = toks[i + 1:j]
                        if inner and all(x in BUILTIN or x[:1] in "us" and x[1:].isdigit() for x in inner) and j + 1 < len(toks):
                            found.append((toks, i, j))
            if found:
                toks, i, j = self.pick(found)
                del toks[i:j + 1]
                return True
        kind = self.rng.choice(INTEGERS).split()
        return self.wrap(tree, ["("] + kind + [")", "("], [")"])

    def do_value(self, tree):
        return self.wrap(tree, ["PermValue", "("], [")"])

    def do_read(self, tree):
        return self.wrap(tree, ["PermRead", "("], [")"])

    def do_ref(self, tree):
        return self.wrap(tree, ["PermRef", "("], [")"])

    def do_volatile(self, tree):
        return self.wrap(tree, ["PermVolatile", "("], [")"])

    # takes a helper of the other rewrites (or of a former run) out again
    def do_unwrap(self, tree):
        found = [(h[k], i) for h, k in expressions(tree) for i, t in enumerate(h[k])
                 if t in ("PermValue", "PermRead", "PermRef", "PermVolatile")]
        if not found:
            return False
        toks, i = self.pick(found)
        j = match(toks, i + 1)
        toks[i:j + 1] = ["("] + toks[i + 2:j] + [")"]
        return True

    def do_compound(self, tree):
        found = []
        for h, k in expressions(tree):
            toks = h[k]
            if declaration(toks) is not None:
                continue
            for i, t in enumerate(toks):
                if t in ("+=", "-=", "|=", "&=", "*=", "<<=", ">>=", "^="):
                    found.append((toks, i, "expand"))
                elif t == "=" and i and toks[i + 1:i + 1 + i] == toks[:i] and len(toks) > 2 * i + 1 \
                        and toks[2 * i + 1] in ("+", "-", "|", "&", "*", "<<", ">>", "^"):
                    found.append((toks, i, "contract"))
                elif t in ("++", "--") and len(toks) > 1:
                    found.append((toks, i, "step"))
        if not found:
            return False
        toks, i, kind = self.pick(found)
        if kind == "expand":
            toks[i:] = ["="] + toks[:i] + [toks[i][:-1], "("] + toks[i + 1:] + [")"]
        elif kind == "contract":
            toks[i:] = [toks[2 * i + 1] + "="] + toks[2 * i + 2:]
        else:
            if i == 0:
                toks[:] = toks[1:] + [toks[0][0] + "=", "1"]
            elif i == len(toks) - 1:
                toks[:] = toks[:-1] + ["+=" if toks[-1] == "++" else "-=", "1"]
            else:
                return False
        return True

    def do_index(self, tree):
        found = []
        for h, k in expressions(tree):
            toks = h[k]
            for i, t in enumerate(toks):
                if t == "[" and i and (IDENT.match(toks[i - 1]) or toks[i - 1] in (")", "]")):
                    j = i - 1
                    while j > 0 and (toks[j - 1] in (".", "->") or toks[j] in (".", "->")):
                        j -= 1
                    if toks[j] not in (")", "]") and declaration(toks) is None:
                        found.append((toks, j, i, match(toks, i)))
        if not found:
            return False
        toks, a, i, b = self.pick(found)
        base, index = toks[a:i], toks[i + 1:b]
        if a and toks[a - 1] == "&" and (a == 1 or toks[a - 2] in OPEN or toks[a - 2] in (",", "=", "return")) \
                and (b + 1 == len(toks) or toks[b + 1] in CLOSE or toks[b + 1] == ","):
            toks[a - 1:b + 1] = base + ["+", "("] + index + [")"]
        else:
            toks[a:b + 1] = ["(", "*", "("] + base + ["+", "("] + index + [")", ")", ")"]
        return True

    def do_chain(self, tree):
        for lst in self.rng.sample(blocks(tree), len(blocks(tree))):
            pairs = []
            for i in range(len(lst) - 1):
                a, b = lst[i], lst[i + 1]
                if a[0] == b[0] == "s" and a[1].count("=") == 1 and b[1].count("=") == 1 \
                        and a[1][a[1].index("="):] == b[1][b[1].index("="):] and declaration(a[1]) is None and declaration(b[1]) is None:
                    pairs.append((i, "join"))
            for i, s in enumerate(lst):
                if s[0] == "s" and s[1].count("=") == 2 and declaration(s[1]) is None:
                    pairs.append((i, "part"))
            if pairs:
                i, kind = self.pick(pairs)
                if kind == "join":
                    a, b = lst[i][1], lst[i + 1][1]
                    first, second = (a, b) if self.rng.random() < 0.5 else (b, a)
                    lst[i:i + 2] = [["s", first[:first.index("=") + 1] + second]]
                else:
                    toks = lst[i][1]
                    e = toks.index("=")
                    rest = toks[e + 1:]
                    value = rest[rest.index("=") + 1:]
                    lst[i:i + 1] = [["s", rest], ["s", toks[:e + 1] + value]] if self.rng.random() < 0.5 \
                        else [["s", toks[:e + 1] + value], ["s", rest]]
                return True
        return False

    def locals(self, tree):
        out = {}
        for l, i, s in nodes(tree):
            if s[0] == "s":
                d = declaration(s[1])
                if d:
                    out[d[1]] = (l, s, d)
        return out

    # two variables become one
    def do_unify(self, tree):
        known = self.locals(tree)
        if len(known) < 2:
            return False
        a, b = self.rng.sample(sorted(known), 2)
        l, s, d = known[b]
        if d[2] is None:
            l.pop(next(i for i, x in enumerate(l) if x is s))
        else:
            s[1] = [b, "="] + d[2]
        for h, k in expressions(tree):
            h[k] = [a if t == b and (p == 0 or h[k][p - 1] not in (".", "->")) else t for p, t in enumerate(h[k])]
        # its declaration has to come before both
        la, sa, da = known[a]
        i = next(i for i, x in enumerate(la) if x is sa)
        if da[2] is None:
            tree[1].insert(0, la.pop(i))
        else:
            la[i] = ["s", [a, "="] + da[2]]
            tree[1].insert(0, ["s", da[0] + [a]])
        return True

    # one assignment of a variable gets a variable of its own
    def do_separate(self, tree):
        known = self.locals(tree)
        spots = [(l, i, s) for l, i, s in nodes(tree) if s[0] == "s" and len(s[1]) > 2 and s[1][1] == "=" and s[1][0] in known]
        if not spots:
            return False
        l, i, s = self.pick(spots)
        old, new = s[1][0], self.name(tree)
        s[1][0] = new
        for later in l[i + 1:]:
            for h, k in expressions(later):
                h[k] = [new if t == old and (p == 0 or h[k][p - 1] not in (".", "->")) else t for p, t in enumerate(h[k])]
        l.insert(i, ["s", known[old][2][0] + [new]])
        return True

    # a constant used several times becomes a variable
    def do_constant(self, tree):
        numbers = [t for h, k in expressions(tree) for t in h[k] if t[0].isdigit()]
        n = self.pick(numbers)
        if n is None:
            return False
        name = self.name(tree)
        for h, k in expressions(tree):
            if self.rng.random() < 0.8:
                h[k] = [name if t == n else t for t in h[k]]
        tree[1].insert(self.rng.randrange(0, min(len(tree[1]), 6) + 1), ["s", ["int", name, "=", n]])
        return True


    # declare a called function another way (a twin: see Problem.add_twins)
    def do_callee(self, tree):
        names = {t for h, k in expressions(tree) for t in h[k] if t in self.twins}
        name = self.pick(sorted(names))
        if name is None:
            return False
        other = self.pick(t for t in self.twins[name] if t != name)
        if other is None:
            return False
        for h, k in expressions(tree):
            h[k] = [other if t == name else t for t in h[k]]
        return True


# ---- callees ---------------------------------------------------------------

DECLARATION = re.compile(
    r"""(?:(?<=[;{}])|^)(\s*(?:extern\s+(?:"C"\s+)?)?)((?:const\s+)?(?:unsigned\s+|signed\s+)?\w+)"""
    r"""((?:\s*\**\s*\w+\s*\((?:[^(){};]|\([^()]*\))*\)\s*,)*\s*\**\s*\w+\s*\((?:[^(){};]|\([^()]*\))*\)\s*);""", re.M)
CALLEE = re.compile(r"\s*(\**)\s*(target_[0-9a-f]{8})\s*\((.*)\)\s*$", re.S)
NARROW = {"unsigned char", "signed char", "char", "bool", "short", "unsigned short"}


def commas(text):
    out, depth, start = [], 0, 0
    for i, c in enumerate(text):
        depth += (c == "(") - (c == ")")
        if c == "," and not depth:
            out.append(text[start:i])
            start = i + 1
    return out + [text[start:]]


def parameter_types(address, cache={}):
    """The narrow integer parameters of a matched function: {index: type}."""
    if not cache:
        cache[None] = {}
        with (ROOT / "data/link_names.tsv").open(encoding="utf-8") as table:
            for line in table:
                source, name, link = line.rstrip("\n").split("\t")[:3]
                m = re.search(r"_([0-9a-f]{8})_usa", link)
                if m and source.startswith("src/usa/") and "_nonmatching" not in source:
                    cache[None].setdefault(int(m[1], 16), []).append((source, name))
    if address in cache:
        return cache[address]
    result = {}
    words = {"u8": "unsigned char", "s8": "signed char", "u16": "unsigned short", "s16": "short", "bool": "bool"}
    for source, name in cache[None].get(address, []):
        text = (ROOT / source).read_text(encoding="utf-8", errors="replace")
        m = re.search(rf"\b{re.escape(name)}\s*\(((?:[^(){{}};]|\([^()]*\))*)\)\s*{{", text)
        if not m:
            continue
        for i, piece in enumerate(commas(m[1])):
            if "*" in piece or "[" in piece or "&" in piece:
                continue
            kind = " ".join(re.sub(r"\w+\s*$", "", piece).split()).replace("const ", "")
            kind = words.get(kind, kind)
            if kind in NARROW:
                result[i] = kind
        break
    cache[address] = result
    return result


# ---- comparison ------------------------------------------------------------

def normalize(words, literals, calls):
    """Instructions as comparable items: literal loads by the value loaded,
    branches without their distance, calls by target; the literals themselves
    are left out. Returns [(item, word)]."""
    pool, out = set(), []
    for i, w in enumerate(words):
        if w & 0x0f7f0000 == 0x051f0000:
            at = i + 2 + ((w & 0xfff) >> 2) * (1 if w & 0x00800000 else -1)
            pool.add(at)
    for i, w in enumerate(words):
        if i in pool:
            continue
        if w & 0x0f7f0000 == 0x051f0000:
            at = i + 2 + ((w & 0xfff) >> 2) * (1 if w & 0x00800000 else -1)
            value = literals.get(at, words[at] if at < len(words) else None)
            out.append((("L", w >> 28, w >> 12 & 15, value), w & 0xfffff000))
        elif w & 0x0e000000 == 0x0a000000 and w >> 28 != 15:
            if w & 0x01000000:
                out.append((("C", w >> 28, calls.get(i)), w & 0xff000000))
            else:
                out.append((("B", w >> 28), w & 0xff000000))
        elif w >> 25 == 0x7d:
            out.append((("X", calls.get(i)), 0xfa000000))
        else:
            out.append((w, w))
    return out


def fields(a, b):
    """How many operand fields two words of the same shape differ in (None: another shape)."""
    if (a ^ b) & 0xfff00000:
        return None if (a ^ b) & 0x0ff00000 else 1
    return sum(bool((a ^ b) >> s & 15) for s in (16, 12)) + (1 if (a ^ b) & 0xfff else 0)


def score(want, have):
    if want == have:
        return 0
    n, m = len(want), len(have)
    p = 0
    while p < min(n, m) and want[p][0] == have[p][0]:
        p += 1
    q = 0
    while q < min(n, m) - p and want[n - 1 - q][0] == have[m - 1 - q][0]:
        q += 1
    a, b = want[p:n - q], have[p:m - q]
    if len(a) * len(b) > 1200 * 1200:
        return 10 * abs(n - m) + 4 * len(a)
    total, lost, gained = 0, [], []
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, [x[0] for x in a], [x[0] for x in b], autojunk=False).get_opcodes():
        if tag == "equal":
            continue
        if tag == "replace" and i2 - i1 == j2 - j1:
            for x, y in zip(a[i1:i2], b[j1:j2]):
                if x[0] != y[0]:
                    d = fields(x[1], y[1])
                    if d is None:
                        lost.append(x[0])
                        gained.append(y[0])
                    else:
                        total += max(d, 1)
            continue
        lost.extend(x[0] for x in a[i1:i2])
        gained.extend(x[0] for x in b[j1:j2])
    for x in list(lost):
        if x in gained:
            gained.remove(x)
            lost.remove(x)
            total += 2              # the instruction is there, in another place
    pairs = min(len(lost), len(gained))
    return max(1, total + 4 * pairs + 5 * (len(lost) + len(gained) - 2 * pairs))


class Elf:
    """The functions of a CodeWarrior object: {name: [(item, word)]}."""

    def __init__(self, data):
        shoff, = struct.unpack_from("<I", data, 32)
        shnum, strndx = struct.unpack_from("<HH", data, 48)
        heads = [struct.unpack_from("<10I", data, shoff + 40 * i) for i in range(shnum)]
        symtab = next(h for h in heads if h[1] == 2)
        strings = heads[symtab[6]]
        raw = data[strings[4]:strings[4] + strings[5]]
        symbols = []
        for o in range(symtab[4], symtab[4] + symtab[5], 16):
            name, value, size, info, _, index = struct.unpack_from("<IIIBBH", data, o)
            symbols.append((name, value, size, info & 15, index))
        text = lambda n: raw[n:raw.index(b"\0", n)].decode("latin-1")
        relocs = {h[7]: h for h in heads if h[1] == 4}
        self.functions = {}
        for name, value, size, kind, index in symbols:
            if kind != 2 or not size or index >= shnum:
                continue
            label = text(name)
            if label.startswith("$"):
                continue
            head = heads[index]
            words = struct.unpack_from(f"<{size // 4}I", data, head[4] + value)
            literals, calls = {}, {}
            if index in relocs:
                r = relocs[index]
                for o in range(r[4], r[4] + r[5], 12):
                    at, info, addend = struct.unpack_from("<IIi", data, o)
                    if value <= at < value + size:
                        target = text(symbols[info >> 8][0])
                        m = re.match(r"target_([0-9a-f]{8})", target)
                        if info & 255 == 1:
                            calls[(at - value) >> 2] = int(m[1], 16) & ~1 if m else target
                        else:
                            literals[(at - value) >> 2] = (int(m[1], 16) + addend) & 0xffffffff if m else target
            self.functions[label] = normalize(words, literals, calls)


# ---- search ----------------------------------------------------------------

class Problem:
    def __init__(self, module, address, source=None, resume=False):
        self.module, self.address = module, address
        size = next(s for m in modules("usa") if m.name == module for _, _, s, a in m.symbols if a == address)
        self.size = size
        self.source = Path(source) if source else find_draft(module, address)
        path = build_copy(self.source)
        self.name, self.cpp = path.name, path.suffix == ".cpp"
        self.folder = OUT / f"{module}_{address:08x}"
        self.folder.mkdir(parents=True, exist_ok=True)
        earlier = self.folder / ("best" + path.suffix)
        if resume and earlier.exists():
            path = self.folder / ("resume" + path.suffix)
            path.write_text(OLD_HELPERS.sub("", earlier.read_text(encoding="latin-1"), count=1), encoding="latin-1")
        self.flags = ["-proc", "arm946e", "-lang", "c++" if self.cpp else "c99", "-enum", "int", "-interworking",
                      mw_optimization(self.name), "-i", str(ROOT / "include")]
        if "_typed_" in self.name:
            self.flags += ["-gccext,on", "-char", "signed", "-inline", "on,noauto"]
        self.flags += backend_flags(self.name)
        self.compiler = str(CW / mw_version(self.name) / "mwccarm.exe")
        self.env = dict(os.environ, LM_LICENSE_FILE=str(CW / "license.dat"))
        run = subprocess.run([self.compiler, *self.flags, "-ppopt", "noline,nopragma,nocomment".replace("nopragma", "pragma"),
                              "-E", str(path)], env=self.env, capture_output=True, text=True, encoding="latin-1")
        text = run.stdout
        key = f"{module}_{address:08x}_usa"
        found = [m for m in re.finditer(rf"\b({key}\w*)\s*\(", text)]
        self.function = None
        for m in found:
            end = m.end() - 1
            depth = 0
            for j in range(end, len(text)):
                depth += (text[j] == "(") - (text[j] == ")")
                if not depth:
                    break
            k = j + 1
            while k < len(text) and text[k].isspace():
                k += 1
            if k < len(text) and text[k] == "{":
                self.function = m[1]
                head = max(text.rfind(c, 0, m.start()) for c in ";}#")
                if head >= 0 and text[head] == "#":
                    head = text.index("\n", head)
                self.header = " ".join(text[head + 1:k].split())
                depth = 0
                toks = tokens(text[k:])
                stop = match(toks, 0)
                self.tree = ["b", parse_block(toks, 1)[0]]
                # what follows the function
                rest, count = k, 0
                for t in TOKEN.finditer(text, k):
                    if t[1]:
                        count += 1
                        if count == stop + 1:
                            rest = t.end()
                            break
                self.prelude, self.tail = text[:head + 1], text[rest:]
                break
        if self.function is None:
            raise ValueError("function not found in the preprocessed source")
        if self.cpp and "extern" not in self.header and self.prelude.count("{") > self.prelude.count("}"):
            pass            # inside an extern "C" block that `tail` closes
        self.add_twins()
        raw = differential.image_bytes(module, address, size)
        words = struct.unpack(f"<{size // 4}I", raw)
        calls = {}
        for i, w in enumerate(words):
            if w & 0x0e000000 == 0x0a000000:
                off = (w & 0xffffff ^ 0x800000) - 0x800000
                calls[i] = (address + 4 * i + 8 + 4 * off + (2 if w >> 24 == 0xfb else 0)) & 0xffffffff
        self.want = normalize(words, {}, calls)

    def add_twins(self):
        """Declare each callee again as target_<address>__<n>, one twin for
        every other result and parameter type; the comparison reads only the
        address. self.twins: name -> all the names of that callee."""
        body = set(tokens(show(self.tree)))
        self.twins, self.twin_text, self.declared, self.twin_lines = {}, {}, {}, ""
        lines = []
        for m in DECLARATION.finditer(self.prelude):
            if m[2] in ("return", "else", "typedef"):
                continue
            for piece in commas(m[3]):
                d = CALLEE.match(piece)
                if not d or d[2] in self.twins or d[2] not in body:
                    continue
                name, base = d[2], m[2] + d[1]
                results = ["void", "int"] if base == "void" or not d[1] and m[2] in BUILTIN | {"u32", "s32", "BOOL"} else [base]
                if base not in results:
                    results.insert(0, base)
                forms = [d[3]]
                real = parameter_types(int(name[7:], 16))
                pieces = commas(d[3])
                if real and d[3].strip() not in ("", "...", "void") and max(real) < len(pieces):
                    forms.append(", ".join(real.get(i, p.strip()) for i, p in enumerate(pieces)))
                names = [name]
                for form in forms:
                    for result in results:
                        if result == base and form is d[3]:
                            continue
                        twin = f"{name}__{len(names)}"
                        names.append(twin)
                        lines.append(f"{result} {twin}({form});")
                        self.twin_text[twin] = f"{result} {name}({form})"
                self.declared[name] = (m[0], m[1], m[2], m[3])
                for n in names:
                    self.twins[n] = names
        if lines:
            inner = " ".join(lines)
            self.twin_lines = f'extern "C" {{ {inner} }}\n' if self.cpp else inner + "\n"

    def finished(self, tree):
        """The prelude and the tree with the twins put back in their places."""
        prelude, tree = self.prelude, copy(tree)
        used = {t for h, k in expressions(tree) for t in h[k] if t in self.twin_text}
        for twin in sorted(used):
            name = twin.split("__")[0]
            whole = next(m for m in DECLARATION.finditer(prelude)
                         if any((d := CALLEE.match(p)) and d[2] == name for p in commas(m[3])))
            rest = [p.strip() for p in commas(whole[3]) if CALLEE.match(p) is None or CALLEE.match(p)[2] != name]
            new = "".join(f"{whole[1]}{whole[2]} {', '.join(rest)};" if rest else "") + f"{whole[1]}{self.twin_text[twin]};"
            prelude = prelude[:whole.start()] + new + prelude[whole.end():]
            for h, k in expressions(tree):
                h[k] = [name if t == twin else t for t in h[k]]
        return prelude, tree

    def text(self, tree, name=None):
        header = re.sub(rf"\b{self.function}\b", name or self.function, self.header)
        return header + " " + re.sub(rf"\b{self.function}\b", name or self.function, show(tree))

    def compile(self, trees):
        """[normalized code or None] for each tree."""
        # Helpers are templates, so they can't stand inside an extern "C" block.
        start = (HELPERS if self.cpp else "") + self.prelude.rstrip("\n") + "\n" + self.twin_lines
        first = start.count("\n") + 1
        alive = list(range(len(trees)))
        texts = [self.text(t, f"PERM{i}_").replace("\n", " ") for i, t in enumerate(trees)]
        # Its own files per process and thread, so callers can compile batches side by side.
        batch = f"batch{os.getpid()}_{threading.get_ident()}"
        path, obj = self.folder / f"{batch}.{'cpp' if self.cpp else 'c'}", self.folder / f"{batch}.o"
        result = [None] * len(trees)
        for _ in range(6):
            if not alive:
                return result
            path.write_text(start + "\n".join(texts[i] for i in alive) + "\n" + self.tail, encoding="latin-1", errors="replace")
            obj.unlink(missing_ok=True)
            try:
                run = subprocess.run([self.compiler, *self.flags, "-w", "off", "-msgstyle", "gcc", "-c", str(path), "-o", str(obj)],
                                     env=self.env, capture_output=True, text=True, encoding="latin-1", timeout=60)
            except subprocess.TimeoutExpired:
                return result
            if run.returncode == 0 and obj.exists():
                functions = Elf(obj.read_bytes()).functions
                for i in alive:
                    result[i] = functions.get(f"PERM{i}_")
                return result
            bad = {int(n) - first for n in re.findall(r"batch\d+_\d+\.cp*:(\d+):", run.stdout + run.stderr)}
            keep = [x for k, x in enumerate(alive) if k not in bad]
            if len(keep) == len(alive):
                if len(alive) == 1:
                    return result
                # no usable message: halve
                half = len(alive) // 2
                left = self.compile([trees[i] for i in alive[:half]])
                right = self.compile([trees[i] for i in alive[half:]])
                for i, r in zip(alive, left + right):
                    result[i] = r
                return result
            alive = keep
        return result


def find_draft(module, address):
    import csv
    for r in csv.DictReader((ROOT / "data/sources.tsv").open(encoding="utf-8"), delimiter="\t"):
        if "_nonmatching" in r["source"] and not r["source"].endswith(".py") and f"{module}_{address:08x}_usa" in r["build_name"]:
            return ROOT / r["source"]
    raise ValueError("no draft")


LOCAL_TYPES = ["int", "bool", "unsigned char", "short", "unsigned short", "long", "unsigned int", "unsigned long", "signed char"]


def integer_locals(tree):
    """[(declaring tokens, declaration)] of the locals of integer types."""
    found = [(s[1], declaration(s[1])) for _, _, s in nodes(tree) if s[0] == "s"]
    found += [(h[1], declaration(h[1])) for h, k in expressions(tree) if h[0] == "for" and k == 1]
    return [(toks, d) for toks, d in found if d and all(t in BUILTIN or t[:1] in "us" and t[1:].isdigit() for t in d[0])
            and "volatile" not in d[0]]


def flags(tree):
    """The places, in integer_locals(), of the locals that only ever become 0 or 1."""
    locals_, out = integer_locals(tree), []
    values = {}
    for h, k in expressions(tree):
        toks = h[k]
        for i, t in enumerate(toks[:-2]):
            if toks[i + 1] == "=" and IDENT.match(t) and (i == 0 or toks[i - 1] not in (".", "->")):
                values.setdefault(t, []).append(toks[i + 2:] if len(toks) == i + 3 else ["?"])
    for i, (_, d) in enumerate(locals_):
        if d[1] in values and all(v in (["0"], ["1"], ["true"], ["false"]) for v in values[d[1]]):
            out.append(i)
    return out


def declarations(problem, rng, base, seconds, with_locals=False):
    """Try declarations by themselves: the twins of the called functions and,
    with_locals, the types of the integer locals. Every combination when there
    are few, otherwise one, two and three changes at a time from the best so
    far. Returns [(score, code, tree)], best first."""
    names = sorted({t for h, k in expressions(problem.tree) for t in h[k] if t in problem.twins})
    options = [problem.twins[n] for n in names]
    start = tuple(names)
    if with_locals:
        for _, d in integer_locals(problem.tree):
            options.append([" ".join(d[0])] + [t for t in LOCAL_TYPES if t.split() != d[0]])
            start += (options[-1][0],)
    if not options:
        return []
    end = time.time() + seconds

    def build(choice):
        tree = copy(problem.tree)
        for (toks, d), old, new in zip(integer_locals(tree) if with_locals else (), start[len(names):], choice[len(names):]):
            if old != new:
                toks[:len(d[0])] = new.split()
        swap = {n: o for n, o in zip(names, choice) if n != o}
        for h, k in expressions(tree) if swap else ():
            h[k] = [swap.get(t, t) for t in h[k]]
        return tree

    results, seen = [], set()

    def run(choices):
        choices = [c for c in dict.fromkeys(choices) if c not in seen]
        for i in range(0, len(choices), BATCH):
            if time.time() > end or results and not results[0][0]:
                return
            part = choices[i:i + BATCH]
            seen.update(part)
            trees = [build(c) for c in part]
            for choice, tree, code in zip(part, trees, problem.compile(trees)):
                if code is not None:
                    results.append((score(problem.want, code), choice, code, tree))
            results.sort(key=lambda r: r[0])
            del results[200:]

    count = 1
    for o in options:
        count *= len(o)
    if count <= 2000:
        everything = list(itertools.product(*options))
        rng.shuffle(everything)
        run(everything)
    else:
        def changes(origin, n, limit):
            spots = [(i, o) for i, group in enumerate(options) for o in group if o != origin[i]]
            groups = list(itertools.combinations(spots, n)) if len(spots) ** n < 40000 or n < 3 and with_locals else \
                [rng.sample(spots, n) for _ in range(limit * 2)]
            rng.shuffle(groups)
            out = []
            for group in groups[:limit]:
                choice = list(origin)
                for i, o in group:
                    choice[i] = o
                out.append(tuple(choice))
            return out
        if with_locals:
            # flags of one type, all combinations; then all locals of one type together
            places = [len(names) + i for i in flags(problem.tree)][:7]
            for new in ("bool", "unsigned char"):
                run([tuple(new if i in chosen else o for i, o in enumerate(start))
                     for n in range(1, len(places) + 1) for chosen in itertools.combinations(places, n)])
            for old in set(start[len(names):]):
                run([tuple(new if i >= len(names) and o == old else o for i, o in enumerate(start)) for new in LOCAL_TYPES])
        origin = start
        for _ in range(4):
            before = results[0][0] if results else base
            run(changes(origin, 1, 4000 if with_locals else 400))
            run(changes(origin, 2, 20000 if with_locals else 900))
            run(changes(origin, 3, 600))
            if not results or not results[0][0] or results[0][0] >= before or time.time() > end:
                break
            origin = results[0][1]
    return [(value, code, tree) for value, _, code, tree in results]


def neighbours(problem, rewrite, rng, population, seen_code, end):
    """Best-first search that tries every single rewrite of a state before it
    turns to the next one. Returns (best state, tried)."""
    waiting, best, tried, seen_text = list(population), min(population, key=lambda s: s[:2]), 0, set()
    while waiting and best[0] and time.time() < end:
        waiting.sort(key=lambda s: s[:2])
        parent = waiting.pop(0)
        edits = [e for e in rewrite.every(parent[2], 1500) if hash(show(e[0])) not in seen_text]
        seen_text.update(hash(show(e[0])) for e in edits)
        rng.shuffle(edits)
        for i in range(0, len(edits), BATCH):
            if time.time() > end or not best[0]:
                break
            part = edits[i:i + BATCH]
            tried += len(part)
            for (tree, kind), code in zip(part, problem.compile([e[0] for e in part])):
                if code is None:
                    continue
                mark = hashlib.sha1(repr([x[0] for x in code]).encode()).digest()
                if mark in seen_code:
                    continue
                value = seen_code[mark] = score(problem.want, code)
                state = (value, parent[1] + 1, tree, parent[3] + (kind,))
                if state[:2] < best[:2]:
                    best = state
                if value <= parent[0] + 12:
                    waiting.append(state)
        waiting = sorted(waiting, key=lambda s: s[:2])[:400]
    return best, tried


def search(module, address, source, seconds, seed, resume, every):
    label = f"{module} {address:x}"
    try:
        problem = Problem(module, address, source, resume)
    except (ValueError, IndexError, OSError) as error:
        return label, None, None, f"can't read the draft: {error}"
    rng = random.Random(seed)
    rewrite = Rewriter(rng, problem.cpp, problem.twins)
    split_declarators(problem.tree)
    base = problem.compile([problem.tree])[0]
    if base is None:
        return label, None, None, "the preprocessed draft does not compile"
    start_score = score(problem.want, base)
    digest = lambda code: hashlib.sha1(repr([x[0] for x in code]).encode()).digest()
    # state: score, edits, tree, history
    population = [(start_score, 0, problem.tree, ())]
    seen_code, seen_text = {digest(base): start_score}, set()
    types = every == "types"
    for value, code, tree in declarations(problem, rng, start_score, seconds if types else seconds / 3, types)[:6]:
        if value < start_score and digest(code) not in seen_code:
            seen_code[digest(code)] = value
            population.append((value, 1, tree, ("declarations",)))
    population.sort(key=lambda s: s[:2])
    best, end, tried = population[0], time.time() + (0 if types else seconds * 2 / 3), 0
    stale = 0
    if every and best[0]:
        best, tried = neighbours(problem, rewrite, rng, population, seen_code, end)
    while not every and time.time() < end and best[0]:
        batch = []
        while len(batch) < BATCH:
            rank = min(int(rng.expovariate(0.45)), len(population) - 1)
            parent = population[rank]
            tree, done = rewrite(parent[2], rng.choice((1, 1, 1, 1, 2, 2, 3, 4)))
            text = show(tree)
            key = hash(text)
            if not done or key in seen_text or len(text) > 60000:
                stale += 1
                if stale > 5000:
                    break
                continue
            stale = 0
            seen_text.add(key)
            batch.append((tree, parent, done))
        if not batch:
            break
        tried += len(batch)
        for (tree, parent, done), code in zip(batch, problem.compile([b[0] for b in batch])):
            if code is None:
                continue
            mark = digest(code)
            if mark in seen_code:
                # same code again: a chance to walk along a plateau
                if seen_code[mark] > best[0] + 6 or rng.random() > 0.02:
                    continue
                value = seen_code[mark]
            else:
                value = seen_code[mark] = score(problem.want, code)
            state = (value, parent[1] + len(done), tree, parent[3] + tuple(done))
            if (value, state[1]) < best[:2]:
                best = state
            population.append(state)
        population.sort(key=lambda s: (s[0], s[1] + rng.random() * 6))
        # keep a few worse ones so that the search can leave a dead end
        rest = population[POPULATION:]
        population = population[:POPULATION] + ([rng.choice(rest)] if rest and rng.random() < 0.5 else [])
    out = problem.folder / ("exact" + Path(problem.name).suffix if best[0] == 0 else "best" + Path(problem.name).suffix)
    prelude, finished = problem.finished(best[2])
    out.write_text((HELPERS if problem.cpp else "") + prelude + problem.header + "\n" + pretty(finished) + problem.tail,
                   encoding="latin-1", errors="replace")
    (problem.folder / "before.txt").write_text(problem.header + "\n" + pretty(problem.tree), encoding="latin-1", errors="replace")
    (problem.folder / "after.txt").write_text(problem.header + "\n" + pretty(best[2]) + "\n"
                                              + "".join(f"// {t}: {d}\n" for t, d in problem.twin_text.items() if t in show(best[2])),
                                              encoding="latin-1", errors="replace")
    (problem.folder / "score.txt").write_text(f"{label} {start_score} -> {best[0]} {tried} tried; {' '.join(best[3])}\n")
    for junk in problem.folder.glob(f"batch{os.getpid()}_*"):
        junk.unlink()
    return label, start_score, best[0], f"{tried} tried; {' '.join(best[3])}"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("functions", nargs="+", metavar="MODULE:ADDRESS")
    ap.add_argument("--source", help="draft to start from (one function only)")
    ap.add_argument("--seconds", type=float, default=60)
    ap.add_argument("--jobs", type=int, default=5)
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("--resume", action="store_true")
    ap.add_argument("--every", action="store_const", const="every", help="try every single rewrite in turn, not random ones")
    ap.add_argument("--types", dest="every", action="store_const", const="types",
                    help="change only declarations: the called functions and the types of the integer locals")
    args = ap.parse_args()
    OUT.mkdir(parents=True, exist_ok=True)
    tasks = []
    for item in args.functions:
        name, _, source = item.partition("=")
        module, address = name.split(":")
        tasks.append((module, int(address, 16), source or args.source, args.seconds, args.seed, args.resume, args.every))
    with ProcessPoolExecutor(args.jobs) as pool:
        jobs = {pool.submit(search, *t): t for t in tasks}
        for future in as_completed(jobs):
            try:
                label, before, after, note = future.result()
            except Exception as error:
                print(f"{jobs[future][0]} {jobs[future][1]:x} failed: {error!r}", flush=True)
                continue
            print(label, before, "->", "EXACT" if after == 0 else after, note[:200], flush=True)


if __name__ == "__main__":
    main()
