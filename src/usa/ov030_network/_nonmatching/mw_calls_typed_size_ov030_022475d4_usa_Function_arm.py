import struct

OBJ, REQ, RESP, STR, NODES = 0x30000000, 0x30001000, 0x30002000, 0x30004000, 0x30005000


def w(put, addr, *vals):
    put(addr, struct.pack("<%dI" % len(vals), *[v & 0xFFFFFFFF for v in vals]))


def setup(run, rng, put):
    # Loop flag: zero keeps the worker loop running.
    w(put, 0x2255854, 0x02247498, 0x02247574)  # alloc and free hooks
    w(put, 0x2255860, 0 if rng.random() < 0.75 else 1)
    w(put, OBJ + 8, rng.choice([0, 1, 5, -1]) if rng.random() < 0.9 else rng.getrandbits(32))
    w(put, OBJ + 0xC, REQ)
    put(STR, b"abc=def&x\0name\0value&v\0" + bytes(40))
    n = rng.randrange(4)
    nodes = [NODES + i * 0x40 for i in range(n)]
    for i, a in enumerate(nodes):
        w(put, a, nodes[-1], nodes[i + 1] if i + 1 < n else 0, STR + 14, STR + 19,
          rng.choice([0, 0, 5]), rng.choice([0, 1]))
    head = nodes[0] if nodes else 0
    w(put, REQ + 4, 0 if rng.random() < 0.9 else 1)
    w(put, REQ + 8, rng.randrange(2))
    w(put, REQ + 0xC, rng.randrange(6, 14))
    w(put, REQ + 0x10, rng.randrange(0, 8))
    w(put, REQ + 0x20, rng.getrandbits(32))
    w(put, REQ + 0x24, STR)
    w(put, REQ + 0x28, rng.choice([80, 443]))
    w(put, REQ + 0x2C, rng.getrandbits(32))
    w(put, REQ + 0x30, RESP)
    w(put, REQ + 0x34, 0)
    w(put, REQ + 0x38, head)
    w(put, REQ + 0x3C, 0x02246ACC)
    w(put, REQ + 0x40, rng.choice([0, 1, 1, 2, 3]))
    # Response header buffer: CRLFCRLF at a random spot.
    hdr = bytearray(rng.randrange(256) for _ in range(0x400))
    for i in range(len(hdr)):
        if hdr[i] in (0xD, 0xA):
            hdr[i] = 0x41
    if rng.random() < 0.9:
        k = rng.randrange(4, 24)
        hdr[k - 4:k] = b"\r\n\r\n"
    w(put, RESP, 0, 0, 0, 0, 0, 0, 0, 0)
    put(RESP + 0x20, bytes(hdr))
    g = bytearray(b"HTTP/1.1 200 OK\r\n5\r\n;x\r\n" + bytes(0x40))
    if rng.random() < 0.1:
        g[8] = 0x41
    if rng.random() < 0.5:
        g[0:12] = b"5\r\nabc;ef\r\n\0"
    put(0x2256294, bytes(g))


def pick(*xs):
    return lambda r: r.choice(xs)


returns = {
    0x2245F3C: lambda r: 0 if r.random() < 0.1 else OBJ,
    0x2246CA0: pick(0, 7, 7, 7, 9),
    0x207AD60: pick(0, 1, 1, 1),
    0x2247090: pick(0, 0, -1),
    0x2247010: pick(3, 3, 3, -1),
    0x22470DC: pick(0, 0, 0, -1),
    0x2247280: pick(0, 3, 3, 9),
    0x2247358: lambda r: 1 if r.random() < 0.97 else r.choice([0, -1]),
    0x2245B94: lambda r: 0 if r.random() < 0.7 else NODES,
    0x22488D4: pick(1, 2),
    0x2248B4C: pick(0, 3),
    0x224893C: pick(0, 1, 3),
    0x22471A4: pick(1, 1, 1, 0, -1),
    0x2247158: lambda r: 1 if r.random() < 0.995 else r.choice([0, -1]),
    0x2246354: pick(1, 1, 1, 0),
    0x2247218: pick(0, 0, 0, 1),
    0x2248AB4: pick(0, 5, 12, 200, -1),
    0x2246144: pick(0, 0, -1),
    0x2246DB0: pick(0, -1, -1, 3, 3, 5, 0x500),
    0x2246284: pick(0, 1),
    0x224647C: pick(-1, 0, 2, 5, 5),
    0x2246440: pick(0, 0, 1),
    0x2246454: pick(-1, 0, 4, 4),
    0x224740C: pick(1, 1, 0),
    0x22489CC: pick(-1, 0, 3, 3),
}
