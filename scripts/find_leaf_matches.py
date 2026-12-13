"""Recover straight-line ARM/Thumb C candidates, then retain exact compiler matches."""
import collections
import re
from pathlib import Path
import capstone
from modules import ROOT, modules
from verify import compile_c, functions_in_object, HEADER
import csv

REG = r"(?:r[0-9]+|ip|lr)"
VALUES = {"add": "+", "sub": "-", "and": "&", "orr": "|", "eor": "^", "mul": "*"}
TYPES = {"": "u32", "b": "u8", "h": "u16", "sb": "s8", "sh": "s16"}
ENGINES = {mode: capstone.Cs(capstone.CS_ARCH_ARM, arch) for mode, arch in
           (("arm", capstone.CS_MODE_ARM), ("thumb", capstone.CS_MODE_THUMB))}

class Unsupported(Exception):
    pass

def lift(module, mode, size, address):
    start = address - module.base
    if size > 256 or start < 0:
        raise Unsupported
    data = module.data[start:start + size]
    regs, inputs, lines = {}, set(), []
    writes = False
    def value(arg):
        if arg.startswith("#"):
            n = int(arg[1:], 0)
            return (str(n) if -10 <= n < 10 else hex(n)) + "u"
        if arg in regs:
            return regs[arg]
        if arg in ("r0", "r1", "r2", "r3"):
            i = int(arg[1])
            inputs.add(i)
            return ("arg" + str(i))
        raise Unsupported

    def expr(op):
        parts = op.split(", ")
        val = value(parts[0])
        if len(parts) == 2:
            shift, count = parts[1].split(" ")
            return shifted(shift, val, count)
        if len(parts) != 1:
            raise Unsupported
        return val

    def shifted(shift, val, count):
        op = {"lsl": "<<", "lsr": ">>", "asr": ">>"}.get(shift)
        if not op or not count.startswith("#") or not 0 <= int(count[1:], 0) < 32:
            raise Unsupported
        if shift == "asr":
            val = "(s32)" + val
        return f"({val} {op} {int(count[1:], 0)})"

    def assign(reg, expression):
        if not re.fullmatch(REG, reg):
            raise Unsupported
        name = "v" + str(len(lines))
        lines.append(f"u32 {name} = {expression};")
        regs[reg] = name

    for ins in ENGINES[mode].disasm(data, address):
        mnemonic, operands = ins.mnemonic, ins.op_str
        if mnemonic == "bx" and operands == "lr":
            break
        if mode == "thumb" and mnemonic in ("movs","adds","subs","ands","orrs","eors","lsls","lsrs","asrs","muls","mvns","bics"):
            mnemonic = mnemonic[:-1]
        mem = re.fullmatch(r"(ldr|str)(sb|sh|b|h)?", mnemonic)
        if mem:
            m = re.fullmatch(r"("+REG+r"), \[("+REG+r"|pc)(?:, ([^\]]+))?\]", operands)
            if not m:
                raise Unsupported
            reg, base, offset = m.groups()
            typ = TYPES[mem[2] or ""]
            if base == "pc":
                if mem[1] != "ldr" or typ != "u32" or (offset and not offset.startswith("#")):
                    raise Unsupported
                pos = ((ins.address + (8 if mode == "arm" else 4)) & ~3) + int((offset or "#0")[1:], 0) - module.base
                if not 0 <= pos <= len(module.data) - 4:
                    raise Unsupported
                regs[reg] = hex(int.from_bytes(module.data[pos:pos + 4], "little")) + "u"
                continue
            p = value(base)
            if offset:
                p = f"({p} + {expr(offset)})"
            deref = f"*(volatile {typ} *){p}"
            if mem[1] == "ldr":
                assign(reg, deref)
            else:
                lines.append(f"{deref} = {value(reg)};")
                writes = True
            continue
        ops = operands.split(", ")
        dst = ops[0]
        if mnemonic in ("mov", "mvn"):
            rhs = expr(", ".join(ops[1:]))
            regs[dst] = ("(~" + rhs + ")") if mnemonic == "mvn" else rhs
        elif mnemonic in ("lsl", "lsr", "asr"):
            regs[dst] = shifted(mnemonic, value(ops[-2]), ops[-1])
        elif mnemonic in (*VALUES, "bic", "rsb"):
            if len(ops) == 2:
                ops.insert(1, dst)
            a, b = value(ops[1]), expr(", ".join(ops[2:]))
            if mnemonic == "bic":
                expression = f"({a} & ~{b})"
            elif mnemonic == "rsb":
                expression = f"({b} - {a})"
            else:
                expression = f"({a} {VALUES[mnemonic]} {b})"
            regs[dst] = expression
        else:
            raise Unsupported
    else:
        raise Unsupported
    result = regs.get("r0")
    if result:
        lines.append("return " + result + ";")
    elif not writes and lines:
        raise Unsupported
    # A bare return is ABI-ambiguous. Track these stubs separately.
    params = ["u32 arg" + str(i) for i in range(max(inputs, default=-1) + 1)]
    return ("u32" if result else "void") + " NAME(" + (", ".join(params) or "void") + ")\n{\n" + "".join("    "+s+"\n" for s in lines) + "}"

def main():
    tmp = ROOT / "build/candidates"
    tmp.mkdir(parents=True, exist_ok=True)
    defs = collections.defaultdict(dict)
    targets = []
    for region in ("usa", "eur"):
        for module in modules(region):
            for sym, mode, size, address in module.symbols:
                try:
                    body = lift(module, mode, size, address)
                except (Unsupported, ValueError):
                    continue
                name = defs[mode].setdefault(body, f"{module.name}_{address:08x}_{region}")
                off = address - module.base
                targets.append((region, module.name, sym, address, mode, module.data[off:off+size], name))
    compiled = {}
    for mode, bodies in defs.items():
        path = tmp / (mode + ".c")
        path.write_text(HEADER + "\n\n".join(b.replace("NAME", n) for b,n in bodies.items()))
        compiled.update(functions_in_object(compile_c(path, mode, path.with_suffix(".o"))))
    rows = []
    accepted = set()
    for region, module, sym, address, mode, data, name in targets:
        if compiled.get(name) == data:
            rows.append((region, module, sym, hex(address), mode, len(data), name))
            accepted.add(name)
    for mode, bodies in defs.items():
        path = ROOT / "src" / ("leaf_" + mode + ".c")
        path.write_text(HEADER + "\n\n".join(b.replace("NAME", n) for b,n in bodies.items() if n in accepted) + "\n")
    with (ROOT / "data/matches" / "leaf_matches.tsv").open("w", newline="") as f:
        out = csv.writer(f, delimiter="\t")
        out.writerow(("region","module","symbol","address","mode","size","implementation"))
        out.writerows(rows)
    print(len(accepted), "C implementations", len(rows), "regional instances")

if __name__ == "__main__":
    main()
