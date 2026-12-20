#!/usr/bin/env python3
"""Unpack WarioWare: D.I.Y. .mio files (games, records, comics) into readable files.

    python scripts/mio_dump.py FILE.mio [FILE.mio ...] [-o OUTDIR] [--rom game.nds]

Each file becomes a folder (named after the file) in OUTDIR (default: next
to the file) holding:

    game    info.txt, rules.txt, background.png, preview.png,
            objects/NN Name/artA_frameF.png and artA.png (frames side by side),
            music.mid, music.txt
    record  info.txt, music.mid, music.txt
    comic   info.txt, panel1.png .. panel4.png

The colours are the game's own: Menu/Misc/BNorm.NCLR from the ROM when it can
be found (--rom, or orig/usa/game.nds), else a copy of it below.

The format is in docs/mio_format.md. scripts/mio_build.py makes a .mio file
from such a folder.
"""
import os
import struct
import datetime
import sys
import zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import diy_music  # noqa: E402

# Menu/Misc/BNorm.NCLR (USA): the 16 colours of games and the paint screen.
# 0 is empty (drawn as colour 14 on a background, see through on objects).
DEFAULT_PALETTE = [
    (0xee, 0xcd, 0x5a), (0x00, 0x00, 0x00), (0xff, 0xde, 0x9c), (0xff, 0xac, 0x31),
    (0xc5, 0x4a, 0x00), (0xff, 0x00, 0x00), (0xcd, 0x6a, 0xee), (0x10, 0xc5, 0xcd),
    (0x29, 0x6a, 0xc5), (0x08, 0x94, 0x52), (0x73, 0xd5, 0x39), (0xff, 0xff, 0x5a),
    (0x7b, 0x7b, 0x7b), (0xc5, 0xc5, 0xc5), (0xff, 0xff, 0xff), (0xa4, 0x83, 0x41),
]
BLANK = 14

KIND_NAMES = ['game', 'record', 'comic']
BODY_SIZE = [0x10000, 0x2000, 0x3800]
MAGIC = b'DSMIO_S'

# Game layout (include/wwdiy/microgame.h).
GAME_BACKGROUND = 0x100
GAME_ART_BLOCKS = 0x3104
GAME_OBJECT_RECORDS = 0xB104
GAME_OBJECT_RECORD_SIZE = 0x88
GAME_SONG = 0xB95A
GAME_RULES = 0xBB89
GAME_WIN_CONDITIONS = 0xE5B9
GAME_COMMAND = 0xE5DD
GAME_OBJECT_ORDER = 0xE5F6
GAME_LENGTH_SETTING = 0xE605
GAME_LOCKED = 0xE615
GAME_PREVIEW = 0xEA80

# Comic layout: four 192 x 128 1-bit panels.
COMIC_PANEL = 0x100
COMIC_PANEL_SIZE = 0xC00
COMIC_PANEL_STARTED = 0x3100
COMIC_PANEL_LOCKED = 0x3104


# ---- Files ---------------------------------------------------------------

def read_rom_palette(rom_path):
    """BNorm.NCLR's 16 colours from a USA ROM, or None."""
    try:
        rom = open(rom_path, 'rb').read()
    except OSError:
        return None
    fnt, _, fat, _ = struct.unpack_from('<IIII', rom, 0x40)

    def find(dirid, parts):
        off, fid, _ = struct.unpack_from('<IHH', rom, fnt + (dirid & 0xfff) * 8)
        p = fnt + off
        while True:
            b = rom[p]
            p += 1
            if not b:
                return None
            name = rom[p:p + (b & 0x7f)].decode('latin1')
            p += b & 0x7f
            if b & 0x80:
                sub, = struct.unpack_from('<H', rom, p)
                p += 2
                if name == parts[0] and len(parts) > 1:
                    return find(sub, parts[1:])
            else:
                if name == parts[0] and len(parts) == 1:
                    return fid
                fid += 1

    fid = find(0xf000, ['E', 'Menu', 'Misc', 'BNorm.NCLR'])
    if fid is None:
        return None
    start, end = struct.unpack_from('<II', rom, fat + fid * 8)
    data = rom[start:end]
    if data[:4] != b'RLCN' or data[0x10:0x14] != b'TTLP':
        return None
    colors = []
    for i in range(16):
        c, = struct.unpack_from('<H', data, 0x28 + 2 * i)
        colors.append(tuple(round((c >> s & 31) * 255 / 31) for s in (0, 5, 10)))
    return colors


