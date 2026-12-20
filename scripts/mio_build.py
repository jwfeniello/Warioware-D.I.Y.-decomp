#!/usr/bin/env python3
"""Build a WarioWare: D.I.Y. .mio file (game, record, comic) from pictures, music and text.

    python scripts/mio_build.py FOLDER [FOLDER ...] [-o OUT.mio or OUTDIR]

A FOLDER is laid out as scripts/mio_dump.py writes it, so a dumped creation can
be edited and built again, and a new one can be written from nothing:

    game    info.txt, rules.txt, background.png (192x128),
            objects/NN Name/artA_frameF.png (16x16, 32x32, 48x48 or 64x64),
            music.txt or music.mid, preview.png (96x64; drawn when missing)
    record  info.txt, music.txt or music.mid
    comic   info.txt, panel1.png .. panel4.png (192x128)

Only info.txt is required, with at least a Title. Pictures get the nearest of
the game's 14 colours; see-through pixels stay empty. music.txt is used when
both music files are there. docs/mio_build.md describes the text files and
test_mio_games/source holds three whole games. The format itself is in docs/mio_format.md.
"""
import datetime
import glob
import os
import random
import re
import struct
import sys
import zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import diy_music  # noqa: E402
import mio_dump as fmt  # noqa: E402

PALETTE = fmt.DEFAULT_PALETTE
MAX_BLOCKS = 256
STAGE = (192, 128)
# The editor only makes the first two. An untimed game has no bomb and goes on
# until it is won or lost (MICROGAME_LENGTH_UNTIMED, IsMicrogameTimeUp).
LENGTHS = ['short', 'long', 'untimed']


class BuildError(Exception):
    pass


def warn(message):
    print(f'  note: {message}')


# ---- Pictures ----------------------------------------------------------------

