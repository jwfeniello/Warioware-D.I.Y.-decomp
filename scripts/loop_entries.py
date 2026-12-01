"""Recover independent loop counters in the two arms of a conditional."""
import re
from global_loads import close

INITIAL=re.compile(r"(?m)^([ \t]*)(\w+) = (-?(?:0x[0-9a-f]+|\d+));\s*\n([ \t]*)if \(")


def variants(body):
    for m in INITIAL.finditer(body):
        indent,name,value,_=m.groups()
        pos=close(body,m.end(),"(",")")
        if pos is None or re.search(r"\b"+name+r"\b",body[m.end():pos]):continue
        match=re.match(r"\s*\{",body[pos+1:])
        if not match:continue
        first=pos+1+match.end()
        def brace(at):
            level=1
            for idx in range(at,len(body)):
                if body[idx]=="{":level+=1
                if body[idx]=="}":level-=1
                if not level:return idx
        split=brace(first)
        if split is None:continue
        second=re.match(r"\s*else\s*\{",body[split+1:])
        if not second:continue
        at2=split+1+second.end();end2=brace(at2)
        if end2 is None:continue
        one=body[first:split];two=body[at2:end2]
        loop=re.compile(r"^(\s*)for \(; ("+name+r" [^;]+); ([^()]+)\) \{")
        loops=[loop.match(s) for s in (one,two)]
        if not all(loops):continue
        outer=body[m.start():first].split("\n",1)[1]
        prefix=body[:m.start()];suffix=body[end2+1:];divider=body[split:at2]
        if re.search(r"\b"+name+r"\b",suffix):continue
        for decl in ("","int "):
            arms=[]
            for arm,loop_ in zip((one,two),loops):
                arms.append(loop_.group(1)+f"for ({decl}{name} = {value}; {loop_[2]}; {loop_[3]}) {{"+arm[loop_.end():])
            yield prefix+outer+arms[0]+divider+arms[1]+"}"+suffix
        for variant in ("entry","do","while"):
            arms=[]
            for j,(arm,loop_) in enumerate(zip((one,two),loops)):
                start=loop_.end();origin=first if j==0 else at2
                loop_end=brace(origin+start)
                if loop_end is None:break
                stop=loop_end-origin
                if arm[stop+1:].strip():break
                init=f"{name}={value};"
                code=arm[start:stop];indent2=loop_[1];cond=loop_[2];step=loop_[3]+";"
                tail=arm[stop+1:]
                if variant=="entry":
                    expr=f"{init}\n{indent2}goto checkLoop{j};\n{indent2}do {{"+code+step+f"\ncheckLoop{j}: ;\n{indent2}}} while ({cond});"
                elif variant=="while":
                    expr=f"{init}\n{indent2}while ({cond}) {{"+code+step+f"\n{indent2}}}"
                else:
                    expr=f"{init}\n{indent2}if ({cond}) do {{"+code+step+f"\n{indent2}}} while ({cond});"
                arms.append(indent2+expr+tail)
            if len(arms)==2:yield prefix+outer+arms[0]+divider+arms[1]+"}"+suffix

