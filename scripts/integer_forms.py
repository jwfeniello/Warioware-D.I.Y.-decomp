"""Recover ordinary C integer conversions and boolean assignments from m2c expressions."""
import re

KIND=r"(?:[us](?:8|16|32)|M2C_UNK(?:8|16|32)?|int|unsigned int)"
CAST=re.compile(r"\(("+KIND+r")\)\s*")
CASTS=re.compile(r"(?:\("+KIND+r"\)\s*){2,}")
BOOL=re.compile(r"(?m)^(?P<indent> +)if \((?P<cond>[^\n]+)\) \{\n(?P=indent)    (?P<name>(?:var|temp)_\w+) = (?P<t>[01]);\n(?P=indent)\} else \{\n(?P=indent)    (?P=name) = (?P<f>[01]);\n(?P=indent)\}")
CALL=re.compile(r"\btarget_[0-9a-f]{8}(?:_a\d+)?\(")

def cast_forms(body):
    cast_runs=list(CASTS.finditer(body))
    if cast_runs:
        def rewrite(m,how):
            types=CAST.findall(m[0])
            if how=="outer":
                return "("+types[0]+") "
            if how=="inner":
                return "("+types[-1]+") "
            if how=="width":
                short=[t for t in types if t in ("s8","u8","s16","u16")]
                return "("+(short[-1] if short else types[0])+") "
            return ""
        for which in ("outer","inner","width","implicit"):
            yield "cast_"+which,CASTS.sub(lambda m:rewrite(m,which),body)
    # Argument conversions can be supplied by the callee's prototype. Preserve
    # the original expression tree while trying declaration-driven conversion.
    from word_objects import call_args
    for kinds in (["s8","u8","s16","u16"],["s32","u32","int","M2C_UNK"],None):
        edits=[]
        for m in CALL.finditer(body):
            args,end=call_args(body,m.end())
            if end<=m.end():
                continue
            cursor=m.end()
            for arg in args:
                start=body.find(arg,cursor,end)
                if start<0:
                    break
                cursor=start+len(arg)
                c=CAST.match(arg)
                if c and (kinds is None or c[1] in kinds):
                    edits.append((start,start+c.end()))
        if edits:
            t=body
            for start,end in reversed(sorted(set(edits))):
                t=t[:start]+t[end:]
            yield "args_"+(kinds[0] if kinds else "implicit"),t

def boolean_forms(body):
    matches=[m for m in BOOL.finditer(body) if m["t"]!=m["f"]]
    if not matches:
        return
    def simple(m):
        cond=m["cond"] if m["t"]=="1" else "!("+m["cond"]+")"
        return m["indent"]+m["name"]+" = "+cond+";"
    def convert(t,sites):
        for m in reversed(sites):
            t=t[:m.start()]+simple(m)+t[m.end():]
        return t
    short=convert(body,matches)
    yield "boolean",short
    variables={m["name"] for m in matches}
    names="|".join(re.escape(v) for v in variables)
    decl=re.compile(r"(?m)^    (?:M2C_UNK|s32|u32|int) ("+names+r");$")
    for typ,label in (("u8","byte"),("_Bool","bool")):
        yield "boolean_"+label,decl.sub(r"    "+typ+r" \1;",short)
    if len(matches)>1 and len(matches)<=8:
        for i,m in enumerate(matches):
            yield "boolean_"+str(i),convert(body,[m])

def updates(body):
    change=[]
    for line in body.splitlines():
        left,assign,right=line.strip().partition(" = ")
        if not assign or not right.endswith(";") or not left.startswith(("M2C_FIELD(","*")):
            continue
        expr=right[:-1].strip()
        c=CAST.match(expr)
        if c:
            expr=expr[c.end():].strip()
        if expr.startswith("(") and expr.endswith(")"):
            expr=expr[1:-1].strip()
        if expr.startswith(left+" "):
            op=re.fullmatch(r"(\+|-|\^|&|\||<<|>>) (.+)",expr[len(left)+1:])
            if op:
                change.append((line,line[:len(line)-len(line.lstrip())]+left+" "+op[1]+"= "+op[2]+";"))
    if change:
        for before,after in change:
            body=body.replace(before,after)
        yield "compound",body

def variants(body):
    yield from cast_forms(body)
    yield from boolean_forms(body)
    yield from updates(body)
