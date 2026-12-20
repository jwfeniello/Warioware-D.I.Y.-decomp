#!/usr/bin/env python3
"""Draws every picture of Crypt Escape and writes its rules.txt and music.txt.

    python "examples/mio/Crypt Escape/make_art.py"      (some seconds)
    python scripts/mio_build.py "examples/mio/Crypt Escape"

A maze in the first person on an engine that only knows 15 flat objects with
one switch each. docs/mio_build.md tells how it works; in short:

- The small map in the corner is the maze. It is one object, and the engine
  tests contact by the pixel, so walls are looked up in its picture.
- "You" is a dot on it. Four sensors hang on the dot (ahead, two ahead, left,
  right) and turn their switch on while they touch a wall.
- The compass is two switches, which belong to the map and to the torch. Every
  tick the sensors go to the side of the dot that the compass says.
- A step is "swap places": the dot and the sensor ahead trade places.
- The walls on the screen show one of their pictures by the sensors' switches.
  They are also the buttons: left, right and forward.
"""
import math
import os
import random
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', '..', 'scripts'))
from mio_dump import DEFAULT_PALETTE, write_png  # noqa: E402

BLACK, CREAM, ORANGE, RUST, RED, PURPLE, TEAL, BLUE, GREEN, LIME, YELLOW, GRAY, SILVER, WHITE = range(1, 15)
BAYER = [0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5]

# The maze: # wall, S start, K key, X way out, G ghost. 16 cells of 2 pixels.
MAZE = '''
################
#G...........X##
#.#######.###.##
#.......#...#.##
###.###.#.#.####
#...#...#.#...##
#.###.#.#.###.##
#.#.......#.#.##
###.###.#.#.#.##
#...#.#.#.....##
#.###.#.#####.##
#.#...#.......##
#.#.###.#.###.##
#S........#K..##
################
################
'''.split()
MAP_X, MAP_Y, CELL = 158, 0, 2          # the map's top left pixel on the stage
DIRECTIONS = [(0, -1), (1, 0), (0, 1), (-1, 0)]   # north, east, south, west


# ---- Pictures ------------------------------------------------------------------

def save(name, pixels):
    path = os.path.join(HERE, *name.split('/'))
    os.makedirs(os.path.dirname(path), exist_ok=True)
    write_png(path, len(pixels[0]), len(pixels),
              [[DEFAULT_PALETTE[v] + (255,) if v else (0, 0, 0, 0) for v in row] for row in pixels])


def crop(pixels, x, y, size):
    return [row[x:x + size] for row in pixels[y:y + size]]


STONE = (BLACK, GRAY, SILVER, WHITE, CREAM, ORANGE, RUST, YELLOW)
ALL = tuple(range(1, 15))
mixes = {}


def dither(color, x, y, palette=STONE):
    """The palette colour for an (r, g, b) at a pixel: a mix of 16 that averages
    to the colour (Knoll's pattern dithering), laid out by a Bayer matrix."""
    key = palette, tuple(min(max(int(c), 0), 255) >> 2 for c in color)
    mix = mixes.get(key)
    if mix is None:
        want, error, mix = [c * 4 + 2 for c in key[1]], [0, 0, 0], []
        for _ in range(16):
            aim = [w + e * 0.55 for w, e in zip(want, error)]
            best = min(palette, key=lambda i: sum((a - b) ** 2 * k for a, b, k in zip(aim, DEFAULT_PALETTE[i], (3, 5, 2))))
            mix.append(best)
            error = [e + w - b for e, w, b in zip(error, want, DEFAULT_PALETTE[best])]
        mix.sort(key=lambda i: sum(c * k for c, k in zip(DEFAULT_PALETTE[i], (3, 6, 1))))
        mixes[key] = mix
    return mix[BAYER[y % 4 * 4 + x % 4]]


def noise(*at):
    """A fixed random number 0..1 for a place."""
    n = 2166136261
    for v in at:
        n = (n ^ int(v) & 0xffffffff) * 16777619 & 0xffffffff
        n ^= n >> 13
    return (n * 2654435761 & 0xffffffff) / 2 ** 32


