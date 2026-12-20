#!/usr/bin/env python3
"""Draws every picture of Crypt Escape and writes its rules.txt and music.txt.

    python "test_mio_games/source/Crypt Escape/make_art.py"      (about half a minute)
    python scripts/mio_build.py "test_mio_games/source/Crypt Escape"

A maze in the first person on an engine that only knows 15 flat objects with
one switch each. docs/mio_build.md tells how it works; in short:

- The small map below the view is the maze. It is one object, and the engine
  tests contact by the pixel, so walls are looked up in its picture.
- "You" is a dot on it. Four sensors hang on the dot (ahead, two ahead, left,
  right) and turn their switch on while they touch a wall.
- The compass is two switches, which belong to the map and to the torch. Every
  tick the sensors go to the side of the dot that the compass says.
- A step is "swap places": the dot and the sensor ahead trade places.
- The view is three columns side by side. They show one of their pictures by the
  sensors' switches, or all three together the pictures of a step. They are
  also the buttons: left, forward and right.
- A way ahead is a patch on the middle column, and a wall behind that way is a
  smaller patch on the patch.
"""
import math
import os
import sys
from multiprocessing import Pool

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
MAP_X, MAP_Y, CELL = 80, 90, 2          # the map's top left pixel on the stage
DIRECTIONS = [(0, -1), (1, 0), (0, 1), (-1, 0)]   # north, east, south, west

# The view: the top 80 lines. Its first 64 belong to the columns; the rest is the
# floor at the player's feet, in the dark, so that it need not move.
VIEW_HEIGHT, COLUMN = 80, 64
STEPS = 0.48, 0.80                      # how far the eye has come in the pictures of a step
ARCH_AT, FAR_AT = (96, 34), (96, 32)    # the middles of the two patches, 32 x 32
TORCH_AT = 73, 18
KEY_AT = 30, 105
CENTRE = 96, 40                         # where the ghost stands


# ---- Pictures ------------------------------------------------------------------

def save(name, pixels):
    path = os.path.join(HERE, *name.split('/'))
    os.makedirs(os.path.dirname(path), exist_ok=True)
    write_png(path, len(pixels[0]), len(pixels),
              [[DEFAULT_PALETTE[v] + (255,) if v else (0, 0, 0, 0) for v in row] for row in pixels])


def crop(pixels, x, y, size):
    return [row[x:x + size] for row in pixels[y:y + size]]


def patch(new, old, at):
    """The 32 x 32 pixels around at that make new out of old; they have to be enough."""
    left, top = at[0] - 16, at[1] - 16
    for y in range(COLUMN):
        for x in range(192):
            inside = left <= x < left + 32 and top <= y < top + 32
            assert inside or new[y][x] == old[y][x], f'({x}, {y}) is outside the patch'
    return [[a if a != b else 0 for a, b in zip(p, q)] for p, q in zip(crop(new, left, top, 32), crop(old, left, top, 32))]


PALETTES = {
    'stone': (BLACK, GRAY, SILVER, WHITE, CREAM, ORANGE, RUST),
    'fire': (RED, ORANGE, YELLOW, WHITE),
    'cloth': (BLACK, RED, RUST, CREAM),
    'sky': tuple(range(1, 15)),
}
mixes = {}


def dither(color, x, y, palette='stone'):
    """The palette colour for an (r, g, b) at a pixel: two colours in quarters that
    come close to it. Colours far apart cost extra, because they look like noise."""
    key = palette, tuple(min(max(int(c), 0), 255) >> 2 for c in color)
    if key not in mixes:
        want, best, weight = [c * 4 + 2 for c in key[1]], None, (3, 5, 2)
        for a in PALETTES[palette]:
            for b in PALETTES[palette]:
                first, second = DEFAULT_PALETTE[a], DEFAULT_PALETTE[b]
                apart = sum((p - q) ** 2 * k for p, q, k in zip(first, second, weight))
                for n in (2, 4, 6, 8) if a != b else (0,):
                    t = n / 16
                    off = sum((p + (q - p) * t - w) ** 2 * k for p, q, w, k in zip(first, second, want, weight))
                    score = off + apart * t * (1 - t) * 0.16
                    if best is None or score < best[0]:
                        best = score, a, b, n
        mixes[key] = best[1:]
    a, b, n = mixes[key]
    return b if BAYER[y % 4 * 4 + x % 4] < n else a


def noise(*at):
    """A fixed random number 0..1 for a place."""
    n = 2166136261
    for v in at:
        n = (n ^ int(v) & 0xffffffff) * 16777619 & 0xffffffff
        n ^= n >> 13
    return (n * 2654435761 & 0xffffffff) / 2 ** 32


def smooth(a, b, v):
    """0 up to a, 1 from b on, and a soft change between them."""
    t = min(max((v - a) / (b - a), 0), 1)
    return t * t * (3 - 2 * t)


# ---- The crypt, by ray tracing ---------------------------------------------------
#
# Every cell of the maze is a room with the same four walls, 1 apart, each of
# them either solid or with an archway. x goes right, y up, z ahead. FOCAL is
# such that the wall ahead is exactly as wide as the middle column.

