"""Reconstruct structured counted loops around indexed table accesses."""
import re
from global_loads import variants as arrays

TOP=re.compile(r"(?m)^([ \t]*)(loop_\w+):\s*\n([ \t]*)if \((\w+) (>=|>|<=|<|==|!=) ([\w]+)\) \{\s*\n[ \t]*(return(?: [^;\n]+)?;|goto \w+;)\s*\n[ \t]*\}\n")
INVERSE={">=":"<",">":"<=","<=":">","<":">=","==":"!=","!=":"=="}


def counted_loops(body):
    for m in TOP.finditer(body):
        outer,label,pad,idx,op,limit,exit_statement=m.groups()
        tail=re.search(r"(?m)^"+re.escape(pad)+r"goto "+re.escape(label)+r";$",body[m.end():])
        if not tail or len(re.findall(r"\bgoto "+re.escape(label)+r";",body))!=1:continue
        inside=body[m.end():m.end()+tail.start()]
        cond=f"{idx} {INVERSE[op]} {limit}"
        end=m.end()+tail.end();head=body[:m.start()];rest=body[end:]
        def make(code):
            return head+code+"\n"+pad+exit_statement+rest
        spaced="\n".join("    "+l if l.strip() else l for l in inside.rstrip().splitlines())
        yield make(f"{pad}while ({cond}) {{\n"+spaced+"\n"+pad+"}")
        step=re.search(r"(?m)^"+re.escape(pad)+re.escape(idx)+r" (\+=|-=) (1|\w+);[ \t]*\s*\Z",inside)
        if not step:continue
        payload=inside[:step.start()].rstrip()
        stmt=f"{idx} {step[1]} {step[2]}"
        init=re.search(r"(?m)^"+re.escape(pad)+re.escape(idx)+r" = ([\w]+);\s*\Z",head)
        if init:
            head=head[:init.start()]
            start=f"{idx} = {init[1]}"
        else:start=""
        for inner in (payload,payload.replace("\n"+pad+"    "+exit_statement,"\n"+pad+"    break;")):
            yield make(f"{pad}for ({start}; {cond}; {stmt}) {{\n"+inner+"\n"+pad+"}")


def variants(body,binary,address,mode):
    seen=set()
    candidates=[body]+list(dict.fromkeys(arrays(body,binary,address,mode,True)))
    for candidate in candidates:
        for text in [candidate,*counted_loops(candidate)]:
            if text!=body and text not in seen:
                seen.add(text);yield text

