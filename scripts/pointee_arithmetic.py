"""Recover byte arithmetic on incomplete pointee types and promoted scalar locals."""
import re

OFFSET = re.compile(r"\s+([+-])\s+(0x[0-9a-fA-F]+|[0-9]+)\b")
LOCAL = re.compile(r"(?m)^(\s*)(u8|s8|u16|s16|byte|ushort|schar) (\w+);$")


def start_of_operand(text, end):
    i = end - 1
    if i < 0:
        return
    if text[i] == ")":
        depth = 1
        i -= 1
        while i >= 0 and depth:
            depth += (text[i] == ")") - (text[i] == "(")
            i -= 1
        if depth:
            return
    if i < 0 or not (text[i].isalnum() or text[i] == "_"):
        return i + 1
    while i >= 0 and (text[i].isalnum() or text[i] in "_>-."):
        i -= 1
    return i + 1


def variants(body):
    edits = []
    for match in OFFSET.finditer(body):
        start = start_of_operand(body, match.start())
        if start is None:
            continue
        lhs = body[start:match.start()]
        if not lhs or not re.search(r"target_|M2C_FIELD|->field_|temp_|var_|arg[0-9]", lhs):
            continue
        value = f"((u8 *)({lhs}) {match[1]} {match[2]})"
        edits.append((start, match.end(), value))
        yield body[:start] + value + body[match.end():]
    if len(edits) > 1:
        other, boundary = body, len(body)
        for lo, hi, value in reversed(edits):
            if hi <= boundary:
                other, boundary = other[:lo] + value + other[hi:], lo
        yield other
    integers = list(LOCAL.finditer(body))
    for item in integers:
        for typ in ("s32", "u32", "int"):
            yield body[:item.start(2)] + typ + body[item.end(2):]
    if len(integers) > 1:
        yield LOCAL.sub(lambda m: m[1] + "s32 " + m[3] + ";", body)