HALF, THICK, HEIGHT = 0.42, 0.16, 0.52      # half a room, a wall, the ceiling
ARCH_W, ARCH_SPRING, ARCH_TOP, RIM = 0.165, 0.255, 0.365, 0.04
EYE_Y, EYE_Z, FOCAL, HORIZON = 0.25, -0.82, 94.5, 30
TORCH = (-0.30, 0.40, 0.22)                 # a bit off the wall ahead, for softer light
ROW, LONG = HEIGHT / 6, 0.21                # a block of stone


def arch_top(u):
    """Height of the archway u from its middle, or less than 0 beside it."""
    if abs(u) >= ARCH_W:
        return -1
    return ARCH_SPRING + (ARCH_TOP - ARCH_SPRING) * math.sqrt(1 - (u / ARCH_W) ** 2)


def wall_color(u, y, seed, pixel):
    """Stone blocks. pixel is the size of one here: no joint is thinner."""
    row = math.floor(y / ROW)
    along = u / LONG + (row & 1) * 0.5 + 7
    column = math.floor(along)
    up = y / ROW - row
    beside, above = min(along - column, column + 1 - along) * LONG, min(up, 1 - up) * ROW
    joint = max(0.005, pixel * 0.55)
    if beside < joint or above < joint:
        return 40, 34, 34
    tone = 0.80 + 0.34 * noise(row, column, seed)
    if above < joint + max(0.007, pixel):
        tone *= 1.22 if up > 0.5 else 0.78
    return 176 * tone, 162 * tone, 154 * tone


def rim_color(u, y, seed):
    angle = math.atan2(max(y - ARCH_SPRING, 0), u) if y > ARCH_SPRING else (0 if u > 0 else math.pi)
    stone = angle * 2.9 if y > ARCH_SPRING else y / 0.088
    part = stone - math.floor(stone)
    tone = 1.12 + 0.2 * noise(math.floor(stone), u > 0, seed) if 0.10 < part < 0.92 else 0.4
    return 238 * tone, 216 * tone, 184 * tone


def floor_color(x, z, pixel):
    a, b = x / 0.28 + 20.5, z * 3 + 20
    i, j = math.floor(a), math.floor(b)
    tone = (0.66 if (i + j) & 1 else 1.0) + 0.10 * noise(i, j % 3, 3)
    joint = max(0.010, pixel * 0.6)
    if min(a - i, i + 1 - a) * 0.28 < joint or min(b - j, j + 1 - b) / 3 < joint * 1.6:
        tone *= 0.35
    return 190 * tone, 156 * tone, 126 * tone


def ceiling_color(x, z, pixel):
    beam = z / 0.5 + 20.25                  # one across, twice a room
    if beam - math.floor(beam) < 0.22:
        return 150, 92, 48
    a = x / 0.14 + 20
    i = math.floor(a)
    tone = 0.45 + 0.2 * noise(i, 9)
    if min(a - i, i + 1 - a) * 0.14 < max(0.006, pixel * 0.5):
        tone *= 0.3
    return 150 * tone, 96 * tone, 56 * tone


def flame_color(u, up, sway=0.0):
    """The flame of a torch: u from its middle and up its height, both 0..1."""
    if not 0 <= up <= 1:
        return None
    u -= sway * up * up
    half = math.sin(math.pi * min((up + 0.18) / 1.2, 1) ** 0.75)
    if abs(u) > half:
        return None
    heat = abs(u) / max(half, 1e-3) * 0.75 + up * 0.45
    return WHITE if heat < 0.22 else YELLOW if heat < 0.5 else ORANGE if heat < 0.82 else RED


SKULL = ['.#####.', '#######', '#..#..#', '#..#..#', '###.###', '.#####.', '.#.#.#.']


def decal(u, y, burning):
    """What hangs on a wall ahead, (colour, kind) or None: a torch and a cloth."""
    if burning:
        fire = flame_color((u + 0.30) / 0.042, (y - 0.315) / 0.125)
        if fire:
            return DEFAULT_PALETTE[fire], 'fire'
    if abs(u + 0.30) < 0.030 and 0.295 < y < 0.318:
        return (70, 70, 76), 'stone'
    if abs(u + 0.30) < 0.015 and 0.20 < y < 0.318:
        return (150, 70, 20), 'stone'
    v = u - 0.31
    if abs(v) < 0.075 and 0.425 < y < 0.440:
        return (255, 190, 70), 'stone'
    if abs(v) < 0.062 and 0.17 + 0.035 * (1 - abs(abs(v) / 0.062 - 0.5) * 2) < y <= 0.425:
        i, j = math.floor(v / 0.0132 + 3.5), math.floor((0.365 - y) / 0.0132)
        if 0 <= i < 7 and 0 <= j < 7 and SKULL[j][i] == '#':
            return (255, 222, 156), 'cloth'
        return ((130, 10, 0) if abs(v) > 0.046 else (240, 10, 5)), 'cloth'
    return None


def light(point, normal, room, distance):
    """What reaches a point: its room's torch, the player's own, and a little blue."""
    to = [t + r - p for t, r, p in zip(TORCH, (room[0], 0, room[1]), point)]
    far = math.sqrt(sum(c * c for c in to)) + 1e-6
    lit = max(0.15, sum(a * b for a, b in zip(to, normal)) / far) * 0.16 / (far * far + 0.07)
    own = 0.92 / (0.62 + distance * distance * 0.62)
    fog = math.exp(-0.42 * max(distance - 1.0, 0))
    return ((lit * 1.25 + own + 0.05) * fog, (lit * 0.88 + own * 0.92 + 0.05) * fog, (lit * 0.45 + own * 0.84 + 0.06) * fog)


