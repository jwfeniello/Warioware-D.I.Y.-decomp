"""Reserve the DS address space inside the port's executable.

The game's code, data and pointers assume DS addresses (main memory at
0x02000000, I/O at 0x04000000, VRAM at 0x06000000, ...). Windows puts thread
stacks and heaps in that range before any of our code runs, so instead the
executable itself claims it: two uninitialised sections are appended so the
image spans 0x01ff8000-0x0a010000 (through the GBA slot) (the image base stays at 0x00400000).

    python port/pe_reserve.py build/port/wwdiy.exe
"""
import struct
import sys

DS_LO, DS_HI = 0x01ff8000, 0x0a010000
SCN_UNINIT, SCN_EXEC, SCN_READ, SCN_WRITE = 0x80, 0x20000000, 0x40000000, 0x80000000


def reserve(path):
    b = bytearray(open(path, 'rb').read())
    pe = struct.unpack_from('<I', b, 0x3c)[0]
    nsec, = struct.unpack_from('<H', b, pe + 6)
    optsz, = struct.unpack_from('<H', b, pe + 20)
    opt = pe + 24
    if struct.unpack_from('<H', b, opt)[0] != 0x10b:
        sys.exit('expected a 32-bit PE')
    base, = struct.unpack_from('<I', b, opt + 28)
    size_image, size_headers = struct.unpack_from('<II', b, opt + 56)
    table = opt + optsz
    names = [bytes(b[table + 40 * i:table + 40 * i + 8]).rstrip(b'\0') for i in range(nsec)]
    if b'.ds' in names:
        return
    end = table + 40 * nsec
    raw = [struct.unpack_from('<I', b, table + 40 * i + 20)[0] for i in range(nsec)]
    if end + 80 > min(r for r in raw if r) or end + 80 > size_headers:
        sys.exit('no room for two more section headers')
    if base + size_image > DS_LO:
        sys.exit(f'image too large: ends at {base + size_image:#x}')
    added = []
    if base + size_image < DS_LO:
        added.append((b'.dspad', size_image, DS_LO - base - size_image, SCN_UNINIT | SCN_READ))
    added.append((b'.ds', DS_LO - base, DS_HI - DS_LO, SCN_UNINIT | SCN_READ | SCN_WRITE | SCN_EXEC))
    for name, va, vsize, flags in added:
        struct.pack_into('<8sIIIIIIHHI', b, end, name, vsize, va, 0, 0, 0, 0, 0, 0, flags)
        end += 40
    struct.pack_into('<H', b, pe + 6, nsec + len(added))
    struct.pack_into('<I', b, opt + 56, DS_HI - base)
    dll, = struct.unpack_from('<H', b, opt + 70)
    struct.pack_into('<H', b, opt + 70, dll & ~0x40)  # fixed base (no ASLR)
    open(path, 'wb').write(b)


if __name__ == '__main__':
    reserve(sys.argv[1])
