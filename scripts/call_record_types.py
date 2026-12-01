"""Propagate pointee layouts from the concrete arguments and results of direct calls."""
from collections import defaultdict
from typed_members import infer, receiver


def inferred_signatures(parts, wanted=None):
    observations = defaultdict(lambda: defaultdict(set))
    dependencies = set()
    shared = {a: sym for name in ("main", "itcm", "dtcm")
              for sym, _, _, a in parts[name].symbols}
    for name, part in parts.items():
        if wanted and name not in (*wanted, "main", "itcm", "dtcm"):
            continue
        targets = shared | {a: sym for sym, _, _, a in part.symbols}
        for sym, mode, size, address in part.symbols:
            off = address - part.base
            links = set()
            direct = infer(part.data[off:off + size], address, mode, targets, links)
            def global_path(path):
                head, *rest = path
                root = (sym, head) if isinstance(head, int) else (head, -1)
                return root, tuple(rest)
            for path, fields in direct.items():
                root, rest = global_path(path)
                observations[root][rest].update(fields)
            for called, param, (path, delta) in links:
                actual, rest = global_path(path)
                if 0 <= delta <= 0x100000:
                    dependencies.add((actual, rest, delta, (called or sym, param)))
    # Copy observations on a callee's parameter into the corresponding
    # caller object, accounting for interior pointers. Snapshot each round
    # so the inferred result is independent of module and traversal order.
    for _ in range(2):
        pending = defaultdict(lambda: defaultdict(set))
        for actual, rest, offset, formal in dependencies:
            fields = observations.get(formal)
            if not fields or actual == formal:
                continue
            for path, entries in fields.items():
                if len(rest) + len(path) > 2:
                    continue
                dest = rest + ((path[0] + offset,) + path[1:] if path else ())
                if len(entries) > 160:
                    continue
                additions = ((delta + (0 if path else offset), kind, width, stride)
                             for delta, kind, width, stride in entries)
                pending[actual][dest].update(e for e in additions if e[0] <= 0x100000)
        for root, paths in pending.items():
            for path, entries in paths.items():
                observations[root][path].update(entries)
    specs = defaultdict(dict)
    for (sym, index), paths in observations.items():
        if () not in paths:
            continue
        # Rebase paths under a common local root for the nested record builder.
        name = sym + ("_result" if index == -1 else "_arg" + str(index))
        rec = receiver(name, (), paths)
        if rec and rec[0] != "void *":
            specs[sym][index] = rec
    return specs