def outside(dx, dy):
    """Morning, for the way out: dx and dy are the slope of the ray."""
    hill = -0.075 + 0.035 * math.sin(dx * 13 + 1) + 0.02 * math.sin(dx * 31)
    if dy < hill - 0.06:
        shadow = 1 - 0.4 * noise(dx * 300, dy * 500)
        return 115 * shadow, 213 * shadow, 57 * shadow
    if dy < hill:
        return 8, 148, 82
    sun = math.hypot(dx - 0.05, dy - 0.045)
    if sun < 0.04:
        return 255, 255, 235
    glow = math.exp(-sun * 13)
    t = min(max((dy + 0.1) / 0.3, 0), 1)
    sky = 170 - 130 * t, 215 - 70 * t, 235 - 20 * t
    return tuple(a + (b - a) * glow for a, b in zip(sky, (255, 250, 150)))


def trace(dx, dy, dz, open_walls, start_z, burning):
    """(colour, kind) along a ray. open_walls(room, side) tells the archways."""
    px, py, pz, room, gone = 0.0, EYE_Y, start_z, (0, 0), 0.0

    def shade(color, point, normal, distance, kind='stone'):
        return [c * k for c, k in zip(color, light(point, normal, room, distance))], kind

    for _ in range(4):
        # Where the ray leaves the room: side walls, the wall ahead, floor, ceiling.
        hits = [((room[1] + HALF - pz) / dz, 'ahead')]
        if dx:
            face = room[0] + (HALF if dx > 0 else -HALF)
            hits.append(((face - px) / dx, 'right' if dx > 0 else 'left'))
        if dy:
            hits.append((((HEIGHT if dy > 0 else 0) - py) / dy, 'ceiling' if dy > 0 else 'floor'))
        t, side = min(h for h in hits if h[0] > -1e-9)
        x, y, z, gone = px + dx * t, py + dy * t, pz + dz * t, gone + t
        pixel = gone / FOCAL
        if side == 'floor':
            return shade(floor_color(x, z, pixel), (x, y, z), (0, 1, 0), gone)
        if side == 'ceiling':
            return shade(ceiling_color(x, z, pixel), (x, y, z), (0, -1, 0), gone)
        ahead = side == 'ahead'
        u = x - room[0] if ahead else (z - room[1]) * (-1 if side == 'right' else 1)
        normal = {'ahead': (0, 0, -1), 'left': (1, 0, 0), 'right': (-1, 0, 0)}[side]
        seed = {'ahead': 1, 'left': 2, 'right': 3}[side]
        is_open = open_walls(room, side)
        if not is_open or y > arch_top(u):
            if is_open and abs(u) < ARCH_W + RIM and (
                    y < ARCH_SPRING or math.hypot(u / (ARCH_W + RIM), (y - ARCH_SPRING) / (ARCH_TOP + RIM - ARCH_SPRING)) < 1):
                return shade(rim_color(u, y, seed), (x, y, z), normal, gone)
            thing = decal(u, y, burning or room != (0, 0)) if ahead else None
            if thing and thing[1] == 'fire':
                return thing
            if thing:
                return shade(thing[0], (x, y, z), normal, gone, thing[1])
            return shade(wall_color(u, y, seed, pixel if ahead else pixel / max(abs(dx), 0.2)), (x, y, z), normal, gone)
        # Through the archway: its inside is followed in small steps.
        length = THICK / abs(dz if ahead else dx)
        for k in range(1, 25):
            s = length * k / 24
            qx, qy, qz = x + dx * s, y + dy * s, z + dz * s
            w = qx - room[0] if ahead else qz - room[1]
            if qy <= 0:
                return shade(floor_color(qx, qz, pixel), (qx, 0, qz), (0, 1, 0), gone + s)
            if qy > arch_top(w):
                bend = (-math.copysign(1, w), 0) if qy < ARCH_SPRING else (-w / ARCH_W, -(qy - ARCH_SPRING) / (ARCH_TOP - ARCH_SPRING))
                inner = (bend[0], bend[1], 0) if ahead else (0, bend[1], bend[0])
                return shade((84, 76, 65), (qx, qy, qz), inner, gone + s)
        if is_open == 'outside':
            return outside(dx / dz, dy / dz), 'sky'
        px, py, pz, gone = x + dx * length, y + dy * length, z + dz * length, gone + length
        room = {'ahead': (room[0], room[1] + 1), 'left': (room[0] - 1, room[1]), 'right': (room[0] + 1, room[1])}[side]
    return (0, 0, 0), 'stone'


def view(step=0.0, sides=False, ahead=False, beyond=False):
    """The view as a picture. step is how far the eye has walked; the torch of this
    room burns only then, because at rest its flame is an object."""
    walls = {((0, 0), 'left'): sides, ((0, 0), 'right'): sides, ((0, 0), 'ahead'): ahead, ((0, 1), 'ahead'): beyond}
    out = []
    for y in range(VIEW_HEIGHT):
        out.append([])
        for x in range(192):
            total, kinds = [0, 0, 0], []
            for ox, oy in ((0.25, 0.25), (0.75, 0.25), (0.25, 0.75), (0.75, 0.75)):
                dx, dy = (x + ox - 96) / FOCAL, (HORIZON - y - oy) / FOCAL
                size = math.sqrt(dx * dx + dy * dy + 1)
                color, kind = trace(dx / size, dy / size, 1 / size, lambda *wall: walls.get(wall, False), EYE_Z + step, step > 0)
                total = [a + b / 4 for a, b in zip(total, color)]
                kinds.append(kind)
            kind = max(kinds, key=kinds.count)
            if kind != 'fire':                   # the light does not reach the edges
                dark = (1 - 0.74 * smooth(48, 100, abs(x + 0.5 - 96))) * (1 - 0.9 * smooth(50, 80, y))
                total = [c * dark for c in total]
            out[-1].append(dither(total, x, y, kind))
    return out


