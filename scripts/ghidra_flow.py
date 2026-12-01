"""Simplify repeated predicates and remove provably dead register values in Ghidra C."""
from collections import defaultdict, deque
from functools import lru_cache
import re
import sys
import threading
from modules import ROOT

sys.path.insert(0,str(ROOT/"tools/c-syntax"))
import tree_sitter_c
from tree_sitter import Language, Parser

LANGUAGE=Language(tree_sitter_c.language())
LOCAL=re.compile(r"(?:[A-Za-z]+Var\d+|local_\w+|temp_\w+|var_\w+)")
UNKNOWN=re.compile(r"(?:unaff_\w+|in_(?:lr|r\d+|stack_\w+|register_\w+)|extraout_\w+)",re.I)
THREAD=threading.local()


def tree(source):
    if not hasattr(THREAD,"parser"):THREAD.parser=Parser(LANGUAGE)
    return THREAD.parser.parse(source).root_node


def nodes(root):
    stack=[root]
    while stack:
        n=stack.pop();yield n
        stack.extend(reversed(n.named_children))


def content(source,node):
    return source[node.start_byte:node.end_byte]


def bare(node):
    while node and node.type=="parenthesized_expression" and node.named_child_count==1:
        node=node.named_children[0]
    return node


def rewrite(source,edits):
    last=len(source)
    for a,b,v in sorted(edits,reverse=True):
        if b<=last:
            source=source[:a]+v+source[b:]
            last=a
    return source


def merge_predicates(source,root):
    edits=[]
    for parent in nodes(root):
        if parent.type!="compound_statement":continue
        statements=parent.named_children
        for first,second in zip(statements,statements[1:]):
            if first.type!="if_statement" or second.type!="if_statement":continue
            if first.child_by_field_name("alternative") or second.child_by_field_name("alternative"):continue
            a=bare(first.child_by_field_name("condition"));b=bare(second.child_by_field_name("condition"))
            if not a or a.type!="identifier" or not b:continue
            cond=content(source,a)
            if not LOCAL.fullmatch(cond.decode()):continue
            rest=None
            if b.type=="binary_expression" and content(source,b.child_by_field_name("operator"))==b"&&":
                lhs=bare(b.child_by_field_name("left"))
                if content(source,lhs)!=cond:continue
                rest=content(source,b.child_by_field_name("right"))
            elif content(source,b)!=cond:continue
            one=first.child_by_field_name("consequence");two=second.child_by_field_name("consequence")
            if one.type!="compound_statement" or two.type!="compound_statement":continue
            # A local scalar predicate remains valid only while it is unmodified.
            changed=rb"\b"+cond+rb"\s*(?:[+\-*/%&|^]?=(?!=)|\+\+|--)|&\s*"+cond+rb"\b"
            if re.search(changed,content(source,one)) or re.search(rb"&\s*"+cond+rb"\b",source):continue
            pad=b" "*first.start_point.column
            def nested(block):
                text=content(source,block)[1:-1].strip(b"\r\n ")
                if not text:return b""
                return pad+b"  "+text+b"\n"
            inside=nested(one)
            if rest:
                moved=content(source,two).replace(b"\n",b"\n  ")
                inside+=pad+b"  if ("+rest+b") "+moved+b"\n"
            else:inside+=nested(two)
            result=b"if ("+cond+b") {\n"+inside+pad+b"}"
            edits.append((first.start_byte,second.end_byte,result))
    return rewrite(source,edits)


def dead_copies(source,root):
    if any(n.type in ("goto_statement","labeled_statement","switch_statement","ERROR") for n in nodes(root)):
        return source
    body=next((n.child_by_field_name("body") for n in root.named_children if n.type=="function_definition"),None)
    if not body:return source
    graph=[];assignments=[]
    def names(n):
        return {content(source,x) for x in nodes(n) if x.type=="identifier"} if n else set()
    def add(n,succ):
        use=names(n);defs=set();idx=len(graph)
        expr=n.named_children[0] if n and n.type=="expression_statement" and n.named_child_count==1 else n
        if expr and expr.type=="assignment_expression":
            left=expr.child_by_field_name("left");op=expr.child_by_field_name("operator");right=expr.child_by_field_name("right")
            if left.type=="identifier" and content(source,op)==b"=":
                lhs=content(source,left);defs={lhs};use=names(right)
                if n.type=="expression_statement" and LOCAL.fullmatch(lhs.decode()) and right.type in ("identifier","number_literal"):
                    if not re.search(rb"&\s*"+lhs+rb"\b",source):
                        assignments.append((idx,lhs,n))
        graph.append((use,defs,set(succ)))
        return idx
    def build(n,succ,brk,cont):
        if not n:return succ
        k=n.type
        if k=="compound_statement":
            for child in reversed(n.named_children):succ=build(child,succ,brk,cont)
            return succ
        if k=="if_statement":
            then=build(n.child_by_field_name("consequence"),succ,brk,cont)
            other=n.child_by_field_name("alternative")
            alt=build(other.named_children[-1],succ,brk,cont) if other else succ
            return {add(n.child_by_field_name("condition"),then|alt)}
        if k in ("while_statement","do_statement","for_statement"):
            cond=add(n.child_by_field_name("condition"),succ)
            update=n.child_by_field_name("update");iteration={add(update,{cond})} if update else {cond}
            loop=build(n.child_by_field_name("body"),iteration,succ,iteration)
            graph[cond][2].update(loop)
            if k=="do_statement":return loop
            init=n.child_by_field_name("initializer")
            return {add(init,{cond})} if init else {cond}
        if k=="return_statement":return {add(n,set())}
        if k=="break_statement":return brk
        if k=="continue_statement":return cont
        return {add(n,succ)}
    build(body,set(),set(),set())
    parents=defaultdict(list)
    for i,(_,_,succ) in enumerate(graph):
        for child in succ:parents[child].append(i)
    live=[set() for _ in graph];queue=deque(range(len(graph)))
    while queue:
        i=queue.popleft();uses,defs,succ=graph[i]
        new=uses|(set().union(*(live[c] for c in succ))-defs)
        if new!=live[i]:
            live[i]=new;queue.extend(parents[i])
    edits=[]
    for i,name,n in assignments:
        if not any(name in live[c] for c in graph[i][2]):
            # Preserve a statement when the parent has no braces.
            replacement=b"" if n.parent.type=="compound_statement" else b";"
            edits.append((n.start_byte,n.end_byte,replacement))
    return rewrite(source,edits)


@lru_cache(maxsize=256)
def simplify(body):
    source=body.encode()
    for _ in range(4):
        original=source
        source=merge_predicates(source,tree(source))
        source=dead_copies(source,tree(source))
        if source==original:break
    for match in reversed(list(re.finditer(rb"(?m)^[ \t]*[\w *]+?\b(\w+);[ \t]*$",source))):
        name=match[1].decode()
        if UNKNOWN.fullmatch(name) and len(re.findall(rb"\b"+match[1]+rb"\b",source))==1:
            source=source[:match.start()]+source[match.end():]
    return source.decode()
