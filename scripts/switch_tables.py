"""Recover the order of terminating switch arms from DS ARM branch tables."""
import re

TABLE = re.compile(r"(?m)^[ \t]*(?P<fallback>b\s+\.L_[0-9a-f]+|[^\n;]+)\s*\n"
                   r"\.L_(?P<address>[0-9a-f]+): ; jump table\n"
                   r"(?P<slots>(?:[ \t]+[^;\n]+ ; case \d+[ \t]*(?:\n|$))+)")
BRANCH = re.compile(r"b\s+\.L_([0-9a-f]+)$")
HEAD = re.compile(r"^( *)switch \(.*\) \{$")
LABEL = re.compile(r"(?:case (-?(?:0x[0-9a-fA-F]+|\d+))|default):$")

def tables(assembly):
    for match in TABLE.finditer(assembly):
        address = int(match["address"], 16)
        default_ins = match["fallback"].strip()
        fallback = BRANCH.fullmatch(default_ins)
        default = int(fallback[1], 16) if fallback else address - 4
        slots = {}
        for line in match["slots"].splitlines():
            ins, value = line.strip().split(" ; case ")
            index = int(value)
            branch = BRANCH.fullmatch(ins)
            if ins == default_ins:
                slots[index] = default
            else:
                slots[index] = int(branch[1], 16) if branch else address + 4 * index
        yield slots, default

def arms(lines, start, end, indent):
    groups = []
    for i in range(start + 1, end):
        if not lines[i].startswith(indent):
            continue
        label = LABEL.fullmatch(lines[i][len(indent):])
        if not label:
            continue
        value = int(label[1], 0) if label[1] else None
        if groups and groups[-1][1] == i:
            groups[-1][1] += 1
            groups[-1][2].append(value)
        else:
            groups.append([i, i + 1, [value]])
    if len(groups) < 2 or groups[0][0] != start + 1:
        return []
    return [(begin, label_end, groups[j+1][0] if j+1 < len(groups) else end, values)
            for j, (begin, label_end, values) in enumerate(groups)]

def variants(body, assembly):
    if "switch (" not in body or "; jump table" not in assembly:
        return
    lines = body.splitlines()
    candidates = list(tables(assembly))
    for start, line in enumerate(lines):
        head = HEAD.match(line)
        if not head:
            continue
        indent = head[1]
        end = next((i for i in range(start+1,len(lines)) if lines[i] == indent+"}"), None)
        if end is None:
            continue
        groups = arms(lines, start, end, indent)
        values = {v for *_, labels in groups for v in labels if v is not None}
        if len(values) < 2:
            continue
        seen = {tuple(lines[start+1:end])}
        for slots, default in candidates:
            used = {i for i, target in slots.items() if target != default}
            if not used or len(values) < len(used):
                continue
            for offset in sorted({0, min(values), min(values)-min(used), max(values)-max(used)}):
                indexes = {v-offset for v in values}
                if not used <= indexes <= slots.keys():
                    continue
                chains = []
                for i, (begin, label_end, stop, labels) in enumerate(groups):
                    targets = {default if v is None else slots[v-offset] for v in labels}
                    if len(targets) != 1:
                        break
                    chunk = lines[begin:stop]
                    last = next((s for s in reversed(chunk[label_end-begin:]) if s.strip()), "")
                    closed = re.fullmatch(re.escape(indent)+r"    (?:break;|return(?: .*)?;|goto \w+;)", last)
                    if i == len(groups)-1 and not closed:
                        chunk = chunk + [indent + "    break;"]
                    if not chains or chains[-1][2]:
                        chains.append([targets.pop(), chunk, closed])
                    else:
                        chains[-1][1].extend(chunk)
                        chains[-1][2] = closed
                else:
                    for style in ("physical","defaultlast"):
                        ordered = sorted(chains, key=lambda x:(style=="defaultlast" and x[0]==default,x[0]))
                        replacement = tuple(s for _,chunk,_ in ordered for s in chunk)
                        if replacement not in seen:
                            seen.add(replacement)
                            yield f"table_{start}_{len(seen)}", "\n".join(lines[:start+1]+list(replacement)+lines[end:])
