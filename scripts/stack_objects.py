"""Recover separate address-taken objects and explicit default-valued switch cases."""
import re
import struct
from stack_frames import LOCAL, SIZE
from switch_tables import HEAD, arms


def rotated_immediate(word):
    value = word & 255
    shift = ((word >> 8) & 15) * 2
    return ((value >> shift) | (value << (32-shift))) & 0xffffffff


def frame_limits(words):
    allocation = saved_r3 = 0
    for word in words[:10]:
        if word >> 16 == 0xe92d:
            saved_r3 = bool(word & 8)
        elif word & 0xfffff000 == 0xe24dd000:
            allocation += rotated_immediate(word)
        elif allocation or word >> 24 in (0xea, 0xeb):
            break
    return sorted({allocation, allocation + 4 * saved_r3})


def dispatches(words):
    for i,word in enumerate(words):
        if word & 0xfffffff0 != 0x908ff100:
            continue
        for j in range(i-1,max(-1,i-11),-1):
            prev=words[j]
            if prev & 0xfff0f000 == 0xe3500000 and (prev >> 16) & 15 == word & 15:
                count=rotated_immediate(prev)+1
                if 3<=count<=512 and i+2+count<=len(words):
                    yield i,count
                break
            # Only unconditional loads, stores and flag-preserving arithmetic may intervene.
            if prev >> 28 != 14 or prev & 0x0c000000 != 0x04000000 and (prev & 0x0c100000)!=0:
                break


def case_maps(words):
    def destination(i):
        delta = words[i] & 0xffffff
        if delta & 0x800000:
            delta -= 0x1000000
        return i + 2 + delta if words[i] >> 24 == 0xea else i

    for i,count in dispatches(words):
        fallback = destination(i+1)
        yield [destination(j) == fallback for j in range(i+2, i+2+count)]


def terminal_cases(body, tables):
    lines = body.splitlines()
    for start, line in enumerate(lines):
        head = HEAD.match(line)
        if not head:
            continue
        indent = head[1]
        end = next((i for i in range(start+1,len(lines)) if lines[i] == indent+"}"), None)
        if end is None:
            continue
        groups = arms(lines,start,end,indent)
        values = {v for *_,labels in groups for v in labels if v is not None}
        if len(values) < 2:
            continue
        default = next((g for g in groups if None in g[3]),None)
        for jumps in tables:
            for offset in sorted({0,min(values)}):
                remaining = set(range(offset,offset+len(jumps))) - values
                if not remaining or not values <= set(range(offset,offset+len(jumps))):
                    continue
                if any(not jumps[v-offset] for v in remaining):
                    continue
                labels = [indent+f"case {v}:" for v in sorted(remaining)]
                if default:
                    begin,content,stop,_ = default
                    yield "\n".join(lines[:begin]+labels+lines[begin:])
                    statements = [s.strip() for s in lines[content:stop] if s.strip()]
                    terminal = lines[end+1:] == ["}"] and body.startswith("void ")
                    if default[3] != [None] or not (statements == ["break;"] or terminal and statements == ["return;"]):
                        continue
                    cleaned = lines[:begin]+lines[stop:end]
                else:
                    cleaned = lines[:end]
                yield "\n".join(cleaned+labels+[indent+"    break;"]+lines[end:])


def reshaped(body, limits):
    locals_ = []
    for match in LOCAL.finditer(body):
        typ, name = match[1].strip(), match[2]
        locals_.append((int(name[2:],16),typ,name,match))
    locals_.sort()
    if not locals_:
        return
    for limit in limits:
        changes = []
        for i,(offset,typ,name,match) in enumerate(locals_):
            end = locals_[i+1][0] if i+1 < len(locals_) else limit
            size = end-offset
            scalar = 4 if "*" in typ else SIZE.get(typ)
            if not scalar or not scalar < size <= 0x4000 or not re.search(r"&"+name+r"\b",body):
                continue
            # A union keeps scalar reads and typed pointers to the first member valid.
            remaining = body[match.end():]
            direct = re.search(r"(?<!&)\b"+name+r"\b",remaining)
            shapes = []
            if not direct and size%4==0:
                shapes.append((f"struct {{ u32 words[{size//4}]; }} {name};",False))
            if not direct:
                shapes.append((f"struct {{ u8 bytes[{size}]; }} {name};",False))
            if size % min(4,scalar) == 0:
                shapes.append((f"union {{ {typ} value; u8 bytes[{size}]; }} {name};",True))
            if shapes:
                changes.append((name,match,shapes))
        if not changes:
            continue
        subsets = [changes] + ([[c] for c in changes] if len(changes)>1 else [])
        for group in subsets:
            for style in range(3):
                text = body
                for name,match,shapes in sorted(group,key=lambda c:c[1].start(),reverse=True):
                    decl,member = shapes[min(style,len(shapes)-1)]
                    if member:
                        tail = re.sub(r"\b"+name+r"\b",name+".value",text[match.end():])
                        text = text[:match.end()]+tail
                    text = text[:match.start()]+"    "+decl+text[match.end():]
                yield text


def variants(body, binary, mode):
    if mode != "arm":
        return
    words = tuple(w[0] for w in struct.iter_unpack("<I",binary[:len(binary)//4*4]))
    tables = list(case_maps(words))
    forms = list(dict.fromkeys(reshaped(body,frame_limits(words))))
    for text in [body,*forms]:
        if text != body:
            yield text
        if tables and "switch (" in text:
            yield from terminal_cases(text,tables)