# ---- The crypt, by ray tracing ---------------------------------------------------
#
# Every cell of the maze is a room with the same four walls, 1 apart, each of
# them either solid or with an archway. x goes right, y up, z ahead.

HALF, THICK, HEIGHT = 0.42, 0.16, 0.70      # half a room, a wall, the ceiling
ARCH_W, ARCH_SPRING, ARCH_TOP = 0.21, 0.29, 0.50
EYE_Y, EYE_Z, FOCAL, HORIZON = 0.40, -0.82, 137.0, 60
TORCH = (-0.365, 0.46, 0.27)            # a bit off the wall ahead, for softer light


def arch_top(u):
    """Height of the archway u from its middle, or less than 0 beside it."""
    if abs(u) >= ARCH_W:
        return -1
    return ARCH_SPRING + (ARCH_TOP - ARCH_SPRING) * math.sqrt(1 - (u / ARCH_W) ** 2)


def wall_color(u, y, seed):
    """Stone blocks, with a rim of long stones around where an archway may be."""
    row = math.floor(y / 0.0875)
    along = u / 0.19 + (row & 1) * 0.5 + 7
    column = math.floor(along)
    edge = min(along - column, column + 1 - along) * 0.19, min(y / 0.0875 - row, row + 1 - y / 0.0875) * 0.0875
    gap = min(edge)
    tone = 0.82 + 0.30 * noise(row, column, seed) + 0.04 * noise(u * 90, y * 90, seed)
    if gap < 0.0065:
        tone *= 0.22
    elif gap < 0.015:
        tone *= 1.16 if y / 0.0875 - row > 0.5 else 0.80
    return 168 * tone, 160 * tone, 160 * tone


def rim_color(u, y, seed):
    angle = math.atan2(max(y - ARCH_SPRING, 0), u) if y > ARCH_SPRING else (0 if u > 0 else math.pi)
    stone = angle * 4.2 if y > ARCH_SPRING else y / 0.085
    part = stone - math.floor(stone)
    tone = 1.05 + 0.2 * noise(math.floor(stone), u > 0, seed) if 0.10 < part < 0.94 else 0.35
    return 225 * tone, 205 * tone, 178 * tone


def floor_color(x, z):
    a, b = x / 0.21 + 20, z / 0.21 + 20
    i, j = math.floor(a), math.floor(b)
    gap = min(a - i, i + 1 - a, b - j, j + 1 - b)
    tone = (0.60 if (i + j) & 1 else 1.0) + 0.14 * noise(i, j, 3)
    if gap < 0.035:
        tone *= 0.45
    return 172 * tone, 148 * tone, 130 * tone


def ceiling_color(x, z):
    a = x / 0.14 + 20
    i = math.floor(a)
    tone = 0.62 + 0.25 * noise(i, 9) + 0.08 * noise(x * 30, z * 6, i)
    if min(a - i, i + 1 - a) < 0.06:
        tone *= 0.3
    return 150 * tone, 104 * tone, 66 * tone


def light(point, normal, room, distance):
    """What reaches a point: its room's torch, the player's own, and a little blue."""
    to = [t + r - p for t, r, p in zip(TORCH, (room[0], 0, room[1]), point)]
    far = math.sqrt(sum(c * c for c in to)) + 1e-6
    lit = max(0.12, sum(a * b for a, b in zip(to, normal)) / far) * 0.24 / (far * far + 0.09)
    own = 0.62 / (0.50 + distance * distance * 0.72)
    fog = math.exp(-0.36 * max(distance - 1.1, 0))
    own += 0.10 * (room != (0, 0))           # or nothing could be made out in the next room
    return ((lit * 1.20 + own + 0.06) * fog, (lit * 0.88 + own * 0.90 + 0.06) * fog, (lit * 0.50 + own * 0.80 + 0.07) * fog)


