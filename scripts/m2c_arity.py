"""Recover incoming ARM argument registers through branches, calls and tail calls."""
import argparse
import json
import re
from collections import Counter, defaultdict, deque
from concurrent.futures import ThreadPoolExecutor

from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM, CS_MODE_THUMB
from capstone import arm

from ghidra_types import verified_signatures
from m2c_listings import FUNCTION, decompile
from m2c_records import PROTO
from modules import ROOT, modules
from verify import match_rows

ARG_BITS = {reg: 1 << i for i, reg in enumerate((arm.ARM_REG_R0, arm.ARM_REG_R1, arm.ARM_REG_R2, arm.ARM_REG_R3))}
CALL = {arm.ARM_INS_BL, arm.ARM_INS_BLX}
DIRECT = CALL | {arm.ARM_INS_B}
UNCONDITIONAL = {arm.ARM_CC_AL, arm.ARM_CC_INVALID}
INDIRECT = {arm.ARM_INS_BX, arm.ARM_INS_BXJ}
RETURN_LOAD = {arm.ARM_INS_LDM, arm.ARM_INS_LDMDB, arm.ARM_INS_LDMIB, arm.ARM_INS_LDMDA, arm.ARM_INS_LDR}

def mask(regs):
    value = 0
    for reg in regs:
        value |= ARG_BITS.get(reg, 0)
    return value

def saved_padding(body, inputs):
    """Recognize an unused r3 save that aligns a frame before narrow calls."""
    insns = [line.strip() for line in body.splitlines() if line.startswith("    ")]
    if not any(re.fullmatch(r"push \{r3, (?:[^}]+, )?lr\}", line) for line in insns):
        return False
    for line in insns:
        if re.search(r"\bsp\b", line) and not re.match(r"(?:add|sub) sp, sp, #|str\w* \w+, \[sp(?:, #[\w-]+)?\]$",line):
            return False
        if line.startswith("pop ") and re.search(r"\br3\b",line) and not line.endswith(", pc}"):
            return False
        if re.match(r"blx?(?:eq|ne|lt|gt|ge|le|hi|ls|cc|cs)? ",line):
            target = inputs.get(line.split()[-1])
            if target is None or len(target[4].split(",")) > 4 or re.search(r"\b(?:u64|s64|f64)\b",target[4]):
                return False
    return True

def evidence(decoder, data, start, targets, result_mask, padding=False):
    # A bit in states is set if a path could still carry the incoming value.
    stop = start + len(data)
    states = {start: 15}
    pending = deque([start])
    decoded = {}
    direct = 0
    forwarded = defaultdict(int)
    def join(pc, bits):
        nonlocal direct
        if not bits:
            return
        if not start <= pc < stop:
            direct |= bits
            return
        old = states.get(pc, 0)
        if bits & ~old:
            states[pc] = old | bits
            pending.append(pc)
    while pending:
        pc = pending.popleft()
        bits = states[pc]
        if pc not in decoded:
            ins = next(decoder.disasm(data[pc-start:pc-start+4], pc, count=1), None)
            if ins is None:
                direct |= bits
                continue
            ops = ins.operands
            reads, writes = ins.regs_access()
            target = None
            if ins.id in DIRECT and ops and ops[0].type == arm.ARM_OP_IMM:
                target = ops[0].imm & ~1
            pc_write = arm.ARM_REG_PC in writes
            is_return = (ins.id in INDIRECT and ops[0].reg == arm.ARM_REG_LR or
                         pc_write and (ins.id == arm.ARM_INS_POP or
                         ins.id in RETURN_LOAD and any(r == arm.ARM_REG_SP for r in reads) or
                         ins.id == arm.ARM_INS_MOV and arm.ARM_REG_LR in reads))
            if padding and ins.id == arm.ARM_INS_PUSH:
                reads = [r for r in reads if r != arm.ARM_REG_R3]
            decoded[pc] = ins.id, mask(reads), mask(writes), ins.cc not in UNCONDITIONAL, target, pc_write, is_return, ins.size
        op, reads, writes, conditional, target, pc_write, is_return, size = decoded[pc]
        direct |= bits & reads
        if op in DIRECT:
            if op == arm.ARM_INS_B and target is not None and start <= target < stop:
                join(target, bits)
            elif target in targets:
                forwarded[targets[target]] |= bits
            else:
                direct |= bits
            if conditional:
                join(pc + size, bits)
            # An unconditional call clobbers every still-live argument register.
            continue
        if is_return:
            direct |= bits & result_mask
        elif op in INDIRECT or pc_write or op in (arm.ARM_INS_SVC, arm.ARM_INS_BKPT):
            direct |= bits
        else:
            join(pc + size, bits if conditional else bits & ~writes)
            continue
        if conditional:
            join(pc + size, bits)
    return direct, forwarded

