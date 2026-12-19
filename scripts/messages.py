#!/usr/bin/env python3
"""Print the game's texts by the message ids the code uses.

    python scripts/messages.py 0x140192 0x1401bb      these messages
    python scripts/messages.py 0x140151-0x140173      a range
    python scripts/messages.py bank 0x14              a whole bank
    python scripts/messages.py find "speed"           search every bank
    python scripts/messages.py banks                  bank numbers and files

GetMessageString(banks, id) takes id = bank << 16 | index; the banks are the
BMG files of gMessageBankFileNames (docs/engine.md "Message text and banks").
The texts are read from the ROM: --rom FILE, else orig/usa/game.nds.

Tags are shown as {...}: {0}-{16} is the argument put in by SetMessageArg,
{c4} sets the text colour (0 is normal), anything else is {group:kind:data}.
The colour tags are left out unless --colors is given.
"""
import os
import re
import struct
import sys

BANKS = [
    'MesgCommonW', 'MesgMainMenuW', 'MesgMainMenuB', 'MesgStudioW', 'MesgStudioB',
    'MesgShopW', 'MesgShopB', 'MesgCenterW', 'MesgCompanyW', 'MesgShipW',
    'MesgGTHW', 'MesgGTHB', 'MesgRTHW', 'MesgRTHB', 'MesgGTGEW', 'MesgGTGEB',
    'MesgGTOEW', 'MesgGTOEB', 'MesgGTSEW', 'MesgGTSEB', 'MesgGTCEW', 'MesgGTCEB',
    'MesgRTEW', 'MesgRTEB', 'MesgFactoryW', 'MesgEventW', 'MesgMTHW', 'MesgMTHB',
    'MesgShipB', 'MesgGName', 'MesgRName', 'MesgMName', 'MesgBCode', 'MesgBrowser',
    'MesgHouseW', 'MesgEvent00', 'MesgEvent01', 'MesgEvent02', 'MesgEvent03',
    'MesgEvent04', 'MesgEvent10', 'MesgEvent11', 'MesgEvent12', 'MesgEvent13',
    'MesgEvent14', 'MesgEvent20', 'MesgEvent21', 'MesgEvent22', 'MesgEvent23',
    'MesgEvent24', 'MesgEvent30', 'MesgEvent60', 'MesgGTBW', 'MesgGTBB', 'MesgCName',
    'MesgBName', 'MesgGPOb', 'MesgOData', 'MesgStaff', 'MesgEventDemo', 'MesgTitle',
]


class Rom:
    """The files of a DS ROM by path."""

    def __init__(self, path):
        with open(path, 'rb') as f:
            self.data = f.read()
        self.names, _, self.offsets, _ = struct.unpack_from('<IIII', self.data, 0x40)
        self.files = {}
        self._walk(0xf000, '')

    def _walk(self, directory, prefix):
        at, number, _ = struct.unpack_from('<IHH', self.data, self.names + (directory & 0xfff) * 8)
        p = self.names + at
        while self.data[p]:
            length = self.data[p]
            name = self.data[p + 1:p + 1 + (length & 0x7f)].decode('latin-1')
            p += 1 + (length & 0x7f)
            if length & 0x80:
                self._walk(struct.unpack_from('<H', self.data, p)[0], prefix + name + '/')
                p += 2
            else:
                self.files[prefix + name] = number
                number += 1

    def read(self, path):
        start, end = struct.unpack_from('<II', self.data, self.offsets + self.files[path] * 8)
        return self.data[start:end]


def default_rom():
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    return os.path.join(root, 'orig', 'usa', 'game.nds')


def decode(raw, colors=False):
    """One message: bytes from its offset in DAT1 (the end is a NUL outside a tag)."""
    out, text, p = [], bytearray(), 0

    def flush():
        out.append(text.decode('utf-8', 'replace'))
        text.clear()

    while p < len(raw) and raw[p]:
        if raw[p] != 0x1a:
            text.append(raw[p])
            p += 1
            continue
        length = max(raw[p + 1], 5)
        group, kind = raw[p + 2], raw[p + 3] | raw[p + 4] << 8
        data = raw[p + 5:p + length]
        p += length
        flush()
        if group == 0xfe:
            out.append('{%d}' % kind)
        elif group == 0xff:
            if colors:
                out.append('{c%d}' % data[0])
        else:
            out.append('{%d:%d%s}' % (group, kind, ':' + data.hex() if data else ''))
    flush()
    return ''.join(out)


def load_bank(rom, bank, colors=False):
    """The messages of a bank, by index."""
    data = rom.read(f'E/Data/{BANKS[bank]}.bmg')
    sections, p = {}, 0x20
    while p + 8 <= len(data):
        size, = struct.unpack_from('<I', data, p + 4)
        sections[data[p:p + 4]] = p + 8
        p += max(size, 8)
    info, strings = sections[b'INF1'], sections[b'DAT1']
    count, size = struct.unpack_from('<HH', data, info)
    starts = [struct.unpack_from('<I', data, info + 8 + i * size)[0] for i in range(count)]
    return [decode(data[strings + s:], colors) for s in starts]


def main(argv):
    colors = '--colors' in argv
    argv = [a for a in argv if a != '--colors']
    rom_path = default_rom()
    if '--rom' in argv:
        i = argv.index('--rom')
        rom_path = argv[i + 1]
        del argv[i:i + 2]
    if not argv:
        print(__doc__)
        return 1
    sys.stdout.reconfigure(encoding='utf-8')
    if argv[0] == 'banks':
        for i, name in enumerate(BANKS):
            print(f'{i:#04x} {name}.bmg')
        return 0
    rom = Rom(rom_path)

    def show(bank, index, message):
        print(f'{bank << 16 | index:#08x} {message!r}')

    if argv[0] == 'bank':
        for bank in argv[1:]:
            for i, message in enumerate(load_bank(rom, int(bank, 0), colors)):
                show(int(bank, 0), i, message)
        return 0
    if argv[0] == 'find':
        for bank in range(len(BANKS)):
            for i, message in enumerate(load_bank(rom, bank, colors)):
                if re.search(argv[1], message, re.I):
                    show(bank, i, message)
        return 0
    for arg in argv:
        low, _, high = arg.partition('-')
        low, high = int(low, 0), int(high or low, 0)
        messages = load_bank(rom, low >> 16, colors)
        for i in range(low & 0xffff, min(high & 0xffff, len(messages) - 1) + 1):
            show(low >> 16, i, messages[i])
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