def outside(dx, dy):
    """Morning, for the way out: dx and dy are the slope of the ray."""
    hill = -0.075 + 0.035 * math.sin(dx * 13 + 1) + 0.02 * math.sin(dx * 31)
    if dy < hill - 0.10:
        shade = 1 - 0.5 * noise(dx * 300, dy * 500)
        if abs(dx - 0.03 + 0.05 * math.sin((dy + 0.1) * 24)) < 0.006 - (dy - hill + 0.10) * 0.42:
            return 255, 222, 156
        return 115 * shade, 213 * shade, 57 * shade
    if dy < hill:
        return 8, 148, 82
    sun = math.hypot(dx - 0.07, dy - 0.055)
    if sun < 0.042:
        return 255, 255, 235
    glow = math.exp(-sun * 13)
    t = min(max((dy + 0.1) / 0.3, 0), 1)
    sky = 170 - 130 * t, 215 - 70 * t, 235 - 20 * t
    return tuple(a + (b - a) * glow for a, b in zip(sky, (255, 250, 150)))


def trace(dx, dy, dz, open_walls, start_z):
    """The colour seen along a ray. open_walls(room, side) tells the archways."""
    px, py, pz, room, gone = 0.0, EYE_Y, start_z, (0, 0), 0.0
    for _ in range(4):
        # Where the ray leaves the room: side walls, the wall ahead, floor, ceiling.
        hits = []
        if dx:
            face = room[0] + (HALF if dx > 0 else -HALF)
            hits.append(((face - px) / dx, 'right' if dx > 0 else 'left'))
        hits.append(((room[1] + HALF - pz) / dz, 'ahead'))
        if dy:
            hits.append((((HEIGHT if dy > 0 else 0) - py) / dy, 'ceiling' if dy > 0 else 'floor'))
        t, side = min(h for h in hits if h[0] > -1e-9)
        x, y, z, gone = px + dx * t, py + dy * t, pz + dz * t, gone + t
        if side == 'floor':
            return shade(floor_color(x, z), (x, y, z), (0, 1, 0), room, gone)
        if side == 'ceiling':
            return shade(ceiling_color(x, z), (x, y, z), (0, -1, 0), room, gone)
        u = x - room[0] if side == 'ahead' else (z - room[1]) * (-1 if side == 'right' else 1)
        normal = {'ahead': (0, 0, -1), 'left': (1, 0, 0), 'right': (-1, 0, 0)}[side]
        is_open = open_walls(room, side)
        if not is_open or y > arch_top(u):
            rim = is_open and abs(u) < ARCH_W + 0.045 and y < ARCH_TOP + 0.045 and (
                y < ARCH_SPRING or math.hypot(u / (ARCH_W + 0.045), (y - ARCH_SPRING) / (ARCH_TOP + 0.045 - ARCH_SPRING)) < 1)
            seed = {'ahead': 1, 'left': 2, 'right': 3}[side]
            return shade(rim_color(u, y, seed) if rim else wall_color(u, y, seed), (x, y, z), normal, room, gone)
        # Through the archway: its inside is followed in small steps.
        length = THICK / abs(dz if side == 'ahead' else dx)
        for k in range(1, 25):
            s = length * k / 24
            qx, qy, qz = x + dx * s, y + dy * s, z + dz * s
            w = qx - room[0] if side == 'ahead' else qz - room[1]
            if qy <= 0:
                return shade(floor_color(qx, qz), (qx, 0, qz), (0, 1, 0), room, gone + s)
            if qy > arch_top(w):
                bend = (-math.copysign(1, w), 0) if qy < ARCH_SPRING else (-w / ARCH_W, -(qy - ARCH_SPRING) / (ARCH_TOP - ARCH_SPRING))
                inner = (bend[0], bend[1], 0) if side == 'ahead' else (0, bend[1], bend[0])
                stone = [c * 0.55 for c in rim_color(w, qy + (k // 12) * 0.04, 5)]
                return shade(stone, (qx, qy, qz), inner, room, gone + s)
        if is_open == 'outside':
            return outside(dx / dz, dy / dz)
        px, py, pz, gone = x + dx * length, y + dy * length, z + dz * length, gone + length
        room = {'ahead': (room[0], room[1] + 1), 'left': (room[0] - 1, room[1]), 'right': (room[0] + 1, room[1])}[side]
    return 0, 0, 0


def shade(color, point, normal, room, distance):
    return [c * k for c, k in zip(color, light(point, normal, room, distance))]


def view(open_walls, box=(0, 0, 192, 128), step=0.0):
    """The stage as a picture; pixels outside box stay 0. step is how far the eye has walked."""
    out = [[0] * 192 for _ in range(128)]
    for y in range(box[1], box[3]):
        for x in range(box[0], box[2]):
            total, colors = [0, 0, 0], STONE
            for ox, oy in ((0.25, 0.25), (0.75, 0.25), (0.25, 0.75), (0.75, 0.75)):
                dx, dy = (x + ox - 96) / FOCAL, (HORIZON - y - oy) / FOCAL
                size = math.sqrt(dx * dx + dy * dy + 1)
                color = trace(dx / size, dy / size, 1 / size, open_walls, EYE_Z + step)
                if isinstance(color, tuple) and any(color):
                    colors = ALL                 # the morning outside
                total = [a + b / 4 for a, b in zip(total, color)]
            out[y][x] = dither(total, x, y, colors)
    return out


# ---- Things ------------------------------------------------------------------------

def frame_around_map(pixels):
    for y in range(0, 35):
        for x in range(155, 192):
            edge = x in (155, 191) or y == 34
            pixels[y][x] = RUST if edge else ORANGE if x in (156, 190) or y == 33 else BLACK
    cx, cy = find('X')
    for y in range(CELL):
        for x in range(CELL):
            pixels[MAP_Y + cy * CELL + y][MAP_X + cx * CELL + x] = LIME


def banner(pixels):
    """A cloth with a skull to the right of the archway, where the torch is on the left."""
    for y in range(40, 74):
        for x in range(129, 142):
            if y == 40:
                pixels[y][x] = ORANGE
            elif 130 <= x <= 140 and y < 73 - abs(abs(x - 135) - 2.5):
                fold = x in (132, 138)
                pixels[y][x] = BLACK if x in (130, 140) else RUST if fold or (x + y) % 5 == 0 else RED
    skull = ['.###.', '#####', '#.#.#', '#####', '.#.#.']
    for j, row in enumerate(skull):
        for i, mark in enumerate(row):
            pixels[50 + j][133 + i] = CREAM if mark == '#' else BLACK


def torch_holder(pixels):
    for y in range(56, 68):
        for x in range(54, 58):
            pixels[y][x] = BLACK if x in (54, 57) or y == 67 else RUST
    for x in range(52, 60):
        pixels[56][x] = pixels[58][x] = BLACK
        pixels[57][x] = GRAY


def flame(frame):
    sway = [0, 1.1, 0, -1.1][frame]
    tall = [12.5, 11, 13.5, 11.5][frame]

    def pixel(x, y):
        up = 15 - y
        if up > tall:
            return 0
        middle = 7.5 + sway * (up / tall) ** 2 * 1.6
        half = 4.4 * math.sin(math.pi * min((up + 2.2) / (tall + 2.4), 1) ** 0.75)
        off = abs(x - middle) / max(half, 0.1)
        if off > 1:
            return 0
        heat = off * 0.75 + up / tall * 0.45
        return WHITE if heat < 0.22 else YELLOW if heat < 0.5 else ORANGE if heat < 0.82 else RED
    return [[pixel(x, y) for x in range(16)] for y in range(16)]


def ghost(frame):
    """It floats in the archway and lets the crypt shine through its hem."""
    lift = [0, 1][frame]

    def pixel(x, y):
        dx, dy = x - 31.5, y - 25 + lift
        body = dy < 0 and math.hypot(dx / 17, dy / 21) < 1
        hem = 30 + 4.5 * math.sin(dx * 0.62 + frame * 3.1) + 2 * math.sin(dx * 0.29)
        half = 17 + max(dy, 0) * 0.10
        if not body and not (0 <= dy < hem and abs(dx) < half):
            return 0
        for side in (-1, 1):
            if math.hypot((dx - side * 7) / 4.2, (dy + 3) / 6) < 1:
                return RED if math.hypot(dx - side * 6, dy + 2) < 1.6 else BLACK
        if math.hypot(dx / 5, (dy - 10) / (6.5 + frame)) < 1:
            return BLACK
        if dy > hem - 10 and BAYER[y % 4 * 4 + x % 4] > (hem - dy) * 1.6:
            return 0
        bright = 0.95 - 0.55 * (abs(dx) / half) ** 2 - 0.012 * max(dy, 0) + 0.12 * math.sin(dx * 0.62 + frame * 3.1) * (dy > 8)
        bright += 0.15 * (dx < -3)
        return dither([255 * bright * c for c in (0.80, 0.92, 1.05)], x, y, (BLUE, PURPLE, TEAL, SILVER, WHITE, GRAY))
    return [[pixel(x, y) for x in range(64)] for y in range(64)]


def scream(frame):
    """The last thing the player sees."""
    gape = [13, 16][frame]

    def pixel(x, y):
        dx, dy = x - 31.5 + [0, 1][frame], y - 31
        if math.hypot(dx / 31, dy / 32) > 1 or abs(dx) > 31 - max(dy - 4, 0) * 0.42:
            return 0
        for side in (-1, 1):
            e = math.hypot((dx - side * 13) / 8.5, (dy + 9 + side * dx * 0.12) / 10)
            if e < 1:
                r = math.hypot(dx - side * 11.5, dy + 7)
                return WHITE if r < 1.6 else RED if r < 4 else BLACK
            if e < 1.22:
                return GRAY if (x + y) & 1 else BLUE
        m = math.hypot(dx / 11.5, (dy - 15) / gape)
        if m < 1:
            return CREAM if abs(dy - 15) > gape * 0.62 and (x // 3) & 1 and m > 0.72 else RED if m < 0.45 and dy > 18 else BLACK
        if abs(dx) < 2.6 and 0 < dy < 4:
            return BLACK
        bright = 1.02 - 0.5 * math.hypot(dx / 31, dy / 32) ** 2 - 0.16 * noise(x // 2, y // 5, frame)
        return dither([255 * bright * c for c in (0.84, 0.94, 1.0)], x, y, (BLUE, PURPLE, TEAL, SILVER, WHITE, GRAY))
    return [[pixel(x, y) for x in range(64)] for y in range(64)]


def dot(color):
    return [[color if 7 <= x <= 8 and 7 <= y <= 8 else 0 for x in range(16)] for y in range(16)]


def key_picture():
    rows = ['..YYY...........', '.YY.YY..........', '.Y...YYYYYYYYYY.', '.Y...YOOOOOOYOY.', '.YY.YY......Y.Y.', '..YYY.......Y.Y.']
    out = [[0] * 16 for _ in range(16)]
    for y, row in enumerate(rows):
        for x, mark in enumerate(row):
            out[y + 5][x] = {'Y': YELLOW, 'O': ORANGE}.get(mark, 0)
    return out


def map_picture():
    return [[SILVER if MAZE[y // CELL][x // CELL] == '#' else 0 for x in range(32)] for y in range(32)]


def draw():
    def scene(left=False, right=False, ahead=False, beyond=False):
        walls = {((0, 0), 'left'): left, ((0, 0), 'right'): right, ((0, 0), 'ahead'): ahead, ((0, 1), 'ahead'): beyond}
        return lambda room, side: walls.get((room, side), False)

    closed = view(scene())
    sides = view(scene(left=True, right=True), (0, 32, 48, 128))
    for y, row in enumerate(view(scene(left=True, right=True), (144, 32, 192, 128))):
        sides[y][144:] = row[144:]
    middle = 64, 48, 128, 112
    one, two = view(scene(ahead=True), middle), view(scene(ahead=True, beyond=True), middle)
    out = view(scene(ahead='outside'), middle)
    walk = [view(scene(ahead=True, beyond=True), middle, step) for step in (0.34, 0.67)]
    for pixels in (closed, sides):
        frame_around_map(pixels)
    torch_holder(closed)
    banner(closed)
    save('background.png', closed)
    for number, name, x, y in ((9, 'WallL-1', 0, 32), (10, 'WallL-2', 0, 80), (11, 'WallR-1', 144, 32), (12, 'WallR-2', 144, 80)):
        save(f'objects/{number:02d} {name}/art1_frame1.png', crop(closed, x, y, 48))
        save(f'objects/{number:02d} {name}/art2_frame1.png', crop(sides, x, y, 48))
    for art, pixels in enumerate((closed, one, two), 1):
        save(f'objects/13 Front/art{art}_frame1.png', crop(pixels, 64, 48, 64))

    save('objects/01 You/art1_frame1.png', dot(RED))
    save('objects/02 Ahead/art1_frame1.png', dot(ORANGE))
    for number, name in ((3, 'Beyond'), (4, 'SideL'), (5, 'SideR')):
        save(f'objects/{number:02d} {name}/art1_frame1.png', dot(BLACK))
    save('objects/06 Map/art1_frame1.png', map_picture())
    for i in range(4):
        save(f'objects/07 Torch/art1_frame{i + 1}.png', flame(i))
        if i < 3:
            save(f'objects/08 Ghost/art1_frame{i + 1}.png', dot(PURPLE if i % 2 else TEAL))
        if i < 2:
            save(f'objects/08 Ghost/art2_frame{i + 1}.png', dot(TEAL))
            save(f'objects/14 Spook/art1_frame{i + 1}.png', ghost(i))
            save(f'objects/14 Spook/art4_frame{i + 1}.png', crop(walk[i], 64, 48, 64))
    save('objects/14 Spook/art2_frame1.png', scream(0))
    save('objects/14 Spook/art3_frame1.png', crop(out, 64, 48, 64))
    save('objects/14 Spook/art4_frame3.png', [[0] * 64 for _ in range(64)])
    save('objects/15 Key/art1_frame1.png', dot(YELLOW))
    save('objects/15 Key/art2_frame1.png', key_picture())


# ---- Rules --------------------------------------------------------------------------

def find(mark):
    return next((row.index(mark), y) for y, row in enumerate(MAZE) if mark in row)


def on_map(mark):
    """Where an object with a dot has to be to lie on a cell."""
    x, y = find(mark)
    return f'({MAP_X + x * CELL + 1}, {MAP_Y + y * CELL + 1})'


def cell_area(mark):
    x, y = find(mark)
    x, y = MAP_X + x * CELL, MAP_Y + y * CELL
    return f'area ({x}, {y})-({x + 1}, {y + 1})'


def rules():
    out = ['# Written by make_art.py.', '', 'Win when any group holds (every entry of the group):',
           '  group 1: "You" switch is ON', '']
    layers = ['You', 'Ghost', 'Key', 'Map', 'Ahead', 'Beyond', 'SideL', 'SideR', 'Spook', 'Torch', 'Front',
              'WallL-1', 'WallL-2', 'WallR-1', 'WallR-2']
    numbers = iter(range(1, 16))

    def thing(name, *lines):
        out.append(f'Object {next(numbers)}: "{name}" (layer {layers.index(name) + 1} from the front)')
        for line in lines:
            out.append(('        - ' if line.startswith('* ') else '  ') + line.removeprefix('* '))
        out.append('')

    def facing(d):
        return f'while "Torch" switch is {"ON" if d & 1 else "OFF"} & while "Map" switch is {"ON" if d & 2 else "OFF"}'

    thing('You', 'Start: set art to art 1 and hold', f'Start: locate at {on_map("S")}',
          'AI 1: when "Front" switch turns ON & while "Ahead" switch is OFF & while game is not yet lost',
          '* swap places with "Ahead"', '* play Foot Stamp sound effect',
          'AI 2: when "Front" switch turns ON & while "Ahead" switch is ON', '* play Impact sound effect',
          f'AI 3: when "You" touches {cell_area("X")} & while "Key" switch is ON & while game is not yet lost', '* turn switch ON',
          f'AI 4: when "You" touches {cell_area("X")} & while "Key" switch is OFF', '* play Incorrect sound effect')

    # A sensor: off every tick, then on again if it lies on a wall.
    for name, ahead, right in (('Ahead', 1, 0), ('Beyond', 2, 0), ('SideL', 0, -1), ('SideR', 0, 1)):
        lines = []
        for d, (fx, fy) in enumerate(DIRECTIONS):
            rx, ry = DIRECTIONS[(d + 1) % 4]
            lines += [f'AI {d + 1}: {facing(d)}',
                      f'* jump to "You" ({(fx * ahead + rx * right) * CELL:+d}, {(fy * ahead + ry * right) * CELL:+d}) and stay attached',
                      '* turn switch OFF']
        thing(name, 'Start: set art to art 1 and hold', f'Start: locate at {on_map("S")}', *lines,
              f'AI 5: while "{name}" overlaps "Map"', '* turn switch ON')

    # The compass counts 0 to 3 clockwise from north. The torch is its low bit
    # and changes at every turn; the map is the high bit.
    thing('Map', 'Start: set art to art 1 and hold', f'Start: locate at ({MAP_X + 16}, {MAP_Y + 16})',
          *[line for k, (button, low, high) in enumerate((('WallR-2', 'ON', 'OFF'), ('WallR-2', 'ON', 'ON'),
                                                          ('WallL-2', 'OFF', 'OFF'), ('WallL-2', 'OFF', 'ON')), 1)
            for line in (f'AI {k}: when "{button}" switch turns ON & while "Torch" switch is {low} & while "Map" switch is {high}',
                         f'* turn switch {"ON" if high == "OFF" else "OFF"}')])
    thing('Torch', 'Start: set art to art 1 and loop, fast', 'Start: locate at (56, 49)',
          *[line for k, (button, now) in enumerate((('WallR-2', 'OFF'), ('WallR-2', 'ON'), ('WallL-2', 'OFF'), ('WallL-2', 'ON')), 1)
            for line in (f'AI {k}: when "{button}" switch turns ON & while "Torch" switch is {now}',
                         f'* turn switch {"ON" if now == "OFF" else "OFF"}', '* play Swing sound effect')])

    # It goes straight at the player, through the walls, a little at a time. Its
    # pictures are its clock: art 1 is a rest, art 2 a glide.
    thing('Ghost', 'Start: set art to art 1 and play, slowest', f'Start: locate at {on_map("G")}',
          'AI 1: while art is set to "Ghost" art 1 & when art finishes playing & while game is not yet won',
          '* target "You", slowest', '* change art to art 2 and play, fastest', '* play Giggle sound effect',
          'AI 2: while art is set to "Ghost" art 2 & when art finishes playing',
          '* stop traveling', '* change art to art 1 and play, slowest',
          'AI 3: when "Ghost" touches "You" & while game is not yet won', '* end game in a loss',
          'AI 4: while game is not yet won', '* turn switch OFF',
          'AI 5: while "Ghost" overlaps "Ahead" & while game is not yet won', '* turn switch ON')

    for side, sensor, x in (('L', 'SideL', 24), ('R', 'SideR', 168)):
        for part, y in ((1, 56), (2, 104)):
            name = f'Wall{side}-{part}'
            lines = [f'AI 1: while "{sensor}" switch is ON', '* change art to art 1 and hold', '* turn switch OFF',
                     f'AI 2: while "{sensor}" switch is OFF', '* change art to art 2 and hold', '* turn switch OFF',
                     f'AI 3: when "{name}" is tapped & while game is not yet lost', '* turn switch ON']
            if part == 2:
                lines += [f'AI 4: when "Wall{side}-1" switch turns ON', '* turn switch ON']
            thing(name, 'Start: set art to art 1 and hold', f'Start: locate at ({x}, {y})', *lines)
    thing('Front', 'Start: set art to art 1 and hold', 'Start: locate at (96, 80)',
          'AI 1: while "Ahead" switch is ON', '* change art to art 1 and hold', '* turn switch OFF',
          'AI 2: while "Ahead" switch is OFF & while "Beyond" switch is ON', '* change art to art 2 and hold', '* turn switch OFF',
          'AI 3: while "Ahead" switch is OFF & while "Beyond" switch is OFF', '* change art to art 3 and hold', '* turn switch OFF',
          'AI 4: when "Front" is tapped', '* turn switch ON')

    # Four jobs for one object in front of the archway: the ghost, its face, the
    # morning outside, and the walk. The walk plays once and stays on its last
    # picture, which is empty, so nothing has to take it away.
    thing('Spook', 'Start: set art to art 1 and loop, normal', 'Start: locate at (96, -100)',
          'AI 1: when "Front" switch turns ON & while "Ahead" switch is OFF & while game is not yet lost & while game is not yet won',
          '* jump to (96, 80)', '* change art to art 4 and play, fastest',
          'AI 2: when "Ghost" switch turns ON & while game is not yet lost', '* jump to (96, 80)', '* change art to art 1 and loop, normal',
          '* play Gasp sound effect',
          'AI 3: when "Ghost" switch turns OFF & while game is not yet lost', '* jump to (96, -100)',
          'AI 4: when game is lost', '* change art to art 2 and hold', '* jump to (96, 72)',
          '* roam (wiggle) within area (60, 36)-(132, 108), anywhere, fast', '* play Scream sound effect', '* activate shake effect',
          'AI 5: when game is won', '* change art to art 3 and hold', '* jump to (96, 80)', '* activate flash effect',
          '* play Victory sound effect')
    thing('Key', 'Start: set art to art 1 and hold', f'Start: locate at {on_map("K")}',
          'AI 1: when "Key" touches "You"', '* turn switch ON', '* jump to (144, 9)', '* change art to art 2 and hold',
          '* play Power Up sound effect')
    with open(os.path.join(HERE, 'rules.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(out))


def music():
    """A slow organ over a bass that walks in half steps."""
    organ = '9 . . . . . . . 12 . . . . . . . 10 . . . . . . . 8 . . . 6 . . .'.split()
    second = '2 . . . . . . . 5 . . . . . . . 6 . . . . . . . 2 . . . 3 . . .'.split()
    bass = '14 . . 14 . . . . 13 . . 13 . . . . 12 . . 12 . . . . 11 . . 11 . . 10 .'.split()
    drip = '. . . . . . 24 . . . . . . . . . . . 21 . . . . . . . . . . 22 . .'.split()
    rest = ['.'] * 32
    beat = '0 . . . . . . . . . . . . . . . 0 . . 0 . . . . . . . . . . . .'.split()
    lines = ['120 BPM, 1 pattern(s)',
             'pattern 0: [Organ, Organ, Bass, Vibraphone] kit=Normal vol=[3, 2, 3, 1, 2] pan=[2, 2, 2, 3, 2]']
    for mark, rows in (('T', (organ, second, bass, drip)), ('D', (beat, rest, rest, rest))):
        for i, row in enumerate(rows):
            assert len(row) == 32
            lines.append(f'  {mark}{i + 1} ' + ''.join(f'{v:>2}' for v in row))
    with open(os.path.join(HERE, 'music.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(lines) + '\n')


if __name__ == '__main__':
    rules()
    music()
    if 'rules' not in sys.argv[1:]:
        draw()
