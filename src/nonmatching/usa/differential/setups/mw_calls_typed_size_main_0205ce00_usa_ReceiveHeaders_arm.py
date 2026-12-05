import struct
from unicorn.arm_const import UC_ARM_REG_R0

S = 0x30000000
DATA = 0x30002000
B1 = 0x30003000
B2 = 0x30003100


def setup(run, rng, put):
    run.u.reg_write(UC_ARM_REG_R0, S)
    status = rng.choice([100, 101, 199, 200, 204, 301, 302, 399, 404, rng.randrange(-500, 1000)])

    def w(off, value):
        put(S + off, struct.pack("<i", value))

    w(0x0C, rng.choice([3, 4, rng.randrange(8)]))
    w(0x18, 0x30004000)
    w(0x114, status)
    w(0x194, rng.randrange(2))
    w(0xA0, DATA)
    w(0x11C, rng.randrange(8))
    w(0xA8, rng.choice([0, 40, 50, rng.randrange(80)]))
    w(0x130, rng.choice([0, 10, 11, rng.randrange(20)]))
    w(0x17C, rng.randrange(2))
    w(0x128, rng.choice([0, 5]))
    put(DATA, bytes(rng.randrange(32, 127) for _ in range(64)))
    # Location / Content-Length shaped text: a value at +9 and digits at +16.
    put(B1, b"Location:  /abc 123\r\n\0" + bytes(16))
    digits = rng.choice([b"2147483647", b"2147483648", b"999", b"12345678901", b"0"])
    put(B2, b"Location: http:/" + digits + rng.choice([b"\r", b"\n", b" ", b"\0"]) + b"\0" * 8)


returns = {
    0x20511FC: lambda r: 0 if r.random() < 0.1 else 0x30005000,
    0x20576AC: lambda r: r.choice([0, 0, 0, 1, 2, 2, 3]),
    0x2056F1C: lambda r: 0 if r.random() < 0.15 else 1,
    0x205756C: lambda r: 0 if r.random() < 0.15 else 1,
    0x20AB684: lambda r: r.choice([-1, 0, 0, 1]),
    0x20AB7B4: lambda r: r.choice([0, B1, B2, DATA + 8]),
    0x20AB40C: lambda r: r.choice([3, 10, 10, r.randrange(12)]),
    0x20505E4: lambda r: 0 if r.random() < 0.2 else 0x30006000,
}
