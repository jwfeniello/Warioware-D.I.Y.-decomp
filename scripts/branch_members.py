"""Restore branch structure, shared member loads and terminal switch cases."""
import re
from switch_tables import HEAD,arms

LOAD=re.compile(r"^([ \t]*)(\w+) = ((?:M2C_FIELD\([^;]+?\)|\w+->field_\w+|\*\(\w+ \*\)\([^;\n]+\)));$")
WRITES=re.compile(r"\btarget_[0-9a-f]{8}(?:_a\d+)?\s*\(|(?<![=!<>])=(?!=)|\+\+|--")


def split_loads(body):
    lines=body.splitlines()
    for i,line in enumerate(lines[:-3]):
        m=LOAD.fullmatch(line)
        if not m:continue
        pad,name,source=m.groups();tok=re.compile(r"\b"+name+r"\b")
        if not re.fullmatch(re.escape(pad)+r"if \(.+\) \{",lines[i+1]) or tok.search(lines[i+1]):continue
        mid=next((j for j in range(i+2,len(lines)) if lines[j] in (pad+"} else {",pad+"}")),None)
        if mid is None:continue
        if lines[mid]==pad+"}":
            if mid+1==len(lines) or lines[mid+1]!=pad+"else {":continue
            second=mid+2
        else:second=mid+1
        last=next((j for j in range(second,len(lines)) if lines[j]==pad+"}"),None)
        if last is None:continue
        uses=[j for j in range(i+1,len(lines)) if tok.search(lines[j])]
        if len(uses)!=2 or not (i+1<uses[0]<mid and second<=uses[1]<last):continue
        # Each branch reads the same unchanged member, before calling out or assigning.
        if any(WRITES.search(s) for l,r in [(i+2,uses[0]),(second,uses[1])] for s in lines[l:r]):continue
        variants=lines[:]
        for j in uses:variants[j]=tok.sub(source,variants[j])
        yield "\n".join(variants[:i]+variants[i+1:])
        v=lines[:]
        for j in reversed(uses):
            indent=v[j][:len(v[j])-len(v[j].lstrip())]
            v.insert(j,indent+name+" = "+source+";")
        yield "\n".join(v[:i]+v[i+1:])


def switch_exits(body):
    lines=body.splitlines()
    for start,s in enumerate(lines):
        head=HEAD.fullmatch(s)
        if not head:continue
        pad=head[1]
        end=next((i for i in range(start+1,len(lines)) if lines[i]==pad+"}"),None)
        if end is None:continue
        groups=arms(lines,start,end,pad)
        default=next((g for g in groups if g[3]==[None]),None)
        if not default:continue
        begin,first,last,_=default
        payload=[ln.strip() for ln in lines[first:last] if ln.strip()]
        if len(payload)!=1 or not re.fullmatch(r"return(?: [\w\-]+)?;",payload[0]):continue
        terminal=payload[0]
        other=[g for g in groups if g!=default]
        if not other:continue
        if all(next((ln.strip() for ln in reversed(lines[b:c]) if ln.strip()),"").startswith(("return","goto ")) for _,b,c,_ in other):
            reduced=lines[:begin]+lines[last:end]
            yield "\n".join(reduced+[lines[end],pad+terminal]+lines[end+1:])
            # Falling through the switch after a break reaches its common return.
            if terminal=="return;":
                changed=lines[:]
                for a,b,c,labels in other:
                    for i in range(b,c):
                        if changed[i].strip()==terminal:
                            changed[i]=changed[i].replace(terminal,"break;")
                yield "\n".join(changed[:begin]+changed[last:end]+[lines[end],pad+terminal]+lines[end+1:])
        if last<end:
            yield "\n".join(lines[:begin]+lines[last:end]+lines[begin:last]+lines[end:])


def variants(body):
    yield from split_loads(body)
    yield from switch_exits(body)