def return_bits(prototype):
    if prototype is None:
        return 3
    ret = prototype[1].strip()
    return 0 if ret == "void" else 3 if ret in ("u64", "s64", "f64") else 1

def scan(region, listings, frame_inputs):
    inputs = {}
    for listing in listings:
        for line in listing.with_suffix(".h").read_text().splitlines():
            m = PROTO.fullmatch(line)
            if m and not m[3]:
                inputs[m[2]] = m
    actual = verified_signatures(region)
    padding = set()
    if frame_inputs:
        for listing in listings:
            for body in FUNCTION.finditer(listing.read_text()):
                if saved_padding(body[0], inputs):
                    padding.add(body[1])
    parts = list(modules(region))
    shared = {a:s for part in parts if part.name in ("main","itcm","dtcm") for s,_,_,a in part.symbols}
    decoders = {"arm":Cs(CS_ARCH_ARM, CS_MODE_ARM), "thumb":Cs(CS_ARCH_ARM, CS_MODE_THUMB)}
    for dec in decoders.values():
        dec.detail = True
    observed = {}
    callers = defaultdict(list)
    for part in parts:
        targets = shared | {a:s for s,_,_,a in part.symbols}
        for sym, mode, size, a in part.symbols:
            prototype = PROTO.fullmatch(actual.get(sym,"")) or inputs.get(sym)
            off = a - part.base
            current, edges = evidence(decoders[mode], part.data[off:off+size], a, targets, return_bits(prototype), sym in padding)
            observed[sym] = current
            for callee, bits in edges.items():
                callers[callee].append((sym,bits))
    queue = deque(observed)
    while queue:
        sym = queue.popleft()
        for caller, bits in callers[sym]:
            new = observed[sym] & bits & ~observed[caller]
            if new:
                observed[caller] |= new
                queue.append(caller)
    return observed, actual

def build(region, jobs, frame_inputs):
    src = ROOT/"build/m2c-stackargs"/region
    out = ROOT/"build"/("m2c-arity-frames" if frame_inputs else "m2c-arity")/region
    out.mkdir(exist_ok=True, parents=True)
    paths = sorted(src.glob("*.s"))
    masks, actual = scan(region, paths, frame_inputs)
    (out/"register-inputs.json").write_text(json.dumps(masks,sort_keys=True))
    known = {r["symbol"] for r in match_rows() if r["region"]==region}
    tasks = []
    modified = {}
    for listing in paths:
        lines = listing.with_suffix(".h").read_text().splitlines()
        changed = set()
        for i, line in enumerate(lines):
            proto = PROTO.fullmatch(line)
            if not proto or proto[2] not in masks or proto[3]:
                continue
            ret, name, _, raw = proto.groups()
            params = [] if raw=="void" or not raw else [t.strip() for t in raw.split(",")]
            if len(params)>4 or any(re.search(r"\b(?:f64|s64|u64)\b|\.\.\.",t) for t in params):
                continue
            count = masks[name].bit_length()
            if count == len(params):
                continue
            if count > len(params) and (not frame_inputs or masks[name] != (1 << count) - 1):
                continue
            proven = PROTO.fullmatch(actual.get(name, ""))
            if proven:
                raw_proven = proven[4]
                width = 0 if raw_proven=="void" or not raw_proven else len(raw_proven.split(","))
                if width != count:
                    continue
            new_params = (params + ["s32"] * count)[:count]
            lines[i] = ret + name + "(" + (", ".join(new_params) or "void") + ");"
            modified[name] = (len(params),count)
            changed.add(name)
        if not changed:
            continue
        blocks = [f[0] for f in FUNCTION.finditer(listing.read_text()) if f[1] not in known and any(n in changed for n in re.findall(r"\bfunc_\w+", f[0]))]
        if not blocks:
            continue
        dest = out/listing.name
        asm = ".syntax unified\n.text\n" + "\n\n".join(blocks) + "\n"
        header = "\n".join(lines) + "\n"
        if not dest.is_file() or dest.read_text()!=asm or not dest.with_suffix(".h").is_file() or dest.with_suffix(".h").read_text()!=header:
            dest.write_text(asm)
            dest.with_suffix(".h").write_text(header)
            dest.with_suffix(".c").unlink(missing_ok=True)
        tasks.append(dest)
    print(len(modified), "revised function signatures", Counter(modified.values()), len(tasks), "units", flush=True)
    with ThreadPoolExecutor(jobs) as pool:
        for i,_ in enumerate(pool.map(decompile,tasks),1):
            if i%25==0 or i==len(tasks):
                print(i, "/", len(tasks), flush=True)

if __name__ == "__main__":
    ap=argparse.ArgumentParser()
    ap.add_argument("region", choices=("usa","eur"))
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--frame-inputs", action="store_true", help="recognize r3 alignment saves and add missing register arguments")
    args=ap.parse_args()
    build(args.region,args.jobs,args.frame_inputs)