# ---- The ghost, also in three dimensions -------------------------------------------
#
# It is made of balls and rods that melt into each other. Each function tells how
# far a point is from a surface; a ray may go that far without hitting anything.

def ball(p, c, r):
    """About the distance to an ellipsoid with the middle c and the half sizes r."""
    x, y, z = (p[0] - c[0]) / r[0], (p[1] - c[1]) / r[1], (p[2] - c[2]) / r[2]
    k = math.sqrt(x * x + y * y + z * z)
    g = math.sqrt((x / r[0]) ** 2 + (y / r[1]) ** 2 + (z / r[2]) ** 2)
    return k * (k - 1) / g if g > 1e-9 else -min(r)


def rod(p, a, b, thick_a, thick_b):
    ab = [v - u for u, v in zip(a, b)]
    ap = [v - u for u, v in zip(a, p)]
    t = min(max(sum(u * v for u, v in zip(ap, ab)) / sum(u * u for u in ab), 0), 1)
    return math.sqrt(sum((u - v * t) ** 2 for u, v in zip(ap, ab))) - (thick_a + (thick_b - thick_a) * t)


def join(a, b, k):
    """Both, with a soft seam k wide."""
    h = max(k - abs(a - b), 0) / k
    return min(a, b) - h * h * k / 4


def cut(a, b, k):
    """a without b."""
    return -join(-a, b, k)


EYE = 0.140, 0.0, 0.112, 0.100              # of the skull: its middle and half sizes


def skull(p, gape):
    q = abs(p[0]), p[1], p[2]
    d = ball(p, (0, 0.13, -0.02), (0.325, 0.33, 0.36))
    d = join(d, ball(q, (0.19, -0.13, 0.17), (0.125, 0.075, 0.15)), 0.07)       # cheekbones
    d = join(d, ball(p, (0, -0.20, 0.15), (0.155, 0.12, 0.17)), 0.06)           # upper jaw
    d = join(d, ball(q, (0.13, 0.100, 0.27), (0.14, 0.040, 0.09)), 0.04)        # brows
    slant = q[1] - (q[0] - EYE[0]) * 0.30
    d = cut(d, ball((q[0], slant, q[2]), (EYE[0], EYE[1], 0.33), (EYE[2], EYE[3], 0.2)), 0.02)
    d = cut(d, ball(q, (0.0, -0.125, 0.36), (0.045, 0.055, 0.14)), 0.015)       # nose
    d = cut(d, ball(q, (0.27, -0.25, 0.12), (0.10, 0.10, 0.25)), 0.05)          # hollow cheeks
    low = -0.345 - gape
    jaw = ball(p, (0, low, 0.13), (0.150, 0.080, 0.16))
    jaw = join(jaw, rod(q, (0.225, -0.14, 0.0), (0.13, low, 0.10), 0.030, 0.045), 0.04)
    return min(d, jaw)


# The size of the skull, its height and how far it opens its mouth: twice the
# ghost, then the face that ends the game.
HEADS = (1.02, 0.42, 0.03), (1.02, 0.42, 0.12), (1.95, 0.24, 0.24)


def ghost(p, frame):
    """(distance, what is there): a hood, a cloak and two hands that reach for you."""
    size, height, gape = HEADS[frame]
    q = abs(p[0]), p[1], p[2]
    bone = skull((p[0] / size, (p[1] - height) / size, (p[2] - 0.16) / size), gape) * size
    fold = 0.030 * math.sin(p[0] * 19 + frame * 2.2 + p[1] * 3) + 0.018 * math.sin(p[0] * 8 - p[1] * 6)
    hood = ball(p, (0, 0.40, -0.06), (0.49, 0.50, 0.44))
    hood = join(hood, ball(p, (0.02, 0.84, -0.14), (0.15, 0.13, 0.22)), 0.18)
    hood = cut(hood, ball(p, (0, 0.33, 0.42), (0.365, 0.46, 0.60)), 0.04)
    body = ball(p, (0, -0.42, -0.14), (0.64, 0.42, 0.34))
    body = join(body, ball(p, (0, -1.1, -0.14), (0.50, 0.80, 0.30)), 0.2) + fold
    cloth = join(hood, body, 0.12)
    up = 0.05 * frame
    cloth = join(cloth, rod(q, (0.58, -0.42, 0.05), (0.72, -0.34 + up, 0.40), 0.16, 0.12) + fold * 0.5, 0.10)
    cloth = join(cloth, ball(q, (0.76, -0.62 + up, 0.30), (0.12, 0.34, 0.10)) + fold, 0.06)     # a sleeve
    hand = rod(q, (0.72, -0.30 + up, 0.46), (0.73, -0.16 + up, 0.52), 0.050, 0.075)
    for k, (lean, long) in enumerate(((-0.75, 0.85), (-0.27, 1.12), (0.20, 1.15), (0.68, 0.95))):
        lean += 0.10 * frame * (k - 1.5)
        root = 0.73 + 0.064 * (k - 1.5), -0.10 + up + 0.02 * math.cos(lean), 0.54
        knuckle = root[0] + 0.17 * long * math.sin(lean), root[1] + 0.17 * long * math.cos(lean), 0.62
        claw = knuckle[0] + 0.04 * math.sin(lean) - 0.07, knuckle[1] + 0.15 * long, 0.74
        hand = min(hand, rod(q, root, knuckle, 0.026, 0.030), rod(q, knuckle, claw, 0.028, 0.006))
    knuckle = 0.53, -0.14 + up, 0.60
    hand = min(hand, rod(q, (0.67, -0.20 + up, 0.53), knuckle, 0.032, 0.030), rod(q, knuckle, (0.50, up, 0.70), 0.028, 0.006))
    return min((bone, 'bone'), (hand, 'hand'), (cloth, 'cloth'))


