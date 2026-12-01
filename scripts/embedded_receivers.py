"""Recover the receiver of a virtual call on an embedded C++ object."""
import re
import zlib

NESTED = re.compile(
    r"M2C_FIELD\(\s*(?:M2C_FIELD\(\s*(\w+),\s*[\w *]+,\s*(0x[\da-fA-F]+|\d+)\s*\)"
    r"|(\w+)->field_([\da-fA-F]+)),\s*[\w *]+\(\*\*\)\([^()\n]*\),"
    r"\s*(0x[\da-fA-F]+|\d+)\s*\)\(")


def variants(body):
    edits = []
    for m in NESTED.finditer(body):
        base = m[1] or m[3]
        off = int(m[2],0) if m[1] else int(m[4],16)
        if not off:
            continue
        obj = f"((u8 *){base} + {off:#x})"
        args = body[m.end():].lstrip()
        comma = "" if args.startswith(")") else ", "
        if args.startswith(obj) or re.match(r"\(?(?:\(u8 \*\))?"+base+r"\s*\+", args):
            continue
        edits.append((m.end(), obj + comma))
        yield body[:m.end()] + obj + comma + body[m.end():]
        # Both the first argument and the vtable read refer to the same
        # subobject. Expressing it once lets the compiler keep its address.
        name = f"receiver_{off:x}"
        begin = body.rfind("\n",0,m.start()) + 1
        pad = re.match(r"\s*",body[begin:m.start()])[0]
        expr = f"M2C_FIELD(*(void **){name}, M2C_UNK (**)(), {m[5]})({name}{comma}"
        yield (body[:begin] + pad + f"void *{name} = {obj};\n" + body[begin:m.start()]
               + expr + body[m.end():])
        if args.startswith(");"):
            slot=int(m[5],0)
            key=zlib.crc32((body[:body.find("{")]+obj+str(slot)).encode())
            helper=f"dispatch_{key:x}"
            replacement=body[:m.start()]+helper+"("+obj+body[m.end():]
            yield (f"static inline void {helper}(void *self) {{\n"
                   f"    M2C_FIELD(*(void **)self, void (**)(void *), {slot:#x})(self);\n"
                   "}\n\n"+replacement)
    if len(edits) > 1:
        for where, text in reversed(edits):
            body = body[:where] + text + body[where:]
        yield body
