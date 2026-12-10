"""Minimal reader/rewriter for the i386 COFF objects zig/clang produce.

Used by build.py to point a library object's globals at their DS addresses
(by renaming the symbol to an undefined `_target_XXXXXXXX`) and to give the
runtime a linkable name for static functions it needs to reach.
"""
import struct

SYM_SIZE = 18
EXTERNAL, STATIC = 2, 3


class Symbol:
    __slots__ = ('index', 'name', 'value', 'section', 'type', 'storage', 'aux', 'raw_aux')

    def is_function(self):
        return (self.type >> 4) == 2


class Coff:
    def __init__(self, data):
        self.data = bytearray(data)
        (self.machine, self.nsec, _, self.symptr, self.nsym, self.optsz, _) = struct.unpack_from('<HHIIIHH', data, 0)
        if self.machine != 0x14c:
            raise ValueError('not an i386 COFF object')
        self.sections = []
        for i in range(self.nsec):
            off = 20 + self.optsz + 40 * i
            name = bytes(data[off:off + 8]).rstrip(b'\0')
            flags, = struct.unpack_from('<I', data, off + 36)
            self.sections.append((name, flags))
        strtab = self.symptr + SYM_SIZE * self.nsym
        size, = struct.unpack_from('<I', data, strtab)
        self.strings = bytearray(data[strtab:strtab + size])
        self.symbols = []
        i = 0
        while i < self.nsym:
            off = self.symptr + SYM_SIZE * i
            s = Symbol()
            s.index = i
            raw = data[off:off + 8]
            if raw[:4] == b'\0\0\0\0':
                p, = struct.unpack_from('<I', raw, 4)
                s.name = bytes(self.strings[p:self.strings.index(b'\0', p)]).decode('latin-1')
            else:
                s.name = bytes(raw).rstrip(b'\0').decode('latin-1')
            s.value, s.section, s.type, s.storage, s.aux = struct.unpack_from('<IhHBB', data, off + 8)
            self.symbols.append(s)
            i += 1 + s.aux
        self.by_name = {s.name: s for s in self.symbols}
        # COMDAT selection per section (from the section symbol's aux record).
        self.selection = {}
        for s in self.symbols:
            if s.storage == STATIC and s.aux and s.section > 0 and s.value == 0 and s.name.startswith('.'):
                aux = self.symptr + SYM_SIZE * (s.index + 1)
                self.selection.setdefault(s.section, data[aux + 14])

    def section_flags(self, symbol):
        if symbol.section <= 0:
            return 0
        return self.sections[symbol.section - 1][1]

    def mergeable(self, symbol):
        """True if the linker itself merges duplicates of this symbol's section."""
        flags = self.section_flags(symbol)
        return bool(flags & 0x1000) and self.selection.get(symbol.section, 0) not in (0, 1)

    def is_code(self, symbol):
        return bool(self.section_flags(symbol) & 0x20)

    def _write_name(self, off, name):
        b = name.encode('latin-1')
        if len(b) <= 8:
            self.data[off:off + 8] = b.ljust(8, b'\0')
        else:
            p = len(self.strings)
            self.strings += b + b'\0'
            struct.pack_into('<II', self.data, off, 0, p)

    def make_undefined(self, symbol, name):
        """Turn `symbol` into an undefined external called `name`."""
        off = self.symptr + SYM_SIZE * symbol.index
        self._write_name(off, name)
        # value 0, section 0 (undefined), keep type, external, no aux
        struct.pack_into('<IhHBB', self.data, off + 8, 0, 0, symbol.type, EXTERNAL, symbol.aux)
        if symbol.aux:  # blank aux records (section definitions) so the linker ignores them
            for k in range(symbol.aux):
                a = off + SYM_SIZE * (k + 1)
                self.data[a:a + SYM_SIZE] = bytes(SYM_SIZE)
        symbol.name, symbol.section, symbol.storage = name, 0, EXTERNAL

    def make_external(self, symbol, name):
        """Give a defined (possibly static) symbol a global name."""
        off = self.symptr + SYM_SIZE * symbol.index
        self._write_name(off, name)
        self.data[off + 16] = EXTERNAL
        symbol.name, symbol.storage = name, EXTERNAL

    def save(self):
        strtab = self.symptr + SYM_SIZE * self.nsym
        struct.pack_into('<I', self.strings, 0, len(self.strings))
        return bytes(self.data[:strtab]) + bytes(self.strings)

    def undefined(self):
        return [s for s in self.symbols if s.section == 0 and s.storage == EXTERNAL and s.value == 0]

    def defined_globals(self):
        return [s for s in self.symbols if s.section > 0 and s.storage == EXTERNAL]