def face(p, frame):
    size, height, gape = HEADS[frame]
    bone = skull((p[0] / size, (p[1] - height) / size, p[2] / size), gape) * size
    hood = ball(p, (0, 0.10, -0.55), (1.0, 1.0, 0.7)) + 0.03 * math.sin(p[0] * 13 + p[1] * 3)
    hood = cut(hood, ball(p, (0, 0.05, 0.1), (0.80, 0.97, 1.3)), 0.06)
    return min((bone, 'bone'), (hood, 'cloth'))


def look(thing, frame, sx, sy):
    """(what, how bright, how near) a point of the picture is, or None."""
    def far(p):
        return thing(p, frame)

    z = 1.3
    for _ in range(70):
        d, what = far((sx, sy, z))
        if d < 0.004:
            break
        z -= max(d * 0.8, 0.004)
        if z < -0.9:
            return None
    else:
        return None
    p, e = (sx, sy, z), 0.006
    n = [far((sx + e * (k == 0), sy + e * (k == 1), z + e * (k == 2)))[0] -
         far((sx - e * (k == 0), sy - e * (k == 1), z - e * (k == 2)))[0] for k in range(3)]
    size = math.sqrt(sum(c * c for c in n)) or 1
    n = [c / size for c in n]
    sky = 1.0                                    # less of it in the hollows
    for h in (0.05, 0.12, 0.22):
        sky -= max(h - far(tuple(c + v * h for c, v in zip(p, n)))[0], 0) / h * 0.33
    key = max(sum(a * b for a, b in zip(n, (-0.48, 0.62, 0.62))), 0)
    edge = 0.5 * (1 - max(n[2], 0)) ** 2 if what == 'cloth' and n[0] > 0.1 else 0
    return what, (0.16 + 0.95 * key) * max(sky, 0) + edge, z


# The colours of each thing from dark to bright, and where they change.
RAMPS = {'bone': ((BLACK, GRAY, SILVER, WHITE), (0.20, 0.50, 0.80)),
         'hand': ((BLACK, GRAY, SILVER, WHITE), (0.16, 0.42, 0.66)),
         'cloth': ((BLACK, BLUE, TEAL, WHITE), (0.56, 0.98, 1.5))}


def figure(frame):
    """A picture of the ghost (0 and 1) or its face (2)."""
    thing = ghost if frame < 2 else face
    size, height, gape = HEADS[frame]
    big = size > 1.5
    pic = [[0] * 64 for _ in range(64)]

    def on_skull(x, y):
        return (x - 31.5) / 32 / size, ((31.5 - y) / 32 - height) / size

    for y in range(64):
        for x in range(64):
            hits = [look(thing, frame, (x + ox - 32) / 32, (32 - y - oy) / 32) for ox, oy in ((.25, .25), (.75, .25), (.25, .75), (.75, .75))]
            hits = [h for h in hits if h]
            if len(hits) < 2:
                continue
            what = max(RAMPS, key=lambda w: sum(h[0] == w for h in hits))
            hits = [h for h in hits if h[0] == what]
            tone = sum(h[1] for h in hits) / len(hits) + (BAYER[y % 4 * 4 + x % 4] / 15 - 0.5) * (0.15 if what == 'cloth' else 0.10)
            colors, limits = RAMPS[what]
            pic[y][x] = colors[sum(tone > v for v in limits)]
            # What is too small for light and shadow: the dark in the hood, eyes and nose.
            u, v = on_skull(x, y)
            u = abs(u)
            slant = v - (u - EYE[0]) * 0.30
            if what == 'cloth' and u < 0.36 and -0.45 - gape < v < 0.45 and hits[0][2] < 0.25:
                pic[y][x] = BLACK
            if what == 'bone' and (((u - EYE[0]) / EYE[2]) ** 2 + ((slant - EYE[1]) / EYE[3]) ** 2 < 0.92 or
                                   (u / 0.045) ** 2 + ((v + 0.130) / 0.055) ** 2 < 1 and u < -0.02 - v * 0.5):
                pic[y][x] = BLACK

    # Teeth, the dark between them, and the fire in the eyes.
    wide = 3 if big else 1
    for x in range(64):
        u = on_skull(x, 0)[0]
        if abs(u) > 0.135:
            continue
        upper = -0.262 + 0.4 * u * u, -0.327 + 0.3 * u * u
        lower = -0.245 - gape - 0.2 * u * u, -0.300 - gape - 0.2 * u * u
        for y in range(64):
            v = on_skull(x, y)[1]
            for top, bottom in (upper, lower):
                if bottom < v < top:
                    gap = int(abs(x - 31.5)) % (wide + 1) >= wide
                    pic[y][x] = BLACK if gap else WHITE if not big or v > (top + bottom) / 2 else CREAM
            if lower[0] <= v <= upper[1]:
                pic[y][x] = BLACK
    for side in (-1, 1):
        cx, cy = 32 + side * (EYE[0] - 0.012) * size * 32, 32 - (EYE[1] - 0.012) * size * 32 - height * 32
        r = 2.5 if big else 1.25
        for y in range(64):
            for x in range(64):
                d = math.hypot(x + 0.5 - cx, y + 0.5 - cy) / r
                if d < 1.45:
                    pic[y][x] = RED if d > 1 else (YELLOW if big else ORANGE) if d > 0.55 else WHITE if big else YELLOW

    if not big:                                  # the cloak ends in rags
        for y in range(64):
            for x in range(64):
                hem = 66 - 8 * noise(x // 3, 5) - 5 * abs(math.sin(x * 0.40 + frame * 1.3)) - 4 * smooth(14, 30, abs(x - 32))
                if y > hem or y > hem - 8 and BAYER[y % 4 * 4 + x % 4] > (hem - y) * 2:
                    pic[y][x] = 0

    def edge(x, y):
        return any(0 <= y + j < 64 and 0 <= x + i < 64 and pic[y + j][x + i] for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)))
    return [[c or (BLACK if edge(x, y) else 0) for x, c in enumerate(row)] for y, row in enumerate(pic)]


