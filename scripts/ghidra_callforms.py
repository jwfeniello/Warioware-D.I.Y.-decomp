"""Restore object arguments omitted from indirect calls and width-sensitive loads."""
import re
from word_objects import call_args

VTABLE=re.compile(r"\(\*\*\(code\s*\*\*\)\(")

def virtual_receivers(body):
    for m in reversed(list(VTABLE.finditer(body))):
        terms,end=call_args(body,m.end())
        if len(terms)!=1:continue
        call=re.match(r"\s*\)\s*\(",body[end:])
        if not call:continue
        base=re.sub(r"\s+\+\s+(?:0x[0-9a-f]+|\d+)\s*$","",terms[0])
        typed=re.fullmatch(r"\*\((?:int|uint|undefined4|s32|u32)\s*\*\)\s*(.+)",base,re.S)
        if typed:receiver=typed[1]
        elif base.startswith("**(") or re.fullmatch(r"\*\w+",base):receiver=base[1:]
        else:continue
        if re.search(r"\+\+|--|\b(?:func_|target_)\w+\(",receiver):continue
        start=end+call.end()
        args,_=call_args(body,start)
        if not args:continue
        if args[0] and re.sub(r"^\((?:int|uint|void\s*\*)\)\s*","",args[0])==receiver:continue
        body=body[:start]+receiver+(", " if args[0] else "")+body[start:]
    return body

def field_widths(body):
    body=re.sub(r"\*\(char\s*\*\)","*(u8 *)",body)
    def mask(m):
        value=int(m[1],0);inverse=0xff^value
        return "& ~"+hex(inverse)+"u" if 0<inverse<256 and inverse.bit_count()==1 else m[0]
    return re.sub(r"(?<!&)&\s*(0x[0-9a-f]+|\d+)\b",mask,body)

def hardware_io(body):
    return re.sub(r"\(\*\((s32|u32|u8|u16|s8|s16) \*\)(?=\(?target_04[\da-f]{6})",
                  r"(*(volatile \1 *)",body)

FORMS={"virtual":virtual_receivers,"widths":field_widths,"hardware":hardware_io}
