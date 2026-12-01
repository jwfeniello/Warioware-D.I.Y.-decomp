"""Recover direct-call prototypes from argument setup in the caller's basic block."""
import re

CALL = re.compile(r"^(\s*blx?\s+)(func_(?:ov\d+_)?[0-9a-f]{8})\s*$")
PROTO = re.compile(r"^(.+?)\b(func_\w+)\((.*)\);$")
WRITE = re.compile(r"^(?:mov|mvn|add|sub|rsb|and|orr|eor|bic|mul|mla|lsl|lsr|asr|ror|ldr(?:b|h|sh|sb)?)(?:s|eq|ne|lt|gt|le|ge|lo|hs|hi|ls|pl|mi)?\s+r([0-3]),")
STACK = re.compile(r"^str\s+\w+, \[sp(?:, #(0x[\da-f]+|\d+))?\]$")
BRANCH = re.compile(r"^(?:b(?:x|eq|ne|lt|gt|le|ge|lo|hs|hi|ls|pl|mi|cc|cs|vs|vc)?|blx?\w*)\s")

def rewrite(text, declarations):
    extra = {}
    words = set()
    slots = set()
    after_call = False
    result = []
    for line in text.splitlines():
        instruction = line.strip()
        call = CALL.fullmatch(line)
        if call:
            callee = call[2]
            proto = PROTO.fullmatch(declarations.get(callee, ""))
            if proto:
                ret, _, raw = proto.groups()
                args = [] if raw in ("", "void") else raw.split(", ")
                if not any(re.search(r"\b(?:s64|u64|f64)\b", a) for a in args):
                    count = max(words, default=-1) + 1
                    stack_words = 0
                    while stack_words * 4 in slots and stack_words < 20:
                        stack_words += 1
                    if stack_words:
                        count = 4 + stack_words
                    # Only shrink a signature after a call has clobbered the
                    # volatile argument registers. Its result may feed argument 0.
                    if after_call and args and not words and not slots:
                        count = min(len(args), 1)
                    if count > len(args) or after_call and count < len(args):
                        alias = f"{callee}_a{count}"
                        params = (args + ["s32"] * count)[:count]
                        extra[alias] = f"{ret} {alias}({', '.join(params) or 'void'});"
                        line = call[1] + alias
            after_call = True
            words.clear()
            slots.clear()
        elif instruction.endswith(":") or ": ;" in instruction or BRANCH.match(instruction) or instruction.startswith(("pop ", "arm_func_", "thumb_func_")):
            words.clear()
            slots.clear()
            after_call = False
        else:
            w = WRITE.match(instruction)
            if w:
                words.add(int(w[1]))
            pair = re.match(r"^ldrd\s+r([02]),", instruction)
            if pair:
                words.update([int(pair[1]), int(pair[1])+1])
            store = STACK.fullmatch(instruction)
            if store:
                slots.add(int(store[1] or "0", 0))
        result.append(line)
    return "\n".join(result) + "\n", extra