def read_png(path):
    """(width, height, rows of (r, g, b, a)) of a PNG that is not interlaced."""
    data = open(path, 'rb').read()
    if data[:8] != b'\x89PNG\r\n\x1a\n':
        raise BuildError(f'{path} is not a PNG')
    pos, idat, palette, trns = 8, b'', b'', b''
    while pos < len(data):
        size, = struct.unpack_from('>I', data, pos)
        kind, body = data[pos + 4:pos + 8], data[pos + 8:pos + 8 + size]
        pos += size + 12
        if kind == b'IHDR':
            width, height, depth, color, _, _, interlace = struct.unpack('>IIBBBBB', body)
        elif kind == b'PLTE':
            palette = body
        elif kind == b'tRNS':
            trns = body
        elif kind == b'IDAT':
            idat += body
    if interlace or depth == 16:
        raise BuildError(f'{path}: save it as a plain 8-bit PNG (not interlaced, not 16-bit)')
    if width > 1024 or height > 1024:
        raise BuildError(f'{path}: {width}x{height} is too large')
    channels = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[color]
    stride, step = (width * channels * depth + 7) // 8, max(1, channels * depth // 8)
    raw, last, rows = zlib.decompress(idat), bytearray(stride), []
    for y in range(height):
        start = y * (stride + 1)
        mode, line = raw[start], bytearray(raw[start + 1:start + 1 + stride])
        for i in range(stride):
            a = line[i - step] if i >= step else 0
            b, c = last[i], last[i - step] if i >= step else 0
            if mode == 1:
                line[i] = (line[i] + a) & 255
            elif mode == 2:
                line[i] = (line[i] + b) & 255
            elif mode == 3:
                line[i] = (line[i] + (a + b) // 2) & 255
            elif mode == 4:
                p = a + b - c
                near = min((abs(p - a), 0, a), (abs(p - b), 1, b), (abs(p - c), 2, c))[2]
                line[i] = (line[i] + near) & 255
        last = line
        values = line
        if depth < 8:
            mask = (1 << depth) - 1
            values = [line[x * depth // 8] >> (8 - depth - x * depth % 8) & mask for x in range(width)]
        row = []
        for x in range(width):
            v = values[x * channels:(x + 1) * channels]
            if color == 3:
                px = tuple(palette[v[0] * 3:v[0] * 3 + 3]) + (trns[v[0]] if v[0] < len(trns) else 255,)
            elif color in (0, 4):
                g = v[0] * 255 // ((1 << depth) - 1)
                clear = color == 0 and trns and struct.unpack('>H', trns)[0] == v[0]
                px = (g, g, g, v[1] if color == 4 else 0 if clear else 255)
            else:
                clear = color == 2 and trns and struct.unpack('>HHH', trns) == tuple(v)
                px = tuple(v[:3]) + (v[3] if color == 6 else 0 if clear else 255,)
            row.append(px)
        rows.append(row)
    return width, height, rows


def to_colors(rows):
    """Pixel values: the nearest of colours 1-14, 0 where the picture is see-through."""
    known = {}

    def nearest(px):
        if px not in known:
            known[px] = 0 if px[3] < 128 else min(
                range(1, 15), key=lambda i: sum((a - b) ** 2 for a, b in zip(px, PALETTE[i])))
        return known[px]
    return [[nearest(px) for px in row] for row in rows]


def read_picture(path, size):
    width, height, rows = read_png(path)
    if (width, height) != size:
        raise BuildError(f'{path} is {width}x{height}, it has to be {size[0]}x{size[1]}')
    return rows


def to_tiles(pixels):
    """4-bit 8x8 tiles in rows, the left pixel in the low half."""
    out = bytearray()
    for ty in range(0, len(pixels), 8):
        for tx in range(0, len(pixels[0]), 8):
            for y in range(ty, ty + 8):
                for x in range(tx, tx + 8, 2):
                    out.append(pixels[y][x] | pixels[y][x + 1] << 4)
    return bytes(out)


# ---- Text --------------------------------------------------------------------

GLYPHS = {shown: chr(code) for code, shown in fmt.GLYPHS.items()}


def encode(s, size, what):
    """A text field. The numbers and letters copies get ("Ball-2") become the
    game's own underlined ones; arrows and the star its own characters."""
    s = re.sub(r'-(1[0-5]|[1-9]|[A-D])$', lambda m: GLYPHS[m.group()], s)
    s = ''.join(GLYPHS.get(c, c) for c in s)
    b = s.encode('utf-8')
    if len(b) >= size:
        raise BuildError(f'{what} "{s}" is too long: {len(b)} bytes, at most {size - 1}')
    return b.ljust(size, b'\0')


def read_info(path):
    info = {}
    for line in open(path, encoding='utf-8-sig'):
        key, colon, value = line.partition(':')
        if colon and not line.startswith('#'):
            # mio_dump.py starts values in column 14; spaces after that belong to
            # the text (they place the lines of a description on the package).
            value = value.rstrip('\r\n')
            pad = 12 - len(key)
            info[key.strip().lower()] = value[pad:] if pad > 0 and value[:pad].isspace() else value.lstrip()
    if not info.get('title'):
        raise BuildError(f'{path} has no Title')
    return info


def fields(size, *entries):
    """Bytes holding (offset, width, value) bit fields. The 10-bit ones are signed."""
    v = 0
    for offset, width, number in entries:
        low, high = (-(1 << 9), 1 << 9) if width == 10 else (0, 1 << width)
        if not low <= number < high:
            raise BuildError(f'{number} is out of range')
        v |= (number & (1 << width) - 1) << offset
    return v.to_bytes(size, 'little')


# ---- Rules -------------------------------------------------------------------

QUOTED = re.compile(r'"([^"]*)"')
MARK = '(\x01\\d+\x02)'
OBJ = '(\x01\\d+\x02|object \\d+)'
NUM = r'([-+]?\d+)'
POINT = rf'\({NUM}, ?{NUM}\)'
AREA = rf'area {POINT}-{POINT}'
BESIDE = rf'{OBJ}(?: {POINT})?'
TIME = r'(\d+)-([1-4])'


def words(names):
    return '(' + '|'.join(re.escape(n) for n in sorted(names, key=len, reverse=True)) + ')'


SPEED = words(fmt.SPEEDS)
OVERLAP = words(fmt.OVERLAP)
ART = rf'art ([1-4]) and {words(fmt.PLAYBACK)}(?:, {SPEED})?'
ORIGIN = rf'(?P<from>{OBJ} {POINT}|{OBJ}|{POINT})'
AIM = '(?P<to>some direction|' + words(fmt.DIRECTIONS)[1:]
PACE = rf', (?P<speed>{SPEED})'


def step_number(beat, quarter):
    return (int(beat) - 1) * 4 + int(quarter) - 1


def first_match(text, patterns, what):
    for pattern, make in patterns:
        m = re.fullmatch(pattern, text)
        if m:
            return make(m)
    raise BuildError(f'{what} not understood: {text}')


def area(m, i, offset):
    return [(offset + 10 * k, 10, int(m[i + k])) for k in range(4)]


def art_action(m):
    playback = fmt.PLAYBACK.index(m[2])
    speed = fmt.SPEEDS.index(m[3]) if m[3] else 2 if playback else 0
    return fields(12, (0, 4, 4), (12, 8, int(m[1]) - 1), (20, 8, playback), (28, 8, speed))


class Rules:
    """rules.txt, in the wording of the editor as mio_dump.py prints it.

    objects: number (from 0) -> name, layer, art names, starts and AI;
    wins: group -> its win conditions, as saved."""

    def __init__(self, path):
        self.path, self.objects, self.wins, self.strings, self.order = path, {}, {}, [], []
        lines = open(path, encoding='utf-8-sig').read().splitlines() if os.path.exists(path) else []
        rest, current = [], None
        for n, line in enumerate(lines, 1):
            if not line.strip() or line.startswith('#'):
                continue
            line = QUOTED.sub(self.mark, line).rstrip()   # names may hold any words
            if line.startswith('Object '):
                current = self.object_line(n, line)
            else:
                rest.append((n, current if line[0] in ' \t' else None, line.strip()))
        self.names = {}
        for o, entry in self.objects.items():
            self.names.setdefault(entry['name'], []).append(o)
        rule = None
        for n, entry, line in rest:
            try:
                rule = self.line(entry, rule, line)
            except BuildError as e:
                self.fail(n, e)

    def object_line(self, n, line):
        m = re.fullmatch(rf'Object (\d+): {MARK}(?: \((.*)\))?', line)
        if not m:
            self.fail(n, f'write it as Object 1: "NAME", not {line}')
        o = int(m[1]) - 1
        if not 0 <= o < 15 or o in self.objects:
            self.fail(n, f'object {o + 1}: numbers are 1-15, each used once')
        layer = re.search(r'layer (\d+)', m[3] or '')
        self.objects[o] = {'name': self.string(m[2]), 'layer': int(layer[1]) if layer else 99,
                           'art': {}, 'painted': (0, 0), 'start': [None, None], 'ai': {}}
        return self.objects[o]

    def mark(self, m):
        self.strings.append(m[1])
        return f'\x01{len(self.strings) - 1}\x02'

    def string(self, mark):
        return self.strings[int(mark[1:-1])]

    def fail(self, n, why):
        why = re.sub(MARK, lambda m: f'"{self.string(m[1])}"', str(why))
        raise BuildError(f'{self.path}:{n}: {why}')

    def obj(self, s):
        if s.startswith('object '):
            o = int(s[7:]) - 1
            if o not in self.objects:
                raise BuildError(f'there is no {s}')
            return o
        found = self.names.get(self.string(s), [])
        if len(found) != 1:
            raise BuildError(f'{len(found)} objects are called {s}' + (', write "object N"' if found else ''))
        return found[0]

    def beside(self, m, i):
        """(object, x, y) of a position beside an object, which is kept around the stage's centre."""
        return self.obj(m[i]), 96 + int(m[i + 1] or 0), 64 + int(m[i + 2] or 0)

    def line(self, entry, rule, line):
        """Reads one line; returns the AI (triggers, actions) that actions below it belong to."""
        m = re.match(r'group ([1-6]): (.*)$', line)
        if m:
            tests = [re.fullmatch(rf'{OBJ} switch is (ON|OFF)', t) for t in m[2].split(' and ')]
            if not all(tests) or len(tests) > 6:
                raise BuildError(f'not a list of up to 6 switches: {m[2]}')
            self.wins[int(m[1]) - 1] = bytes((1 if t[2] == 'ON' else 2) | self.obj(t[1]) << 4 for t in tests)
            return None
        if entry is None:
            if re.match(r'(AI|Start|Art|Painted|-)', line):
                raise BuildError(f'indent this under its object: {line}')
            return None   # headings and remarks
        if line.startswith('- '):
            if rule is None:
                raise BuildError('an action without an AI line above it')
            if len(rule[1]) == 6:
                raise BuildError('an AI has at most 6 actions')
            rule[1].append(self.action(line[2:]))
            return rule
        m = re.match(r'AI ([1-5]): (.*)$', line)
        if m:
            if int(m[1]) in entry['ai']:
                raise BuildError(f'AI {m[1]} is there twice')
            tests = [] if m[2] == '(never)' else m[2].split(' & ')
            if len(tests) > 6:
                raise BuildError('an AI has at most 6 triggers')
            rule = entry['ai'][int(m[1])] = [self.trigger(t, entry) for t in tests], []
            return rule
        m = re.match(r'Start: (.*)$', line)
        if m:
            slot, data = self.start(m[1])
            if entry['start'][slot]:
                raise BuildError('this start is there twice')
            entry['start'][slot] = data
            return None
        m = re.match(rf'Art ([1-4]): {MARK}(?:, {SPEED}\b.*)?$', line)
        if m:
            entry['art'][int(m[1]) - 1] = self.string(m[2]), fmt.SPEEDS.index(m[3]) if m[3] else 2
            return None
        m = re.match(rf'Painted at: {POINT}', line)
        if m:
            entry['painted'] = int(m[1]), int(m[2])
            return None
        raise BuildError(f'not understood: {line}')

    def trigger(self, t, entry):
        def me(mark):
            if self.objects[self.obj(mark)] is not entry:
                raise BuildError(f'an object can only test this of itself: {t}')

        def tapped(m):
            me(m[1])
            return fields(8, (0, 4, 1))

        def contact(mode):
            def make(m):
                me(m[1])
                if m[2]:
                    return fields(8, (0, 4, 3), (4, 2, mode), (6, 4, self.obj(m[2])))
                return fields(8, (0, 4, 3), (4, 2, mode), (50, 2, 1), *area(m, 3, 10))
            return make

        def switch(m):
            test = fmt.SWITCH_TESTS.index(re.sub(OBJ, '{}', m[0]))
            return fields(8, (0, 4, 4), (12, 4, self.obj(m[1])), (16, 8, test))

        def time_range(m):
            return fields(8, (0, 4, 2), (4, 8, 1), (12, 8, step_number(m[1], m[2])), (20, 8, step_number(m[3], m[4])))

        def has_art(m):
            me(m[1])
            return fields(8, (0, 4, 5), (12, 8, int(m[2]) - 1))

        return first_match(t, [
            (rf'when {OBJ} is tapped', tapped),
            (r'when the stage is tapped', lambda m: fields(8, (0, 4, 1), (4, 2, 1))),
            (rf'when time {TIME} is hit', lambda m: fields(8, (0, 4, 2), (12, 8, step_number(m[1], m[2])))),
            (rf'when a time from {TIME} to {TIME} is hit', time_range),
            (rf'when {OBJ} touches (?:{OBJ}|{AREA})', contact(0)),
            (rf'while {OBJ} overlaps (?:{OBJ}|{AREA})', contact(1)),
            (rf'(?:when(?=.* turns )|while(?=.* is )) {OBJ} switch (?:turns|is) (?:ON|OFF)', switch),
            (rf'while art is set to {OBJ} art ([1-4])', has_art),
            (r'when art finishes playing', lambda m: fields(8, (0, 4, 5), (4, 8, 1))),
            (words(fmt.OUTCOMES), lambda m: fields(8, (0, 4, 6), (4, 8, fmt.OUTCOMES.index(m[0])))),
        ], 'trigger')

    def start(self, t):
        """(0, the first art) or (1, the first place)."""
        def within(m):
            return 1, fields(12, (0, 4, 7), (7, 3, 1), (10, 3, fmt.OVERLAP.index(m[5])), *area(m, 1, 17))

        def attach(m):
            o, x, y = self.beside(m, 1)
            return 1, fields(12, (0, 4, 7), (4, 3, 1), (13, 4, o), (17, 10, x), (27, 10, y))

        return first_match(t, [
            (rf'set art to {ART}', lambda m: (0, art_action(m))),
            (rf'locate at {POINT}', lambda m: (1, fields(12, (0, 4, 7), (17, 10, int(m[1])), (27, 10, int(m[2]))))),
            (rf'locate within {AREA}, {OVERLAP}', within),
            (rf'attach to {BESIDE}', attach),
        ], 'start')

    def action(self, t):
        move = (0, 4, 1)

        def go(m):
            entries = [move, (62, 3, fmt.SPEEDS.index(m['speed']))]
            if m['from']:
                entries.append((8, 2, 1))
                p = re.fullmatch(POINT, m['from'])
                if p:
                    entries += [(16, 10, int(p[1])), (26, 10, int(p[2]))]
                else:
                    o, x, y = self.beside(re.fullmatch(BESIDE, m['from']), 1)
                    entries += [(10, 2, 1), (12, 4, o), (16, 10, x), (26, 10, y)]
            if m['to'] == 'some direction':
                entries.append((36, 2, 1))
            elif m['to'] in fmt.DIRECTIONS:
                entries.append((58, 4, fmt.DIRECTIONS.index(m['to'])))
            else:
                p = re.fullmatch(f'to {POINT}', m['to'])
                entries += [(36, 2, 2), (38, 10, int(p[1])), (48, 10, int(p[2]))]
            return fields(12, *entries)

        def attach(m):
            o, x, y = self.beside(m, 1)
            return fields(12, move, (4, 4, 2), (8, 4, 1), (18, 4, o), (22, 10, x), (32, 10, y))

        def somewhere(m):
            return fields(12, move, (4, 4, 2), (12, 3, 1), (15, 3, fmt.OVERLAP.index(m[5])), *area(m, 1, 22))

        def roam(m):
            return fields(12, move, (4, 4, 4), (8, 4, fmt.ROAM.index(m[1])), (12, 3, fmt.OVERLAP.index(m[6])),
                          (55, 3, fmt.SPEEDS.index(m[7])), *area(m, 2, 15))

        def target(m):
            o, x, y = self.beside(m, 1)
            return fields(12, move, (4, 4, 5), (8, 4, o), (12, 10, x), (22, 10, y), (32, 10, fmt.SPEEDS.index(m[4])))

        def sound(m):
            group, number = divmod(fmt.SOUNDS.index(m[1]), 8)
            return fields(12, (0, 4, 5), (4, 8, group), (12, 8, number))

        return first_match(t, [
            (rf'go (?:from {ORIGIN} )?(?P<to>to {POINT}){PACE}', go),
            (rf'go {AIM}(?: from {ORIGIN})?{PACE}', go),
            (r'stop traveling', lambda m: fields(12, move, (4, 4, 1))),
            (rf'jump to {POINT}', lambda m: fields(12, move, (4, 4, 2), (22, 10, int(m[1])), (32, 10, int(m[2])))),
            (rf'jump to {BESIDE} and stay attached', attach),
            (rf'jump to somewhere in {AREA}, {OVERLAP}', somewhere),
            (rf'swap places with {OBJ}', lambda m: fields(12, move, (4, 4, 3), (8, 4, self.obj(m[1])))),
            (rf'roam \({words(fmt.ROAM)}\) within {AREA}, {OVERLAP}, {SPEED}', roam),
            (rf'target {BESIDE}, {SPEED}', target),
            (r'turn switch (ON|OFF)', lambda m: fields(12, (0, 4, 2), (4, 8, int(m[1] == 'OFF')))),
            (r'end game in a loss', lambda m: fields(12, (0, 4, 3))),
            (r'stop playing art', lambda m: fields(12, (0, 4, 4), (4, 8, 1))),
            (rf'change art to {ART}', art_action),
            (rf'play {words(fmt.SOUNDS)} sound effect', sound),
            (rf'activate {words(fmt.EFFECTS)} effect', lambda m: fields(12, (0, 4, 6), (4, 8, fmt.EFFECTS.index(m[1])))),
        ], 'action')


# ---- Music -------------------------------------------------------------------

def blank_pattern():
    """InitBlankMusicPattern: no notes, volume 3, centred, and the blank mark."""
    b = bytearray(b'\xff' * 0x100 + bytes([3] * 5 + [2] * 5 + [0] * 10))
    b[0x110] = 1
    return b


def music_from_text(path):
    """(BPM, patterns) of a music.txt as diy_music.describe writes it."""
    lines = [line.rstrip('\r\n') for line in open(path, encoding='utf-8-sig') if line.strip()]
    tempo = re.match(r'(\d+) BPM', lines[0]) if lines else None
    if not tempo:
        raise BuildError(f'{path}: the first line has to start with the tempo, such as "120 BPM"')
    patterns = []
    for n, line in enumerate(lines[1:], 2):
        head = re.match(r'pattern \d+: \[(.*?)\] kit=(.+?) vol=\[(.*?)\] pan=\[(.*?)\]', line)
        row = re.match(r'  ([TD])([1-4]) (.*)$', line)
        try:
            if head:
                pat = blank_pattern()
                pat[0x100:0x105] = bytes(int(v) for v in head[3].split(','))
                pat[0x105:0x10A] = bytes(int(v) for v in head[4].split(','))
                pat[0x10A:0x10E] = bytes(diy_music.INSTRUMENT_NAMES.index(v.strip()) for v in head[1].split(','))
                pat[0x10E] = diy_music.KIT_NAMES.index(head[2])
                if len(pat) != diy_music.PATTERN_SIZE:
                    raise ValueError('a pattern has 4 instruments, 5 volumes and 5 pans')
                patterns.append(pat)
            elif row:
                at = (int(row[2]) - 1) * 32 + (0x80 if row[1] == 'D' else 0)
                for s in range(32):
                    cell = row[3][s * 2:s * 2 + 2].strip()
                    if cell not in ('', '.'):
                        if not 0 <= int(cell) <= (13 if row[1] == 'D' else 24):
                            raise ValueError(f'there is no note {cell}')
                        patterns[-1][at + s] = int(cell)
            else:
                raise ValueError(f'not understood: {line}')
        except (ValueError, IndexError) as e:
            raise BuildError(f'{path}: line {n}: {e}')
    return int(tempo[1]), patterns


def read_midi(path):
    """(ticks a beat, tempo in microseconds, notes, programs, texts); a note is (tick, track, channel, key)."""
    d = open(path, 'rb').read()
    if d[:4] != b'MThd':
        raise BuildError(f'{path} is not a MIDI file')
    division, = struct.unpack_from('>H', d, 12)
    if division & 0x8000:
        raise BuildError(f'{path}: SMPTE time is not supported')
    notes, programs, texts, tempo = [], {}, [], None
    pos, track = 8 + struct.unpack_from('>I', d, 4)[0], 0

    def number(p):
        v = 0
        while True:
            v = v << 7 | d[p] & 127
            p += 1
            if d[p - 1] < 128:
                return v, p
    while pos + 8 <= len(d):
        chunk, size = d[pos:pos + 4], struct.unpack_from('>I', d, pos + 4)[0]
        p = pos + 8
        pos = end = p + size
        if chunk != b'MTrk':
            continue
        tick, status = 0, 0
        while p < end:
            delta, p = number(p)
            tick += delta
            if d[p] & 0x80:
                status = d[p]
                p += 1
            if status in (0xFF, 0xF0, 0xF7):
                meta = d[p] if status == 0xFF else None
                size, p = number(p + (status == 0xFF))
                body = d[p:p + size]
                p += size
                if meta == 0x51 and tempo is None:
                    tempo = int.from_bytes(body, 'big')
                elif meta == 1:
                    texts.append(body.decode('latin-1'))
                continue
            kind, channel = status >> 4, status & 15
            if kind == 9 and d[p + 1]:
                notes.append((tick, track, channel, d[p]))
            elif kind == 12:
                programs.setdefault(channel, d[p])
            p += 1 if kind in (12, 13) else 2
        track += 1
    if not notes:
        raise BuildError(f'{path} has no notes')
    return division, tempo or 500000, notes, programs, texts


# General MIDI program -> instrument, and the percussion keys diy_music.GM_DRUM lacks -> drum.
GM_TO_INSTRUMENT = ([0] * 6 + [2, 2] + [14] * 4 + [13, 13, 14, 14] + [1] * 5 + [3] * 3 + [8, 8] + [9] * 6 +
                    [11] * 6 + [43, 43] + [12] * 7 + [15] + [12] * 4 + [34] * 3 + [12] + [5] * 8 + [6] * 8 +
                    [4, 4, 4, 7, 4, 7, 4, 7] + [40] * 8 + [41] * 8 + [16] * 8 + [10] * 8 + [13] * 8 + [17] * 8)
OTHER_DRUMS = {35: 0, 40: 1, 37: 1, 44: 2, 41: 5, 43: 5, 48: 7, 57: 4, 52: 4, 55: 4}


def music_from_midi(path, max_patterns):
    """(BPM, patterns), made as the port's import does (port/runtime/midi.c):
    notes rounded to 16ths, chords spread over the four tracks, each track moved
    by octaves into its instrument's 25 notes; channel 10 is the drums."""
    division, tempo, notes, programs, texts = read_midi(path)
    instruments, kit = {}, 0
    for t in texts:
        tag = re.match(r'wwdiy (?:inst (\d+)|kit) (\d+)$', t)
        if tag and tag[1]:
            instruments[int(tag[1])] = int(tag[2]) % 48
        elif tag:
            kit = int(tag[2]) % 8
    notes = [((t * 4 + division // 2) // division, (track, ch), key) for t, track, ch, key in notes]
    first = min(n[0] for n in notes) // 16 * 16
    count = min((max(n[0] for n in notes) - first) // 32 + 1, max_patterns)
    if any(n[0] - first >= count * 32 for n in notes):
        warn(f'{path}: only the first {count * 8} beats fit')
    notes = [(s - first, voice, key) for s, voice, key in notes if s - first < count * 32]
    steps = {}   # voice -> step -> keys
    for s, voice, key in notes:
        if voice[1] != 9:
            steps.setdefault(voice, {}).setdefault(s, set()).add(key)

    def size(v):
        return sum(map(len, steps[v].values()))
    if len(steps) > 4:
        warn(f'{path}: {len(steps)} voices; the 4 with the most notes are kept')
    voices = sorted(sorted(steps, key=size, reverse=True)[:4])
    share = {v: 1 for v in voices}
    for _ in range(4 - len(voices)):
        chords = [v for v in voices if max(map(len, steps[v].values())) > share[v]]
        if chords:
            share[max(chords, key=size)] += 1
    patterns = [blank_pattern() for _ in range(count)]
    for pat in patterns:
        pat[0x10E] = kit
    track = 0
    for v in voices:
        for rank in range(share[v]):
            picked = {}
            for s, keys in steps[v].items():
                keys = sorted(keys, reverse=True)
                if rank and rank == share[v] - 1 and len(keys) > share[v]:
                    picked[s] = keys[-1]
                elif rank < len(keys):
                    picked[s] = keys[rank]
            program = programs.get(v[1])
            if v[1] in instruments:
                inst = instruments[v[1]]
            elif program is None:
                inst = 11 if sum(picked.values()) / len(picked) < 48 else 0
            else:
                inst = GM_TO_INSTRUMENT[program]
            base = diy_music.INSTRUMENT_BASE[inst]
            shift = max(range(-48, 49, 12),
                        key=lambda o: (sum(0 <= k + o - base <= 24 for k in picked.values()), -abs(o)))
            for pat in patterns:
                pat[0x10A + track] = inst
            for s, key in picked.items():
                slot = key + shift - base
                slot = slot % 12 if slot < 0 else 12 + slot % 12 if slot > 24 else slot
                patterns[s // 32][track * 32 + s % 32] = slot
            track += 1
    for s, voice, key in notes:
        if voice[1] == 9:
            drum = diy_music.GM_DRUM.index(key) if key in diy_music.GM_DRUM else OTHER_DRUMS.get(key, 2)
            cells = [0x80 + r * 32 + s % 32 for r in range(4)]
            held = [patterns[s // 32][c] for c in cells]
            if drum not in held and 0xFF in held:
                patterns[s // 32][cells[held.index(0xFF)]] = drum
    return 60 + 10 * min(max(round((60000000 / tempo - 60) / 10), 0), 18), patterns


def put_song(d, at, kind, bpm, patterns):
    tempo, most, slots = (bpm - 60) // 10, (1, 24)[kind], (2, 24)[kind]
    if bpm % 10 or not 0 <= tempo <= 18:
        raise BuildError(f'the tempo is {bpm} BPM; it has to be 60, 70, ... 240')
    if not 1 <= len(patterns) <= most:
        raise BuildError(f'{len(patterns)} music patterns; a game has 1, a record 1 to 24')
    d[at:at + 7] = bytes([0, tempo, len(patterns), 0, 0, 0, most])
    for i in range(slots):
        pat = patterns[i] if i < len(patterns) else blank_pattern()
        if any(v != 0xFF for v in pat[:0x100]):
            pat[0x110] = 0
        d[at + 7 + i * 0x114:at + 7 + (i + 1) * 0x114] = pat


def read_music(folder, kind):
    path = os.path.join(folder, 'music.txt')
    if os.path.exists(path):
        return music_from_text(path)
    path = os.path.join(folder, 'music.mid')
    if os.path.exists(path):
        return music_from_midi(path, 24 if kind else 1)
    return 120, [blank_pattern()]


# ---- Kinds -------------------------------------------------------------------

def put_header(d, info, kind):
    d[0:4] = b'\x11\0\x11\0'
    d[8:16] = fmt.MAGIC + b'\0'
    d[0x1C:0x35] = encode(info['title'], 25, 'Title')
    d[0x35:0x48] = encode(info.get('brand', ''), 19, 'Brand')
    d[0x48:0x5B] = encode(info.get('author', ''), 19, 'Author')
    description = info.get('description', '')
    if '|' in description:   # a line break: the package shows two lines of 18
        description = ''.join(line.strip().ljust(18) for line in description.split('|')).rstrip()
    d[0x5B:0xA4] = encode(description, 73, 'Description')
    for what, value, most in (('Title', info['title'], 12), ('Command', info.get('command', ''), 12),
                              ('Description', description, 36)):
        if len(value) > most:
            warn(f'{what} has {len(value)} characters, the editor allows {most}')
    d[0xA4] = kind
    origin = info.get('origin')
    d[0xA5] = fmt.ORIGINS.index(origin) if origin in fmt.ORIGINS else 0
    for at, key in ((0xA6, 'design'), (0xA7, 'logo style'), (0xA8, '(?<!logo )colour'), (0xA9, 'logo colour')):
        m = re.search(key + r' (\d+)', info.get('package', ''))
        d[at] = int(m[1]) if m else 0
    m = re.match(r'[GRM]-(.{4})-(\d{4})-(\d{3})$', info.get('number', ''))
    d[0xCF:0xD3] = (m[1].lower() if m else 'wari').encode('latin-1')
    struct.pack_into('<I', d, 0xD4, max(int(m[2]) - 1, 0) if m else 0)
    struct.pack_into('<H', d, 0xD8, int(m[3]) if m else 0)
    epoch = datetime.date(2000, 1, 1)
    days = [(datetime.date(*map(int, x)) - epoch).days
            for x in re.findall(r'(\d{4})-(\d\d)-(\d\d)', info.get('shipped', ''))]
    days = days or [(datetime.date.today() - epoch).days]
    struct.pack_into('<H', d, 0xEE, days[0])
    struct.pack_into('<H', d, 0xAC, days[-1])
    d[0xE8] = info.get('parts lock') == 'locked'
    m = re.match(r'console ([0-9a-f:]{17}), save 0x([0-9a-f]+)', info.get('made on', ''))
    if m:
        d[0xDA:0xE0] = bytes.fromhex(m[1].replace(':', ''))
        struct.pack_into('<I', d, 0xE4, int(m[2], 16))
    m = re.match(r'rating (\d+) of 19, strongest in (art|music|rules)', info.get('sales', ''))
    if m:
        struct.pack_into('<HH', d, 0xEA, int(m[1]), ['art', 'music', 'rules'].index(m[2]))


def put_checksums(d):
    """The sums of the header's bytes (with 4, 0x10 and 0x14 as 0) and of the body's."""
    d[4:8], d[0x10:0x18] = bytes(4), bytes(8)
    struct.pack_into('<II', d, 0x10, sum(d[:0x100]), sum(d[0x100:]))


def read_art(folder):
    """{object: {art: [frames]}} from objects/NN .../artA_frameF.png."""
    art = {}
    for path in sorted(glob.glob(os.path.join(glob.escape(folder), 'objects', '*', 'art*_frame*.png'))):
        number = re.match(r'\d+', os.path.basename(os.path.dirname(path)))
        m = re.fullmatch(r'art([1-4])_frame([1-4])\.png', os.path.basename(path))
        if not m or not number or not 1 <= int(number[0]) <= 15:
            raise BuildError(f'{path}: name it objects/01 NAME/art1_frame1.png (15 objects, 4 arts, 4 frames)')
        width, height, rows = read_png(path)
        if width != height or width not in (16, 32, 48, 64):
            raise BuildError(f'{path} is {width}x{height}; objects are 16x16, 32x32, 48x48 or 64x64')
        arts = art.setdefault(int(number[0]) - 1, {})
        if any(len(frames[0]) != height for frames in arts.values()):
            raise BuildError(f'{path}: all pictures of an object have the same size')
        frames = arts.setdefault(int(m[1]) - 1, [])
        if int(m[2]) != len(frames) + 1:
            raise BuildError(f'{path}: frame {len(frames) + 1} is missing')
        frames.append(to_colors(rows))
    return art


def place_frame(pool, data):
    """The first block of a frame in pool, which grows by what is not there yet:
    a frame may lie anywhere in it and start in the end of the one before."""
    for at in range(0, len(pool) - len(data) + 1, 0x80):
        if pool[at:at + len(data)] == data:
            return at // 0x80
    shared = next(n for n in range(min(len(pool), len(data)), -1, -0x80) if pool[len(pool) - n:] == data[:n])
    at = len(pool) - shared
    pool += data[shared:]
    if len(pool) > MAX_BLOCKS * 0x80:
        raise BuildError(f'too much art: more than {MAX_BLOCKS} blocks of 16x16')
    return at // 0x80


def put_art(d, rules, art):
    """Object records and art blocks. A frame is a run of 16x16 blocks; frames
    share the blocks they have in common. Returns the number of blocks used."""
    pool = bytearray()
    for o, entry in sorted(rules.objects.items()):
        rec, what = fmt.GAME_OBJECT_RECORDS + o * fmt.GAME_OBJECT_RECORD_SIZE, f'object {o + 1}'
        d[rec + 2:rec + 0x15] = encode(entry['name'], 19, f'the name of {what}')
        struct.pack_into('bb', d, rec + 0x85, *entry['painted'])
        arts = art.get(o)
        if not arts:
            warn(f'{what} has no art')
            continue
        d[rec] = len(next(iter(arts.values()))[0]) // 16 - 1
        d[rec + 1] = 1
        for a, frames in sorted(arts.items()):
            at = rec + 0x15 + a * 0x1C
            name, speed = entry['art'].get(a, (f'ART-{"ABCD"[a]}', 2))
            d[at], d[at + 1] = speed, len(frames)
            d[at + 6:at + 0x18] = encode(name, 18, f'the name of art {a + 1} of {what}')
            for f, pixels in enumerate(frames):
                d[at + 2 + f] = place_frame(pool, to_tiles(pixels))
    d[fmt.GAME_ART_BLOCKS:fmt.GAME_ART_BLOCKS + len(pool)] = pool
    return len(pool) // 0x80


def put_rules(d, rules, art):
    for o, entry in rules.objects.items():
        base, starts = fmt.GAME_RULES + o * 720, entry['start']
        if not all(starts):
            if any(starts):
                raise BuildError(f'object {o + 1} needs two Start lines: "set art to ..." and where it is')
            warn(f'object {o + 1} has no Start, so it is not in the game')
            continue
        if fmt.bits(starts[0], 12, 8) not in art.get(o, {}):
            warn(f'object {o + 1} starts with an art it does not have')
        rules.order.append(o)
        d[base + 48:base + 72] = starts[0] + starts[1]
        for r, (triggers, actions) in entry['ai'].items():
            at = base + r * 120
            d[at:at + len(triggers) * 8] = b''.join(triggers)
            d[at + 48:at + 48 + len(actions) * 12] = b''.join(actions)
    for g, tests in rules.wins.items():
        at = fmt.GAME_WIN_CONDITIONS + g * 6
        d[at:at + len(tests)] = tests
    if not rules.wins:
        warn('there is no win condition, so the game cannot be won')
    # The order the objects are drawn in, front first, and its inverse.
    rules.order.sort(key=lambda o: (rules.objects[o]['layer'], o))
    for place, o in enumerate(rules.order):
        d[fmt.GAME_OBJECT_ORDER + place] = o
        d[0xE606 + o] = place


def draw_preview(d, rules, art):
    """The thumbnail: the start of the game at half size."""
    stage = [[v or fmt.BLANK for v in row] for row in fmt.tiles_4bpp(d, fmt.GAME_BACKGROUND, 24, 16)]

    def place(o, depth=0):
        a = rules.objects[o]['start'][1]
        if a is None or depth > 15:
            return None
        x, y = fmt.bits(a, 17, 10, True), fmt.bits(a, 27, 10, True)
        if fmt.bits(a, 4, 3) == 1:
            parent = place(fmt.bits(a, 13, 4), depth + 1)
            return parent and (parent[0] + x - 96, parent[1] + y - 64)
        if fmt.bits(a, 7, 3) == 1:   # somewhere in an area, the same at every build
            dice, x2, y2 = random.Random(o), fmt.bits(a, 37, 10, True), fmt.bits(a, 47, 10, True)
            return dice.randint(min(x, x2), max(x, x2)), dice.randint(min(y, y2), max(y, y2))
        return x, y
    for o in reversed(rules.order):
        at, frames = place(o), art.get(o, {}).get(fmt.bits(rules.objects[o]['start'][0], 12, 8))
        if not at or not frames:
            continue
        half = len(frames[0]) // 2
        for y, row in enumerate(frames[0], at[1] - half):
            for x, v in enumerate(row, at[0] - half):
                if v and 0 <= x < 192 and 0 <= y < 128:
                    stage[y][x] = v
    return [row[::2] for row in stage[::2]]


def put_game(d, folder, info):
    rules, art = Rules(os.path.join(folder, 'rules.txt')), read_art(folder)
    for o in art:
        if o not in rules.objects:
            warn(f'object {o + 1} has art but is not in rules.txt, so it is left out')
    path = os.path.join(folder, 'background.png')
    if os.path.exists(path):
        d[fmt.GAME_BACKGROUND:fmt.GAME_BACKGROUND + 0x3000] = to_tiles(to_colors(read_picture(path, STAGE)))
    else:
        d[0x3101] = 1
    used = put_art(d, rules, art)
    put_rules(d, rules, art)
    d[fmt.GAME_COMMAND:fmt.GAME_COMMAND + 25] = encode(info.get('command', ''), 25, 'Command')
    length = info.get('length', 'short').split(' ')[0]
    if length not in LENGTHS:
        raise BuildError(f'Length is {length}; it has to be {", ".join(LENGTHS)}')
    d[fmt.GAME_LENGTH_SETTING] = LENGTHS.index(length)
    d[fmt.GAME_LOCKED] = info.get('rules lock') == 'locked'
    d[0xF680:0xF685] = b'\1' * 5
    put_song(d, fmt.GAME_SONG, 0, *read_music(folder, 0))
    path = os.path.join(folder, 'preview.png')
    preview = to_colors(read_picture(path, (96, 64))) if os.path.exists(path) else draw_preview(d, rules, art)
    d[fmt.GAME_PREVIEW:fmt.GAME_PREVIEW + 0xC00] = to_tiles(preview)
    return f'{len(rules.order)} objects, {used} of {MAX_BLOCKS} art blocks'


def put_record(d, folder, info):
    bpm, patterns = read_music(folder, 1)
    put_song(d, 0x100, 1, bpm, patterns)
    d[0x100] = info.get('song option') == '1'
    d[0xCE] = min(len(patterns) * 480 // bpm, 255)
    return f'{len(patterns)} patterns at {bpm} BPM'


def put_comic(d, folder, info):
    used = [int(n) for n in re.findall(r'\d', info.get('panels used', '1234'))]
    for p in range(4):
        path = os.path.join(folder, f'panel{p + 1}.png')
        if not os.path.exists(path):
            continue
        for y, row in enumerate(read_picture(path, STAGE)):
            for x, (r, g, b, a) in enumerate(row):
                if a >= 128 and r + g + b < 384:
                    d[fmt.COMIC_PANEL + p * fmt.COMIC_PANEL_SIZE + (y // 8 * 24 + x // 8) * 8 + y % 8] |= 0x80 >> x % 8
        d[fmt.COMIC_PANEL_STARTED + p] = p + 1 in used
    return f'{sum(d[fmt.COMIC_PANEL_STARTED:fmt.COMIC_PANEL_STARTED + 4])} panels'


def build(folder):
    """The bytes of the .mio file and a line about it."""
    info = read_info(os.path.join(folder, 'info.txt'))
    kind = info.get('kind', 'game')
    if kind not in fmt.KIND_NAMES:
        raise BuildError(f'Kind is {kind}; it has to be {", ".join(fmt.KIND_NAMES)}')
    kind = fmt.KIND_NAMES.index(kind)
    d = bytearray(fmt.BODY_SIZE[kind])
    put_header(d, info, kind)
    about = (put_game, put_record, put_comic)[kind](d, folder, info)
    assert len(d) == fmt.BODY_SIZE[kind]
    put_checksums(d)
    return bytes(d), about


def main(argv):
    out = None
    if '-o' in argv[:-1]:
        i = argv.index('-o')
        out = argv[i + 1]
        argv = argv[:i] + argv[i + 2:]
    if not argv or argv[0] in ('-h', '--help'):
        print(__doc__)
        return 1
    single = bool(out) and out.lower().endswith('.mio')
    if single and len(argv) > 1:
        print('-o has to be a folder when there is more than one to build')
        return 1
    ok = True
    for folder in argv:
        folder = os.path.abspath(folder)
        path = out if single else os.path.join(out or os.path.dirname(folder), os.path.basename(folder) + '.mio')
        try:
            data, about = build(folder)
        except (BuildError, OSError) as e:
            print(f'{folder}: {e}')
            ok = False
            continue
        os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
        with open(path, 'wb') as f:
            f.write(data)
        print(f'{folder} -> {path} ({about})')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
