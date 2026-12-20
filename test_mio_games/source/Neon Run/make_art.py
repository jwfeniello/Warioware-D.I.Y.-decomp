#!/usr/bin/env python3
"""Draws every picture of Neon Run and writes its rules.txt and music.txt.

    python "test_mio_games/source/Neon Run/make_art.py"
    python scripts/mio_build.py "test_mio_games/source/Neon Run"

The tricks that make a 2D engine look 3D:
- the floor is a checkerboard in perspective whose 4 frames loop exactly, cut
  into four objects that are also the buttons the player taps;
- everything that comes closer is a set of pictures drawn at growing sizes;
- round things are shaded from a light and dithered down to the 14 colours.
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
HORIZON, LANE = 80, 48
CENTRES = [24, 72, 120, 168]


def ramp(colors, value, x, y):
    """The colour for value 0..1 along a ramp, dithered by position."""
    v = min(max(value, 0), 0.9999) * (len(colors) - 1)
    low = int(v)
    return colors[low + (v - low > (BAYER[y % 4 * 4 + x % 4] + 0.5) / 16)]


def picture(width, height, f):
    return [[f(x, y) or 0 for x in range(width)] for y in range(height)]


def save(name, pixels):
    path = os.path.join(HERE, *name.split('/'))
    os.makedirs(os.path.dirname(path), exist_ok=True)
    write_png(path, len(pixels[0]), len(pixels),
              [[DEFAULT_PALETTE[v] + (255,) if v else (0, 0, 0, 0) for v in row] for row in pixels])


def inside(points, x, y):
    """Whether a pixel's middle is in a polygon."""
    x, y, hit = x + 0.5, y + 0.5, False
    for (x1, y1), (x2, y2) in zip(points, points[1:] + points[:1]):
        if (y1 > y) != (y2 > y) and x < (x2 - x1) * (y - y1) / (y2 - y1) + x1:
            hit = not hit
    return hit


# ---- The stage -----------------------------------------------------------------

def sky():
    dice = random.Random(11)
    stars = {(dice.randrange(192), int(dice.random() ** 1.5 * 46)) for _ in range(60)}
    ridge = [62 + 7 * math.sin(x / 9) + 5 * math.sin(x / 4.1 + 2) + 4 * math.sin(x / 23) for x in range(192)]

    def pixel(x, y):
        if y >= HORIZON:
            return BLACK
        if y > ridge[x] + abs(x - 96) * -0.12 + 8:
            return BLUE if y < ridge[x] + abs(x - 96) * -0.12 + 9.2 else BLACK
        d = math.hypot(x - 95.5, y - 52)
        if d < 31:   # the sun, cut by bars that widen downwards
            if y > 44 and (y - 44) % 7 < (y - 44) / 8:
                return PURPLE
            return ramp([YELLOW, YELLOW, ORANGE, RED], (y - 22) / 58, x, y)
        if (x, y) in stars:
            return WHITE
        return ramp([BLACK, BLACK, BLUE, PURPLE, ORANGE], y / 84, x, y)
    return picture(192, 128, pixel)


def floor(frame):
    """The whole 192 x 48 floor, a quarter of a period further each frame."""
    def pixel(x, y):
        depth = 48 * 1.0 / (y + 0.9)               # rows near the horizon are far away
        if y < 2:
            return PURPLE if y == 0 else TEAL
        along = depth * 2.2 + frame / 4 * 2        # 2 squares are a period
        across = (x + 0.5 - 96) * (depth + 0.0) / 30
        check = (math.floor(along) + math.floor(across)) & 1
        # Thin bright seams between the near squares.
        if y > 14 and (abs(across - round(across)) < depth * 0.028):
            return TEAL
        if y < 7:
            return ramp([BLUE, PURPLE], 0.65 if check else 0.2, x, y)
        return ramp([BLUE, TEAL], 0.2, x, y) if check else BLACK
    return picture(192, 48, pixel)


# ---- Things ------------------------------------------------------------------

