"""Recover a single loop counter from a decompiler's 'current' and 'next' locals."""
import re

LOOP=re.compile(r"(?m)^([ \t]*)do\s*\{[ \t]*$")
STEP=re.compile(r"^(\w+) = (\w+) ([+-]) (0[xX][0-9a-fA-F]+|\d+)[uU]?;$")


def replace(name,new,text):
    return re.sub(r"\b"+name+r"\b",new,text)


def variants(body):
    lines=body.splitlines()
    for start,opening in enumerate(lines):
        m=LOOP.fullmatch(opening)
        if not m:continue
        pad=m[1]
        ending=re.compile(r"^"+re.escape(pad)+r"} while \((.+)\);$")
        end=next((i for i in range(start+1,len(lines)) if ending.fullmatch(lines[i])),None)
        if end is None:continue
        cond=ending.fullmatch(lines[end])[1]
        interior=lines[start+1:end]
        if any(re.search(r"\b(?:continue|goto)\b|^\s*(?:\w+|case .+):\s*$",line) for line in interior):
            continue
        for i,line in enumerate(interior):
            step=STEP.fullmatch(line.strip())
            if not step:continue
            after,idx,op,amount=step.groups()
            if after==idx or not int(amount,0):continue
            after_token=re.compile(r"\b"+after+r"\b")
            if not after_token.search(cond) or any(after_token.search(s) for s in lines[end+1:]):continue
            copy=next((j for j in range(len(interior)-1,i,-1) if interior[j].strip()==idx+" = "+after+";"),None)
            if copy is None:continue
            if any(s.strip() for s in interior[copy+1:]):continue
            data=interior[:i]+interior[i+1:copy]
            if any(re.search(r"\b(?:"+idx+"|"+after+r")\s*(?:[+\-*/&|^]?=(?!=)|\+\+|--)|&(?:"+idx+"|"+after+r")\b",s) for s in data):continue
            if any(after_token.search(s) for s in interior[:i]):continue
            expr=f"({idx} {op} {amount})"
            data=[replace(after,expr,s) for s in data]
            condition=replace(after,idx,cond)
            step_line=("++" if op=="+" else "--")+idx if int(amount,0)==1 else idx+" "+op+"= "+amount
            indent=line[:len(line)-len(line.lstrip())]
            def create(block):
                return "\n".join(lines[:start]+block+lines[end+1:])
            yield create([opening,*data,indent+step_line+";",pad+"} while ("+condition+");"])
            yield create([pad+"for (;;) {",*data,indent+step_line+";",indent+"if (!("+condition+")) break;",pad+"}"])
            if not start:continue
            init=re.fullmatch(r"\s*"+idx+r" = (-?(?:0[xX][\da-fA-F]+|\d+))[uU]?;",lines[start-1])
            bound=re.fullmatch(re.escape(idx)+r" (<|<=|>|>=|!=) (-?(?:0[xX][\da-fA-F]+|\d+))[uU]?",condition)
            if not init or not bound:continue
            a=int(init[1],0);b=int(bound[2],0)
            first={"<":a<b,"<=":a<=b,">":a>b,">=":a>=b,"!=":a!=b}[bound[1]]
            if first:
                yield create([pad+f"for (; {condition}; {step_line}) {{",*data,pad+"}"])