def write_png(path, width, height, rows):
    """rows: height lists of width (r, g, b, a) tuples."""
    raw = bytearray()
    for row in rows:
        raw.append(0)
        for px in row:
            raw += bytes(px)
    def chunk(kind, data):
        return struct.pack('>I', len(data)) + kind + data + struct.pack('>I', zlib.crc32(kind + data))
    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n')
        f.write(chunk(b'IHDR', struct.pack('>IIBBBBB', width, height, 8, 6, 0, 0, 0)))
        f.write(chunk(b'IDAT', zlib.compress(bytes(raw), 9)))
        f.write(chunk(b'IEND', b''))


GLYPHS = {0x700 + i: f'-{i + 1}' for i in range(15)}
GLYPHS.update({0x70f + i: f'-{c}' for i, c in enumerate('ABCD')})
GLYPHS.update({0x713: '\u2605', 0x714: '\u2192', 0x715: '\u2190', 0x716: '\u2191', 0x717: '\u2193', 0x720: '\u20ac'})


def text(b):
    b = b.split(b'\0', 1)[0]
    try:
        s = b.decode('utf-8')
    except UnicodeDecodeError:
        return b.decode('latin-1')
    # Glyphs of the game's fonts: U+0700-070E are the underlined numbers 1-15
    # that copied names end in (CopyNameWithCyclingSuffix), U+070F-0712 the
    # underlined letters A-D of art names; then a star, arrows and a euro sign.
    return ''.join(GLYPHS.get(ord(c), c) for c in s)


def safe_name(s):
    s = ''.join('_' if c in '<>:"/\\|?*' or ord(c) < 32 else c for c in s)
    return s.strip().rstrip('. ') or '_'


# ---- Pixels ----------------------------------------------------------------

