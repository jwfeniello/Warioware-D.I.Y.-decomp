"""Simplify generated C data flow without moving a read across a write or call."""
import re
from collections import Counter

ASSIGN = re.compile(r"^(\s*)(value\d+) = (.*);$")
TEMP = re.compile(r"\b(?:value|result)\d+\b")
DECL = re.compile(r"^    [\w *]+ ((?:value|result)\d+);$")
EMPTY = re.compile(r"(?m)^([ ]*)if \([^\n]*\) \{\n\1\}(?: else \{\n\1\})?\n")
EMPTY_ELSE = re.compile(r"(?m)^([ ]*)\} else \{\n\1\}$")


def remove_empty(body):
    new = EMPTY_ELSE.sub(r"\1}", body)
    while True:
        cleaned = EMPTY.sub("", new)
        if cleaned == new:
            return cleaned
        new = cleaned


def inline_reads(body):
    lines = body.splitlines()
    declarations = {m[1]: i for i,line in enumerate(lines) if (m := DECL.fullmatch(line))}
    assignments = Counter(m[2] for line in lines if (m := ASSIGN.fullmatch(line)))
    for i in range(len(lines) - 1, -1, -1):
        match = ASSIGN.fullmatch(lines[i])
        if not match or match[2] not in declarations or assignments[match[2]]!=1 or "volatile" in match[3]:
            continue
        pad, name, value = match.groups()
        token = re.compile(r"\b" + name + r"\b")
        uses = [(j,len(token.findall(line))) for j,line in enumerate(lines[i+1:], i+1)
                if token.search(line)]
        if len(uses) > 1 or uses and uses[0][1] != 1:
            continue
        if uses:
            j = uses[0][0]
            if any(line and not ASSIGN.fullmatch(line) for line in lines[i+1:j]):
                continue
            lines[j] = token.sub(lambda _: "(" + value + ")", lines[j])
        lines[i] = lines[declarations[name]] = ""
    return "\n".join(line for line in lines if line)


def variants(body):
    simple = remove_empty(body)
    inline = inline_reads(simple)
    for text in (simple, inline):
        if text != body:
            yield text
        # Preserve integer ordering while removing redundant casts around zero
        # equality tests and canonical boolean results.
        other = re.sub(r"\(u32\)\((\w+)\) (==|!=) \(u32\)\(0\)", r"\1 \2 0", text)
        other = re.sub(r"\((\([^?\n]+\)) \? 1 : 0\)", r"\1", other)
        if other != text:
            yield other