def boss(turn, hit=False):
    """A steel sphere with an eye inside a ring of spikes."""
    def pixel(x, y):
        dx, dy = x - 31.5, y - 31.5
        r, a = math.hypot(dx, dy), math.atan2(dy, dx)
        if r < 21:
            nx, ny = dx / 21, dy / 21
            nz = math.sqrt(max(0, 1 - nx * nx - ny * ny))
            light = max(0, nx * -0.5 + ny * -0.62 + nz * 0.62)
            if r > 19.8:
                return BLACK
            ex, ey = dx, dy - 1
            e = math.hypot(ex, ey * 1.15)
            if e < 12:
                if math.hypot(ex + 4, ey + 4) < 2.2:
                    return WHITE
                if hit:
                    return WHITE if e > 4 else RED
                if e > 10.8:
                    return BLACK
                if abs(ex) < 2.6 and e < 8.5:
                    return BLACK
                return ramp([YELLOW, ORANGE, RED, RUST], e / 11, x, y)
            if hit:
                return ramp([RED, ORANGE, YELLOW, WHITE], light, x, y)
            if abs(dy + 0.5) < 1 or abs(dx + 0.5) < 1:
                return BLACK
            return ramp([BLACK, GRAY, SILVER, WHITE, WHITE], light, x, y)
        # Eight spikes; the second frame is half a step further round.
        step = math.pi / 4
        off = (a + turn * step / 2) % step - step / 2
        tip = 31.5 - abs(off) * 52
        if r < 25:
            return (RED if hit else PURPLE) if r < 24 else BLACK
        if r < tip:
            if r > tip - 1.6:
                return BLACK
            return (YELLOW if hit else SILVER) if off < 0 else (ORANGE if hit else GRAY)
        return 0
    return picture(64, 64, pixel)


def blast(size, seed, power):
    """An explosion: a ragged ball, hot in the middle."""
    dice = random.Random(seed)
    waves = [(dice.randint(3, 9), dice.random() * 6.3, dice.random()) for _ in range(5)]
    half = size / 2

    def pixel(x, y):
        dx, dy = x + 0.5 - half, y + 0.5 - half
        a, r = math.atan2(dy, dx), math.hypot(dx, dy) / half
        edge = power * (0.74 + sum(math.sin(a * n + p) * w for n, p, w in waves) * 0.09)
        if r > edge:
            return 0
        return ramp([WHITE, YELLOW, YELLOW, ORANGE, RED, RUST], r / edge, x, y)
    return picture(size, size, pixel)


def fireball(radius):
    def pixel(x, y):
        dx, dy = x - 15.5, y - 15.5
        r = math.hypot(dx, dy) / radius
        if r > 1:
            return 0
        if r > 1 - 1.1 / radius:
            return RUST if radius < 8 else BLACK
        return ramp([WHITE, YELLOW, ORANGE, RED, RED], math.hypot(dx + radius * 0.28, dy + radius * 0.3) / radius / 1.25, x, y)
    return picture(32, 32, pixel)


def ship(roll):
    """The player's ship from behind; roll leans it."""
    c, s = math.cos(roll), math.sin(roll)

    def part(points):
        return [(15.5 + x * c - y * s + 0.5, 16 + x * s + y * c) for x, y in points]
    both = [1, -1]
    shapes = []
    for m in both:
        shapes += [(BLACK, part([(m * 2, -3), (m * 15.5, 5), (m * 15.5, 9), (m * 2, 7)])),
                   (SILVER, part([(m * 3, -1), (m * 14.5, 6), (m * 14.5, 7.6), (m * 3, 5)])),
                   (RED, part([(m * 10, 3.3), (m * 14.5, 6), (m * 14.5, 8), (m * 10, 7)])),
                   (BLACK, part([(m * 11.4, -5), (m * 14.6, -5), (m * 14.6, 7), (m * 11.4, 7)])),
                   (TEAL, part([(m * 12.3, -4), (m * 13.7, -4), (m * 13.7, 5), (m * 12.3, 5)]))]
    shapes += [(BLACK, part([(-5.5, -4), (-2.5, -11), (2.5, -11), (5.5, -4), (6, 6), (3.5, 9), (-3.5, 9), (-6, 6)])),
               (WHITE, part([(-4.4, -3.5), (-1.8, -10), (1.8, -10), (4.4, -3.5), (4.8, 5), (-4.8, 5)])),
               (BLUE, part([(-2.4, -4), (-1.2, -8), (1.2, -8), (2.4, -4), (1.8, -1), (-1.8, -1)])),
               (SILVER, part([(-4.4, 1), (4.4, 1), (4.8, 5), (-4.8, 5)])),
               (ORANGE, part([(-4, 3.5), (4, 3.5), (3.4, 8), (-3.4, 8)])),
               (YELLOW, part([(-2.4, 4.3), (2.4, 4.3), (2, 7.2), (-2, 7.2)]))]

    def pixel(x, y):
        found = 0
        for color, points in shapes:
            if inside(points, x, y):
                found = color
        return found
    return picture(32, 32, pixel)