def tiles_4bpp(data, offset, tiles_wide, tiles_high):
    """Pixel values of 8x8 4-bit tiles laid out in rows, low nibble first."""
    w, h = tiles_wide * 8, tiles_high * 8
    out = [[0] * w for _ in range(h)]
    for t in range(tiles_wide * tiles_high):
        tx, ty = t % tiles_wide * 8, t // tiles_wide * 8
        base = offset + t * 32
        for y in range(8):
            for x in range(8):
                b = data[base + y * 4 + x // 2]
                out[ty + y][tx + x] = b >> 4 if x & 1 else b & 15
    return out


def art_frame(data, first_block, size):
    """One frame of object art: (size + 1)^2 consecutive 0x80-byte blocks from
    first_block, read as one picture of 8x8 4-bit tiles, (size + 1) * 2 a row."""
    n = size + 1
    start = GAME_ART_BLOCKS + first_block * 0x80
    frame = data[start:start + n * n * 0x80].ljust(n * n * 0x80, b'\0')
    return tiles_4bpp(frame, 0, 2 * n, 2 * n)


def colorize(pixels, palette, transparent):
    rows = []
    for row in pixels:
        r = []
        for v in row:
            if v == 0:
                r.append((0, 0, 0, 0) if transparent else palette[BLANK] + (255,))
            else:
                r.append(palette[v] + (255,))
        rows.append(r)
    return rows


# ---- Rules -------------------------------------------------------------------

def bits(b, offset, width, signed=False):
    v = int.from_bytes(b, 'little') >> offset & ((1 << width) - 1)
    if signed and v >> (width - 1):
        v -= 1 << width
    return v


# The editor's own words (bank 0x14, MesgGTCEW: python scripts/messages.py bank 0x14).
DIRECTIONS = ['north', 'north-east', 'east', 'south-east', 'south', 'south-west', 'west', 'north-west']
SPEEDS = ['slowest', 'slow', 'normal', 'fast', 'fastest']   # 0.5, 1, 1.5, 3, 6 px a tick; art: 60 .. 3.75 ticks a frame
PLAYBACK = ['hold', 'play', 'loop']
SWITCH_TESTS = ['when {} switch turns ON', 'while {} switch is ON', 'when {} switch turns OFF', 'while {} switch is OFF']
OUTCOMES = ['when game is won', 'when game is lost', 'while game has been won', 'while game has been lost',
            'while game is not yet won', 'while game is not yet lost']
ROAM = ['wiggle', 'insect', 'reflect', 'bounce']
OVERLAP = ['anywhere', 'trying not to overlap']
EFFECTS = ['flash', 'shake', 'confetti', 'freeze']
SOUNDS = [
    'Explosion', 'Glass', 'Gong', 'Spring', 'Pistol', 'Slice', 'Camera', 'Splash',
    'Correct', 'Incorrect', 'Switch', 'Input', 'Falling', 'Wiggle', 'Rising', 'Victory',
    'Batting', 'Swing', 'Impact', 'Kick', 'Racquet', 'Bowling', 'Sunk Putt', 'Whistle',
    'Frying Pan', 'Bell', 'Knife Chop', 'Cell Phone', 'Shaver', 'Old Phone', 'Popped Cork', 'Water',
    'Sneeze', 'Snap', 'Munching', 'Gulp', 'Punch', 'Foot Stamp', 'Gasp', 'Applause',
    'Cat', 'Big Dog', 'Pig', 'Small Dog', 'Wolf', 'Crow', 'Tiger', 'Wing Flap',
    'Baby', 'Giggle', 'Scream', 'Bummed', 'Kung Fu', "Let's Fight", 'Cheering', 'Booing',
    'Mario Jump', 'Coin', 'Power Up', 'Power Down', 'Shell Kick', 'Cannon', 'Struck', 'Barrel Hop',
]
NOT_CHOSEN = '(not chosen)'


def pick(names, i):
    return names[i] if i < len(names) else NOT_CHOSEN


def rect(x, y, x2, y2):
    return f'area ({x}, {y})-({x2}, {y2})'


def step(n):
    """A time as the editor shows it: beat-quarter, both from 1."""
    return f'{n // 4 + 1}-{n % 4 + 1}'


def area_at(b, offset):
    return rect(*(bits(b, offset + 10 * i, 10, True) for i in range(4)))


def condition_text(c, obj, me):
    kind = bits(c, 0, 4)
    if kind == 1:
        return f'when {me} is tapped' if bits(c, 4, 2) == 0 else 'when the stage is tapped'
    if kind == 2:
        low, high = bits(c, 12, 8, True), bits(c, 20, 8, True)
        if low == 0x41:
            return f'when time {NOT_CHOSEN} is hit'
        if bits(c, 4, 8) == 0:
            return f'when time {step(low)} is hit'
        return f'when a time from {step(low)} to {step(high)} is hit'
    if kind == 3:
        what = obj(bits(c, 6, 4)) if bits(c, 50, 2) == 0 else area_at(c, 10)
        return f'when {me} touches {what}' if bits(c, 4, 2) == 0 else f'while {me} overlaps {what}'
    if kind == 4:
        return pick(SWITCH_TESTS, bits(c, 16, 8)).format(obj(bits(c, 12, 4)))
    if kind == 5:
        return f'while art is set to {me} art {bits(c, 12, 8) + 1}' if bits(c, 4, 8) == 0 else 'when art finishes playing'
    if kind == 6:
        return pick(OUTCOMES, bits(c, 4, 8))
    return f'(condition kind {kind}: {c.hex()})'


def beside(x, y, other):
    """A position kept relative to another object, around the stage's centre."""
    x, y = x - 96, y - 64
    return other if (x, y) == (0, 0) else f'{other} ({x:+d}, {y:+d})'


def action_text(a, obj):
    kind, mode = bits(a, 0, 4), bits(a, 4, 8)
    if kind == 1:
        move = bits(a, 4, 4)
        if move == 0:
            start = ''
            if bits(a, 8, 2):
                x, y = bits(a, 16, 10, True), bits(a, 26, 10, True)
                start = f' from {beside(x, y, obj(bits(a, 12, 4))) if bits(a, 10, 2) else f"({x}, {y})"}'
            to = [pick(DIRECTIONS, bits(a, 58, 4)), 'some direction',
                  f'to ({bits(a, 38, 10, True)}, {bits(a, 48, 10, True)})', NOT_CHOSEN][bits(a, 36, 2)]
            if bits(a, 36, 2) == 2:
                return f'go{start} {to}, {pick(SPEEDS, bits(a, 62, 3))}'
            return f'go {to}{start}, {pick(SPEEDS, bits(a, 62, 3))}'
        if move == 1:
            return 'stop traveling'
        if move == 2:
            x, y = bits(a, 22, 10, True), bits(a, 32, 10, True)
            if bits(a, 8, 4) == 1:
                return f'jump to {beside(x, y, obj(bits(a, 18, 4)))} and stay attached'
            if bits(a, 12, 3) == 0:
                return f'jump to ({x}, {y})'
            return f'jump to somewhere in {area_at(a, 22)}, {pick(OVERLAP, bits(a, 15, 3))}'
        if move == 3:
            return f'swap places with {obj(bits(a, 8, 4))}'
        if move == 4:
            return (f'roam ({pick(ROAM, bits(a, 8, 4))}) within {area_at(a, 15)}, '
                    f'{pick(OVERLAP, bits(a, 12, 3))}, {pick(SPEEDS, bits(a, 55, 3))}')
        if move == 5:
            x, y = bits(a, 12, 10, True), bits(a, 22, 10, True)
            return f'target {beside(x, y, obj(bits(a, 8, 4)))}, {pick(SPEEDS, bits(a, 32, 10))}'
        return f'travel {NOT_CHOSEN}'
    if kind == 2:
        return 'turn switch ON' if mode == 0 else 'turn switch OFF'
    if kind == 3:
        return 'end game in a loss'
    if kind == 4:
        return 'stop playing art' if mode else f'change art to {art_text(a)}'
    if kind == 5:
        return f'play {pick(SOUNDS, mode * 8 + bits(a, 12, 8))} sound effect'
    if kind == 6:
        return f'activate {pick(EFFECTS, mode)} effect'
    return f'(action kind {kind}: {a.hex()})'


def art_text(a):
    """Art, playback and speed of an animation action."""
    playback = bits(a, 20, 8)
    speed = f', {pick(SPEEDS, bits(a, 28, 8))}' if playback else ''
    return f'art {bits(a, 12, 8) + 1} and {pick(PLAYBACK, playback)}{speed}'


def start_text(rule0, obj):
    """Rule 0, the editor's Start: the first art (action 0) and place (action 1)."""
    a0, a1 = rule0[48:60], rule0[60:72]
    lines = []
    if bits(a0, 0, 4) == 4:
        lines.append(f'set art to {art_text(a0)}')
    if bits(a1, 0, 4) == 7:
        x, y = bits(a1, 17, 10, True), bits(a1, 27, 10, True)
        if bits(a1, 4, 3) == 1:
            lines.append(f'attach to {beside(x, y, obj(bits(a1, 13, 4)))}')
        elif bits(a1, 7, 3) == 1:
            lines.append(f'locate within {area_at(a1, 17)}, {pick(OVERLAP, bits(a1, 10, 3))}')
        else:
            lines.append(f'locate at ({x}, {y})')
    return lines


# ---- Kinds -------------------------------------------------------------------

ORIGINS = ['made in a MakerMatic', 'Diamond Software', 'a job', 'a D.I.Y. 101 lesson', 'NinSoft Store',
           'a design challenge\'s theme']   # enum CreationOrigin in wwdiy/save.h


def u16(d, at):
    return struct.unpack_from('<H', d, at)[0]


def u32(d, at):
    return struct.unpack_from('<I', d, at)[0]


def day(n):
    """A day number of the DS clock: days since 2000-01-01."""
    return str(datetime.date(2000, 1, 1) + datetime.timedelta(n)) if n else '-'


def header_info(d):
    kind = d[0xA4]
    lines = [
        f'Kind:        {KIND_NAMES[kind] if kind < 3 else kind}',
        f'Title:       {text(d[0x1C:0x35])}',
        f'Brand:       {text(d[0x35:0x48])}',
        f'Author:      {text(d[0x48:0x5B])}',
        f'Description: {text(d[0x5B:0xA4])}',
        f'Package:     design {d[0xA6]}, colour {d[0xA8]}, logo style {d[0xA7]}, logo colour {d[0xA9]}',
        f'Number:      {"GRM"[kind]}-{d[0xCF:0xD3].decode("latin-1").upper()}-{(u32(d, 0xD4) + 1) % 10000:04d}-{min(u16(d, 0xD8), 999):03d}',
        f'Shipped:     {day(u16(d, 0xEE))}; on this save since {day(u16(d, 0xAC))}; passed on {u16(d, 0xD8)} time(s)',
        f'Origin:      {ORIGINS[d[0xA5]] if d[0xA5] < len(ORIGINS) else d[0xA5]}',
        f'Parts lock:  {"locked" if d[0xE8] else "others may reuse parts"}',
        f'Made on:     console {d[0xDA:0xE0].hex(":")}, save {struct.unpack_from("<I", d, 0xE4)[0]:#x}',
    ]
    if kind == 1:
        lines.append(f'Length:      {d[0xCE] // 60}:{d[0xCE] % 60:02d}')
        lines.append(f'Song option: {d[0x100]}')   # ToggleSongOptionButton; its meaning is not known
    if kind == 0:
        lines.append(f'Sales:       rating {u16(d, 0xEA)} of 19, strongest in {pick(["art", "music", "rules"], u16(d, 0xEC))}')
    return lines


def dump_music(d, folder, kind):
    bpm, pats = diy_music.parse_data(d)
    diy_music.to_midi_data(bpm, pats, os.path.join(folder, 'music.mid'))
    with open(os.path.join(folder, 'music.txt'), 'w', encoding='utf-8') as f:
        f.write(diy_music.describe(bpm, pats))


def dump_game(d, folder, palette, lines):
    write_png(os.path.join(folder, 'background.png'), 192, 128,
              colorize(tiles_4bpp(d, GAME_BACKGROUND, 24, 16), palette, False))
    write_png(os.path.join(folder, 'preview.png'), 96, 64,
              colorize(tiles_4bpp(d, GAME_PREVIEW, 12, 8), palette, False))

    names = {}
    for o in range(15):
        rec = d[GAME_OBJECT_RECORDS + o * GAME_OBJECT_RECORD_SIZE:][:GAME_OBJECT_RECORD_SIZE]
        names[o] = text(rec[2:0x15])

    def obj(i):
        # By number when the name does not tell which object it is.
        unclear = i >= 15 or not names[i] or '"' in names[i] or list(names.values()).count(names[i]) > 1
        return f'object {i + 1}' if unclear else f'"{names[i]}"'

    lines.append(f'Command:     {text(d[GAME_COMMAND:GAME_COMMAND + 25])}')
    length = d[GAME_LENGTH_SETTING]
    lines.append(f'Length:      {["short (32 steps)", "long (64 steps)", "untimed"][length] if length < 3 else length}')
    lines.append(f'Rules lock:  {"locked" if d[GAME_LOCKED] else "no"}')
    order = [o for o in d[GAME_OBJECT_ORDER:GAME_OBJECT_ORDER + 15] if o < 15]

    rules = []
    rules.append('Win when any group holds (every entry of the group):')
    any_group = False
    for g in range(6):
        entries = []
        for i in range(6):
            b = d[GAME_WIN_CONDITIONS + g * 6 + i]
            k, o = b & 15, b >> 4
            if k == 0:
                if i == 0:
                    break       # an empty first slot turns the group off
                continue
            entries.append({1: f'{obj(o)} switch is ON', 2: f'{obj(o)} switch is OFF'}.get(k, f'{obj(o)} switch {NOT_CHOSEN}'))
        if entries:
            any_group = True
            rules.append(f'  group {g + 1}: ' + ' and '.join(entries))
    if not any_group:
        rules.append('  (none: the game cannot be won)')
    rules.append('')

    objects_dir = os.path.join(folder, 'objects')
    for o in range(15):
        rec = d[GAME_OBJECT_RECORDS + o * GAME_OBJECT_RECORD_SIZE:][:GAME_OBJECT_RECORD_SIZE]
        base = GAME_RULES + o * 720
        rule0 = d[base:base + 120]
        used = rec[1] or bits(rule0[48:60], 0, 4)
        if not used:
            continue
        size = rec[0]
        layer = order.index(o) + 1 if o in order else '?'
        rules.append(f'Object {o + 1}: "{names[o]}" ({(size + 1) * 16}x{(size + 1) * 16}, layer {layer} from the front)')
        x, y = struct.unpack_from('bb', rec, 0x85)
        if x or y:
            rules.append(f'  Painted at: ({x}, {y}) from the centre of the background')
        for art in range(4):
            a = rec[0x15 + art * 0x1C:][:0x1C]
            if a[1]:
                rules.append(f'  Art {art + 1}: "{text(a[6:0x18])}", {pick(SPEEDS, a[0])} in the paint screen')
        for s in start_text(rule0, obj):
            rules.append(f'  Start: {s}')
        for r in range(1, 6):
            rec_r = d[base + r * 120:base + (r + 1) * 120]
            conds = []
            for i in range(6):
                c = rec_r[i * 8:(i + 1) * 8]
                if bits(c, 0, 4) == 0 or bits(c, 52, 2) == 1:
                    break
                conds.append(condition_text(c, obj, obj(o)))
            acts = []
            for i in range(6):
                a = rec_r[48 + i * 12:48 + (i + 1) * 12]
                if bits(a, 68, 2) == 1:
                    continue
                if bits(a, 0, 4) == 0:
                    break
                acts.append(action_text(a, obj))
            if conds or acts:
                rules.append(f'  AI {r}: ' + (' & '.join(conds) or '(never)'))
                for a in acts:
                    rules.append(f'        - {a}')
        rules.append('')

        # Art: up to four animations of up to four frames.
        odir = os.path.join(objects_dir, f'{o + 1:02d} {safe_name(names[o])}')
        for art in range(4):
            a = rec[0x15 + art * 0x1C:][:0x1C]
            frames = min(a[1], 4)
            if not frames:
                continue
            os.makedirs(odir, exist_ok=True)
            px = 16 * (size + 1)
            strip = [[] for _ in range(px)]
            for f in range(frames):
                img = colorize(art_frame(d, a[2 + f], size), palette, True)
                write_png(os.path.join(odir, f'art{art + 1}_frame{f + 1}.png'), px, px, img)
                for y in range(px):
                    strip[y] += img[y]
            write_png(os.path.join(odir, f'art{art + 1}.png'), px * frames, px, strip)

    with open(os.path.join(folder, 'rules.txt'), 'w', encoding='utf-8') as f:
        f.write('Positions are pixels on the 192 x 128 stage; (+x, +y) after an object is the distance from it.\n'
                'Times are beat-quarter, as in the editor: a short game ends after 8-4, a long one after 16-4.\n'
                '"When" triggers once, "while" as long as it lasts.\n\n')
        f.write('\n'.join(rules) + '\n')
    dump_music(d, folder, 0)


def dump_comic(d, folder, palette, lines):
    started = d[COMIC_PANEL_STARTED:COMIC_PANEL_STARTED + 4]
    for p in range(4):
        base = COMIC_PANEL + p * COMIC_PANEL_SIZE
        rows = []
        for y in range(128):
            row = []
            for x in range(192):
                # 8x8 1-bit tiles, 24 a row, bit 7 the leftmost pixel.
                t = (y // 8) * 24 + x // 8
                on = d[base + t * 8 + y % 8] >> (7 - x % 8) & 1
                row.append(palette[1] + (255,) if on else palette[BLANK] + (255,))
            rows.append(row)
        write_png(os.path.join(folder, f'panel{p + 1}.png'), 192, 128, rows)
    lines.append(f'Panels used: {", ".join(str(p + 1) for p in range(4) if started[p]) or "none"}')


def dump(path, out_root, palette):
    d = open(path, 'rb').read()
    if d[8:15] != MAGIC or len(d) < 0x100:
        print(f'{path}: not a .mio file')
        return False
    kind = d[0xA4]
    if kind > 2:
        print(f'{path}: unknown kind {kind}')
        return False
    if struct.unpack_from('<I', d, 4)[0]:
        d = d[:0x100] + diy_music.lz11_decompress(d[0x100:])
    if len(d) < BODY_SIZE[kind]:
        print(f'{path}: {len(d):#x} bytes, a {KIND_NAMES[kind]} is {BODY_SIZE[kind]:#x}')
        return False
    folder = os.path.join(out_root or os.path.dirname(os.path.abspath(path)),
                          safe_name(os.path.splitext(os.path.basename(path))[0]))
    os.makedirs(folder, exist_ok=True)
    lines = header_info(d)
    if kind == 0:
        dump_game(d, folder, palette, lines)
    elif kind == 1:
        dump_music(d, folder, 1)
    else:
        dump_comic(d, folder, palette, lines)
    with open(os.path.join(folder, 'info.txt'), 'w', encoding='utf-8') as f:
        f.write('\n'.join(lines) + '\n')
    print(f'{path} -> {folder}')
    return True


def main(argv):
    files, out, rom = [], None, None
    i = 0
    while i < len(argv):
        if argv[i] == '-o' and i + 1 < len(argv):
            out = argv[i + 1]
            i += 2
        elif argv[i] == '--rom' and i + 1 < len(argv):
            rom = argv[i + 1]
            i += 2
        else:
            files.append(argv[i])
            i += 1
    if not files:
        print(__doc__)
        return 1
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    palette = read_rom_palette(rom or os.path.join(root, 'orig', 'usa', 'game.nds')) or DEFAULT_PALETTE
    ok = True
    for f in files:
        if os.path.isdir(f):
            for name in sorted(os.listdir(f)):
                if name.lower().endswith('.mio'):
                    ok &= dump(os.path.join(f, name), out, palette)
        else:
            ok &= dump(f, out, palette)
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
