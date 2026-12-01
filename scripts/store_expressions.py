"""Reconstruct indexed stores, bit insertion and return values seen in game code."""
import re

END_IF = re.compile(r"(?m)^    if \((?P<test>[^\n]+)\) \{\n        (?P<field>[^\n;]+?) = (?:0[Uu]?|false);\n    \}\s*\}\s*$")
INDEXED_STORE = re.compile(r"(?m)^([ \t]*)\*\((\w+) \*\)\(\(int\)(arg\d+) \+ (\w+)(?: \* (\d+))? \+ (0x[a-f0-9]+)\) = ([^;\n]+);$")
FINAL_STORE = re.compile(r"(?m)^  \*\((\w+) \*\)\(((?:\(int\))?arg0) \+ (0x[0-9a-f]+)\) = ([^\n;]+);$")
BIT = re.compile(r"(?m)^([ \t]*)(\w+) = \(\(u32\) \((M2C_FIELD\([^\n;]+?\)) << (0x1[Ff]|31)\) >> (?:0x1[Ff]|31)\) & 1;")

def conditional(body):
    m=END_IF.search(body)
    if not m or not body.startswith("void "):
        return
    pre=body[:m.start()];test=m["test"];field=m["field"]
    for ret in ("s32","u8","s8","u32"):
        prefix=ret+pre[4:]
        for tail in [
            f"    if ({test}) return ({field} = 0);\n    return 0;",
            f"    return ({test}) ? ({field} = 0) : 0;",
            f"    if ({test}) {{ {field} = 0; return 0; }} else return 0;",
            f"    if (!({test})) return 0;\n    return {field} = 0;",
            f"    {ret} result = 0;\n    if ({test}) {{ {field} = result; }} else {{ return result; }}\n    return result;",
            f"    {ret} result = 0;\n    if ({test}) {{ result = ({field} = result); }}\n    return result;",
            f"    {ret} result;\n    if ({test}) {{ result = 0; {field} = result; }} else result = 0;\n    return result;",
        ]:
            yield prefix+tail+"\n}"

def indexed(body):
    hits=list(INDEXED_STORE.finditer(body))
    for a,b in zip(hits,hits[1:]):
        if body[a.end():b.start()].strip() or (a[3],a[4]) != (b[3],b[4]):
            continue
        pad=a[1];base=a[3];idx=a[4]
        def names(h):
            scale=h[5] or "1";off=h[6]
            start=f"((u8 *){base} + {idx} * {scale})"
            return [(f"u8 *",start,f"*({h[2]} *)({{}} + {off})"),
                    (f"{h[2]} *",f"({h[2]} *)({start} + {off})","*{}"),
                    (f"u8 *",f"((u8 *){base} + {off})",f"*({h[2]} *)({{}} + {idx} * {scale})")]
        for ta,ea,sa in names(a):
            for tb,eb,sb in names(b):
                da=f"{ta}elementBase = {ea};";db=f"{tb}otherBase = {eb};"
                wa=sa.format("elementBase")+" = "+a[7]+";"
                wb=sb.format("otherBase")+" = "+b[7]+";"
                for new in [(da,db,wa,wb),(db,da,wa,wb),(da,wa,db,wb)]:
                    yield body[:a.start()]+pad+"{\n"+"\n".join(pad+"  "+l for l in new)+"\n"+pad+"}"+body[b.end():]
        # A single logical loop index suffices for all accesses and the test.
        around=body[max(0,a.start()-180):a.start()]
        inc=re.search(r"(?m)^\s*(\w+) = "+idx+r" \+ 1;\s*$",around)
        if inc:
            first=body.rfind(inc[1]+" = "+idx+" + 1;",0,a.start())
            trailer=re.match(r"\s*"+idx+" = "+inc[1]+r";\s*\} while \("+inc[1]+r" < ([\w]+)\);",body[b.end():])
            if trailer:
                start=body.rfind("do {",0,first)
                if start>=0:
                    stop=b.end()+trailer.end()
                    stmt=body[a.start():b.end()]
                    yield body[:start]+f"for (; {idx} < {trailer[1]}; ++{idx}) {{\n"+stmt+"\n  }"+body[stop:]
                    yield body[:start]+"do {\n"+stmt+f"\n    ++{idx};\n  }} while ({idx} < {trailer[1]});"+body[stop:]

def final_stores(body):
    if not re.search(r"return arg0;\s*}\s*$",body):
        return
    hits=list(FINAL_STORE.finditer(body))
    if not hits or body[hits[-1].end():].strip()!="return arg0;\n}":
        return
    last=hits[-1]
    for prev in reversed(hits[-4:-1]):
        match=body[prev.start():last.end()]
        if any(not FINAL_STORE.fullmatch(l) for l in match.splitlines()):
            continue
        args=body.split("(")[1].split("arg0")[0].strip() or "int"
        for typ in dict.fromkeys((args,"int","u8 *")):
            for at in (prev.start(),prev.end(),last.start(),last.end()):
                b=body[:at]+"\n  "+typ+" self = ("+typ+")arg0;\n"+body[at:]
                for change in (False,True):
                    c=b[:at]+b[at:].replace("return arg0;",f"return ({args})self;")
                    if change:c=c[:c.index('self =')+len('self =')]+c[c.index('self =')+len('self ='):].replace("(arg0 + ","((int)self + ").replace("((int)arg0 +","((int)self +")
                    yield c

def bit_stores(body):
    for hit in BIT.finditer(body):
        pad,name,source,shift=hit.groups()
        expr=f"((u32)({source} << {shift}) >> {shift})"
        uses=r"\b"+name+r"\b"
        remainder=body[hit.end():]
        first=re.search(r"(?m)^([ \t]*)(M2C_FIELD\([^\n;]+?\)) = \(\w+\) \(\(\2 & ~1\) \| "+name+r"\);$",remainder)
        if not first:
            continue
        for typ in ("s32","u32","u8"):
            for get in (expr,source+" & 1"):
                load=pad+f"{typ} sourceBit = {get};"
                old=f"({first[2]} & ~1)"
                masked=f"({first[2]} & ~1)"
                for declared in (True,False):
                    clear=f"{pad}{typ} clearedBits = {masked};\n" if declared else ""
                    val="clearedBits" if declared else old
                    for reverse in (True,False):
                        v=f"({name} | {val})" if reverse else f"({val} | {name})"
                        new=clear+pad+f"{name} = sourceBit & 1;\n"+pad+first[2]+" = (u8)"+v+";"
                        yield body[:hit.start()]+load+remainder[:first.start()]+new+remainder[first.end():]

def variants(body):
    for transform in (conditional,indexed,final_stores,bit_stores):
        yield from transform(body)