def shot(reach, height, width):
    """Two bolts that close in on each other as they fly away."""
    def pixel(x, y):
        dx, dy = abs(abs(x - 15.5) - reach), abs(y - 15.5)
        if dy < height and dx < width * (1.15 - dy / height):
            return WHITE if dx < width * 0.4 and dy < height * 0.7 else LIME
        return 0
    return picture(32, 32, pixel)


def shadow():
    return picture(16, 16, lambda x, y: BLACK if math.hypot((x - 7.5) / 7.5, (y - 7.5) / 2.6) < 1 else 0)


def shield(level):
    """The boss's strength: four bars."""
    def pixel(x, y):
        if y in (0, 15) or x in (0, 15):
            return WHITE
        bar = (14 - y) // 3.5
        return (BLACK if (14 - y) % 3.5 < 0.6 else [RED, ORANGE, YELLOW, LIME][min(int(bar), 3)]) if bar < level else BLACK
    return picture(16, 16, pixel)


def draw():
    save('background.png', sky())
    for frame in range(4):
        rows = floor(frame)
        for n in range(4):
            save(f'objects/{n + 1:02d} Lane-{n + 1}/art1_frame{frame + 1}.png', [r[n * LANE:(n + 1) * LANE] for r in rows])

    idle, turned, hurt, burst = boss(0), boss(1), boss(1, True), blast(64, 5, 0.98)
    for name, pixels in (('art1_frame1', idle), ('art1_frame2', turned),
                         ('art2_frame1', hurt), ('art2_frame2', idle), ('art2_frame3', hurt), ('art2_frame4', turned),
                         ('art3_frame1', burst), ('art3_frame2', hurt)):
        save(f'objects/05 Boss/{name}.png', pixels)

    level, left, right, wreck = ship(0), ship(-0.42), ship(0.42), blast(32, 8, 1.0)
    for name, pixels in (('art1_frame1', level), ('art2_frame1', left), ('art2_frame2', left), ('art2_frame3', level),
                         ('art3_frame1', right), ('art3_frame2', right), ('art3_frame3', level), ('art4_frame1', wreck)):
        save(f'objects/06 Ship/{name}.png', pixels)
    save('objects/07 Shadow/art1_frame1.png', shadow())
    for i, size in enumerate(((11, 7, 2.2), (6, 4.5, 1.7), (2.6, 2.6, 1.2))):
        save(f'objects/08 Shot/art1_frame{i + 1}.png', shot(*size))
    for n in range(4):
        for i, radius in enumerate((2.8, 5.5, 8.8, 13)):
            save(f'objects/{9 + n:02d} Fire-{n + 1}/art1_frame{i + 1}.png', fireball(radius))
    for level in range(4):
        save(f'objects/13 Shield/art{level + 1}_frame1.png', shield(4 - level))


# ---- Rules -------------------------------------------------------------------