# ---- Small things ------------------------------------------------------------------

def flame(frame):
    tall, sway = [(11.5, -0.35), (9.8, 0.5), (11.5, -0.35), (11.5, -0.35)][frame]      # two pictures, uneven
    return [[flame_color((x - 7.5) / 3.3, (15.5 - y) / tall, sway) or 0 for x in range(16)] for y in range(16)]


def dot(color):
    return [[color if 7 <= x <= 8 and 7 <= y <= 8 else 0 for x in range(16)] for y in range(16)]


KEY = ['..###...........', '.##.##..........', '.#...##########.', '.#...#######.##.', '.##.##.....#..#.', '..###......#..#.']


def key_picture():
    out = [[0] * 16 for _ in range(16)]
    for y, row in enumerate(KEY):
        for x, mark in enumerate(row):
            if mark == '#':
                out[y + 5][x] = ORANGE if y in (3, 5) else YELLOW
    return out


def map_picture():
    return [[SILVER if MAZE[y // CELL][x // CELL] == '#' else 0 for x in range(32)] for y in range(32)]


RELIEF = '''
.....#########.....
...##wwwwwwwss##...
..#wwwwwwwwwwsss#..
.#wwwwwwwwwwwwssg#.
.#wwwwwwwwwwwwssg#.
#wwwwwwwwwwwwwsssg#
#wwwwwwwwwwwwwsssg#
#ww####wwww####ssg#
#w######ww######sg#
#w##r###ww###r##sg#
#w######ww######sg#
#ww####w##w####ssg#
.#wwwww####wwwssg#.
..##www####wwsg##..
...#wwwwwwwwssg#...
...#w#w#w#w#s#g#...
...#w#w#w#w#s#g#...
...#############...
...#w#w#w#w#s#g#...
...#swswswswsgg#...
....##sssssgg##....
......#######......
'''.split()


def panel(pixels):
    """Below the view: a slab of stone with the map, a place for the key and a skull."""
    def recess(x0, y0, x1, y1):
        for y in range(y0 - 2, y1 + 2):
            for x in range(x0 - 2, x1 + 2):
                deep = min(x - x0, y - y0, x1 - 1 - x, y1 - 1 - y)
                late = x >= x1 or y >= y1
                pixels[y][x] = BLACK if deep >= 0 else (ORANGE if late else RUST) if deep == -1 else (RUST if late else ORANGE)

    for y in range(80, 128):
        for x in range(192):
            tone = 1.0 - 0.45 * smooth(82, 127, y) + 0.10 * noise(x // 2, y // 2)
            pixels[y][x] = (BLACK if y in (80, 82, 126, 127) or x in (60, 131) else SILVER if y == 81 or x in (61, 132) else
                            dither((118 * tone, 112 * tone, 112 * tone), x, y))
    for x, y in ((5, 87), (54, 87), (5, 121), (54, 121), (137, 87), (186, 87), (137, 121), (186, 121)):
        for j in range(3):
            for i in range(3):
                pixels[y - 1 + j][x - 1 + i] = BLACK if i == 2 or j == 2 else WHITE if i == j == 0 else SILVER
    recess(MAP_X, MAP_Y, MAP_X + 32, MAP_Y + 32)
    cx, cy = find('X')
    for y in range(CELL):
        for x in range(CELL):
            pixels[MAP_Y + cy * CELL + y][MAP_X + cx * CELL + x] = LIME
    # The place of the key shows its shape until it is there.
    recess(KEY_AT[0] - 12, KEY_AT[1] - 9, KEY_AT[0] + 12, KEY_AT[1] + 9)
    for y, row in enumerate(KEY):
        for x, mark in enumerate(row):
            if mark == '#':
                pixels[KEY_AT[1] - 3 + y][KEY_AT[0] - 8 + x] = GRAY
    for y, row in enumerate(RELIEF):
        for x, mark in enumerate(row):
            if mark != '.':
                pixels[93 + y][152 + x] = {'#': BLACK, 'g': GRAY, 's': SILVER, 'w': WHITE, 'r': RED}[mark]


def draw():
    jobs = {'closed': (view, 0), 'sides': (view, 0, True), 'near': (view, 0, False, True), 'far': (view, 0, False, True, True),
            'out': (view, 0, False, 'outside'), 'ghost 0': (figure, 0), 'ghost 1': (figure, 1), 'ghost 2': (figure, 2)}
    for i, step in enumerate(STEPS):
        jobs[f'step {i}'], jobs[f'step {i} near'] = (view, step, False, True, True), (view, step, False, True)
    with Pool(min(os.cpu_count() or 1, 6)) as pool:
        waiting = {name: pool.apply_async(job[0], job[1:]) for name, job in jobs.items()}
        seen = {name: result.get() for name, result in waiting.items()}

    stage = [row[:] for row in seen['closed']] + [[0] * 192 for _ in range(48)]
    panel(stage)
    save('background.png', stage)
    steps = [seen[f'step {i}'] for i in range(len(STEPS))]
    for number, name, x in ((10, 'WallL', 0), (11, 'Front', 64), (12, 'WallR', 128)):
        arts = [[seen['closed']], steps] if name == 'Front' else [[seen['closed']], [seen['sides']], steps]
        for a, frames in enumerate(arts, 1):
            for f, pixels in enumerate(frames, 1):
                picture = crop(pixels, x, 0, COLUMN)
                if name == 'Front' and a == 1:   # a hole for the flame, which burns behind this column
                    for burning in map(flame, range(4)):
                        for j, row in enumerate(burning):
                            for i, color in enumerate(row):
                                if color:
                                    picture[TORCH_AT[1] - 8 + j][TORCH_AT[0] - 8 + i - x] = 0
                save(f'objects/{number} {name}/art{a}_frame{f}.png', picture)
    save('objects/13 Arch/art1_frame1.png', patch(seen['far'], seen['closed'], ARCH_AT))
    save('objects/13 Arch/art2_frame1.png', patch(seen['out'], seen['closed'], ARCH_AT))
    save('objects/14 Far/art1_frame1.png', patch(seen['near'], seen['far'], FAR_AT))
    for i, pixels in enumerate(steps):
        save(f'objects/14 Far/art2_frame{i + 1}.png', patch(seen[f'step {i} near'], pixels, FAR_AT))

    save('objects/01 You/art1_frame1.png', dot(RED))
    save('objects/02 Ahead/art1_frame1.png', dot(ORANGE))
    for number, name in ((3, 'Beyond'), (4, 'SideL'), (5, 'SideR')):
        save(f'objects/{number:02d} {name}/art1_frame1.png', dot(BLACK))
    save('objects/06 Map/art1_frame1.png', map_picture())
    for i in range(4):
        save(f'objects/07 Torch/art1_frame{i + 1}.png', flame(i))
    for i in range(2):
        for art in (1, 2):
            save(f'objects/08 Ghost/art{art}_frame{i + 1}.png', dot(TEAL))
        for art in (1, 3):                       # 3 is the clock of a step; it is never seen
            save(f'objects/15 Spook/art{art}_frame{i + 1}.png', seen[f'ghost {i}'])
    save('objects/15 Spook/art2_frame1.png', seen['ghost 2'])
    save('objects/09 Key/art1_frame1.png', dot(YELLOW))
    save('objects/09 Key/art2_frame1.png', key_picture())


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
    layers = ['You', 'Ghost', 'Key', 'Map', 'Ahead', 'Beyond', 'SideL', 'SideR', 'Spook', 'Far', 'Arch', 'Front',
              'Torch', 'WallL', 'WallR']
    numbers = iter(range(1, 16))

    def thing(name, *lines):
        out.append(f'Object {next(numbers)}: "{name}" (layer {layers.index(name) + 1} from the front)')
        for line in lines:
            out.append(('        - ' if line.startswith('* ') else '  ') + line.removeprefix('* '))
        out.append('')

    def facing(d):
        return f'while "Torch" switch is {"ON" if d & 1 else "OFF"} & while "Map" switch is {"ON" if d & 2 else "OFF"}'

    # "Spook" keeps the time of a step: its switch is on as long as the pictures of
    # the step play, and until then every part of the view leaves its own alone.
    step = 'when "Front" switch turns ON & while "Ahead" switch is OFF & while game is not yet lost & while game is not yet won'
    still = 'while "Spook" switch is OFF'
    away = '* jump to (96, -100)'

    thing('You', 'Start: set art to art 1 and hold', f'Start: locate at {on_map("S")}',
          f'AI 1: {step}', '* swap places with "Ahead"', '* play Foot Stamp sound effect',
          'AI 2: when "Front" switch turns ON & while "Ahead" switch is ON', '* play Impact sound effect',
          f'AI 3: while "You" overlaps {cell_area("X")} & while "Key" switch is ON & {still} & while game is not yet lost', '* turn switch ON',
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
    # and changes at every turn; the map is the high bit. The flame is seen through
    # a hole in "Front", which the pictures of a step do not have. It hangs on
    # "Spook", so it goes out while the ghost is there.
    thing('Map', 'Start: set art to art 1 and hold', f'Start: locate at ({MAP_X + 16}, {MAP_Y + 16})',
          *[line for k, (button, low, high) in enumerate((('WallR', 'ON', 'OFF'), ('WallR', 'ON', 'ON'),
                                                          ('WallL', 'OFF', 'OFF'), ('WallL', 'OFF', 'ON')), 1)
            for line in (f'AI {k}: when "{button}" switch turns ON & while "Torch" switch is {low} & while "Map" switch is {high}',
                         f'* turn switch {"ON" if high == "OFF" else "OFF"}')])
    rest, walking = -200, -300                   # two places of "Spook" above the stage
    thing('Torch', 'Start: set art to art 1 and loop, fast',
          f'Start: attach to "Spook" ({TORCH_AT[0] - CENTRE[0]:+d}, {TORCH_AT[1] - rest:+d})',
          *[line for k, (button, now) in enumerate((('WallR', 'OFF'), ('WallR', 'ON'), ('WallL', 'OFF'), ('WallL', 'ON')), 1)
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
    thing('Key', 'Start: set art to art 1 and hold', f'Start: locate at {on_map("K")}',
          'AI 1: when "Key" touches "You"', '* turn switch ON', f'* jump to {KEY_AT}', '* change art to art 2 and hold',
          '* play Power Up sound effect',
          'AI 2: when "Ghost" switch turns ON & while game is not yet lost', '* play Gasp sound effect')

    def side(name, sensor, x):
        thing(name, 'Start: set art to art 1 and hold', f'Start: locate at ({x}, 32)',
              f'AI 1: while "{sensor}" switch is ON & {still}', '* change art to art 1 and hold',
              f'AI 2: while "{sensor}" switch is OFF & {still}', '* change art to art 2 and hold',
              'AI 3: while game is not yet won', '* turn switch OFF',
              f'AI 4: {step}', '* change art to art 3 and play, fastest',
              f'AI 5: when "{name}" is tapped & while game is not yet lost', '* turn switch ON')

    side('WallL', 'SideL', 32)
    thing('Front', 'Start: set art to art 1 and hold', 'Start: locate at (96, 32)',
          f'AI 1: {still}', '* change art to art 1 and hold', '* turn switch OFF',
          f'AI 2: {step}', '* change art to art 2 and play, fastest', '* turn switch OFF',
          'AI 3: when "Front" is tapped', '* turn switch ON',
          'AI 4: when "Arch" switch turns ON', '* turn switch ON',
          'AI 5: when "Far" switch turns ON', '* turn switch ON')
    side('WallR', 'SideR', 160)
    going = f'{still} & while game is not yet won'
    thing('Arch', 'Start: set art to art 1 and hold', 'Start: locate at (96, -100)',
          f'AI 1: while "Ahead" switch is ON & {going}', away, '* turn switch OFF',
          f'AI 2: while "Ahead" switch is OFF & {going}', f'* jump to {ARCH_AT}', '* turn switch OFF',
          f'AI 3: {step}', away,
          'AI 4: when "Arch" is tapped', '* turn switch ON',
          'AI 5: when game is won', '* change art to art 2 and hold', f'* jump to {ARCH_AT}', '* activate flash effect', '* play Victory sound effect')
    thing('Far', 'Start: set art to art 1 and hold', 'Start: locate at (96, -100)',
          f'AI 1: while "Ahead" switch is OFF & while "Beyond" switch is ON & {going}',
          '* change art to art 1 and hold', f'* jump to {FAR_AT}', '* turn switch OFF',
          f'AI 2: while "Ahead" switch is ON & {still}', away, '* turn switch OFF',
          f'AI 3: while "Beyond" switch is OFF & {still}', away, '* turn switch OFF',
          f'AI 4: {step} & while "Beyond" switch is ON', '* change art to art 2 and play, fastest',
          'AI 5: when "Far" is tapped', '* turn switch ON')

    # The ghost as the player sees it, its face at the end, and the clock of a step.
    hidden = '* change art to art 3 and play, fastest', f'* jump to ({CENTRE[0]}, {walking})'
    left, top = CENTRE[0] - 36, CENTRE[1] - 36
    thing('Spook', 'Start: set art to art 3 and play, fastest', f'Start: locate at ({CENTRE[0]}, {rest})',
          f'AI 1: {step}', *hidden, '* turn switch ON',
          'AI 2: while art is set to "Spook" art 3 & when art finishes playing', f'* jump to ({CENTRE[0]}, {rest})', '* turn switch OFF',
          f'AI 3: while "Ghost" switch is ON & while art is set to "Spook" art 3 & {still} & while game is not yet lost',
          '* change art to art 1 and loop, normal', f'* jump to {CENTRE}',
          'AI 4: when "Ghost" switch turns OFF & while game is not yet lost', *hidden,
          'AI 5: when game is lost', '* change art to art 2 and hold', f'* jump to {CENTRE}',
          f'* roam (wiggle) within area ({left}, {top})-({left + 72}, {top + 72}), anywhere, fast',
          '* play Scream sound effect', '* activate shake effect', '* turn switch OFF')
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
