"""Resolve displayed string literals to matching constant data in the DS image."""
import ast
from functools import lru_cache
import re
from modules import modules

STR=re.compile(r'"(?:\\.|[^"\\\n])*"')
@lru_cache(maxsize=2)
def regional(region):
    return {m.name:m for m in modules(region)}

def string_literals(body,region,module,targets,decls):
    if '"' not in body:return body
    parts=regional(region)
    visible=[parts[n] for n in dict.fromkeys((module,"main","itcm","dtcm")) if n in parts]
    def replace(m):
        if re.search(r"\bsizeof\s*\(?\s*$",body[:m.start()]):return m[0]
        try:value=ast.literal_eval("b"+m[0])+b"\0"
        except (SyntaxError,ValueError):return m[0]
        found=set()
        for address in targets:
            for part in visible:
                offset=address-part.base
                if 0<=offset and part.data[offset:offset+len(value)]==value:
                    found.add(address);break
        if len(found)!=1:return m[0]
        name=f"target_{found.pop():08x}"
        decls.add(f"extern u8 {name}[];")
        return f"((char *){name}) /* {m[0].replace('*/','* /')} */"
    return STR.sub(replace,body)