def rules():
    out = ['# Written by make_art.py.', '', 'Win when any group holds (every entry of the group):',
           '  group 1: "Shield" switch is ON', '']

    def thing(number, name, layer, *lines):
        out.append(f'Object {number}: "{name}" (layer {layer} from the front)')
        for line in lines:
            out.append(('        - ' if line.startswith('* ') else '  ') + line.removeprefix('* '))
        out.append('')
    # The floor doubles as four buttons: a tap turns a piece's switch on for one tick.
    for n in range(4):
        thing(n + 1, f'Lane-{n + 1}', 9 + n, 'Start: set art to art 1 and loop, fastest', f'Start: locate at ({CENTRES[n]}, 104)',
              f'AI 1: when "Lane-{n + 1}" is tapped', '* turn switch ON',
              f'AI 2: while "Lane-{n + 1}" switch is ON', '* turn switch OFF')
    # The switch is on while the boss flickers and cannot be hurt. It lies
    # behind the floor, so it can sink below the horizon.
    thing(5, 'Boss', 13, 'Start: set art to art 1 and loop, fast', 'Start: locate at (96, 40)',
          'AI 1: when time 1-2 is hit', '* roam (reflect) within area (0, 8)-(191, 71), anywhere, slow',
          'AI 2: when "Boss" touches "Shot" & while "Boss" switch is OFF & while game is not yet won & while game is not yet lost',
          '* turn switch ON', '* change art to art 2 and play, normal', '* play Struck sound effect',
          'AI 3: when art finishes playing & while game is not yet won', '* turn switch OFF', '* change art to art 1 and loop, fast',
          'AI 4: when game is won', '* change art to art 3 and loop, fast', '* go south, slowest',
          '* play Explosion sound effect', '* activate shake effect')
    moves = [f'{{}}: when "Lane-{n + 1}" switch turns ON & while game is not yet lost\n        - go to ({CENTRES[n]}, 102), fast\n'
             f'        - change art to art {2 if n < 2 else 3} and play, fast' for n in range(4)]
    thing(6, 'Ship', 6, 'Start: set art to art 1 and hold', 'Start: locate at (72, 102)',
          *(m.format(f'AI {i + 1}') for i, m in enumerate(moves)),
          'AI 5: when game is lost', '* go south, slowest', '* change art to art 4 and hold', '* play Explosion sound effect',
          '* activate shake effect')
    thing(7, 'Shadow', 8, 'Start: set art to art 1 and hold', 'Start: attach to "Ship" (+0, +18)')
    fire = ['* go north from "Ship" (+0, -12), fastest', '* change art to art 1 and play, fastest']
    thing(8, 'Shot', 7, 'Start: set art to art 1 and hold', 'Start: locate at (96, -60)',
          'AI 1: when time 1-2 is hit', *fire,
          'AI 2: when art finishes playing & while game is not yet won & while game is not yet lost', *fire,
          'AI 3: when "Boss" switch turns ON', '* jump to (96, -60)')
    waves = [('2-1', '3-4', '8-1', '9-4'), ('4-1', '5-4', '10-1', '11-4'), ('6-1', '7-4', '12-1', '13-4'), ('3-1', '4-4', '9-1', '10-4')]
    for n, (a, b, c, d) in enumerate(waves):
        launch = [f'* go from "Boss" to ({CENTRES[n]}, 156), slow', '* change art to art 1 and play, normal']
        thing(9 + n, f'Fire-{n + 1}', 2 + n, 'Start: set art to art 1 and hold', f'Start: locate at ({CENTRES[n]}, -60)',
              f'AI 1: when a time from {a} to {b} is hit & while game is not yet won', *launch,
              f'AI 2: when a time from {c} to {d} is hit & while game is not yet won', *launch,
              f'AI 3: when "Fire-{n + 1}" touches "Ship" & while game is not yet won', '* end game in a loss', '* jump to (96, 200)',
              'AI 4: when game is won', '* jump to (96, 200)')
    # The boss's strength is the art of this gauge: the fifth hit empties it.
    steps = []
    for level in range(1, 4):
        steps += [f'AI {level}: while art is set to "Shield" art {level} & when "Boss" switch turns ON',
                  f'* change art to art {level + 1} and hold']
    thing(13, 'Shield', 1, 'Start: set art to art 1 and hold', 'Start: locate at (180, 12)', *steps,
          'AI 4: while art is set to "Shield" art 4 & when "Boss" switch turns ON', '* turn switch ON', '* activate flash effect',
          'AI 5: when game is won', '* jump to (96, -60)', '* activate confetti effect')
    with open(os.path.join(HERE, 'rules.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(out))


def music():
    chords = [(9, 12, 16, 21), (5, 9, 12, 17), (12, 16, 19, 24), (7, 11, 14, 19)]     # Am F C G
    bass = [(2, 14), (10, 10), (5, 17), (0, 12)]
    lead = '24 . . 23 . . 21 . | 19 . . 17 . 16 17 . | 19 . . 16 . . 24 . | 23 . 21 . 19 . 23 .'.replace('|', '').split()
    tracks = [lead, [], []]
    for (a, b, c, d), (low, high) in zip(chords, bass):
        tracks[1] += [a, c, b, d, c, b, d, c]
        tracks[2] += [low, '.', high, low, '.', low, high, '.']
    tracks.append(['.'] * 32)
    drums = [[0, '.', '.', '.', 1, '.', '.', '.', 0, '.', 0, '.', 1, '.', '.', 0] * 2, [2, 2] * 16, ['.'] * 32, ['.'] * 32]
    drums[0][28:] = [1, 1, 1, 1]
    lines = ['120 BPM, 1 pattern(s)',
             'pattern 0: [Ding-Ding, Pong-Pong, Boon-Boon, Piano] kit=8-bit vol=[3, 2, 3, 3, 2] pan=[2, 3, 2, 2, 2]']
    for mark, rows in (('T', tracks), ('D', drums)):
        for i, row in enumerate(rows):
            assert len(row) == 32
            lines.append(f'  {mark}{i + 1} ' + ''.join(f'{v:>2}' for v in row))
    with open(os.path.join(HERE, 'music.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(lines) + '\n')


if __name__ == '__main__':
    draw()
    rules()
    music()
