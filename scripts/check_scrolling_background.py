"""Exercise both scrolling layers, sprite visibility, and round transition phases."""

import random
from struct import pack_into
from check_scene_routines import BASE, SCENE, execute, check_paths
from check_microgame_actions import compile_routine
from modules import modules


def main():
    mod = next(m for m in modules("usa") if m.name == "ov011")
    a = 0x21E2B54
    size = next(n for _, _, n, pc in mod.symbols if pc == a)
    retail = mod.data[a - mod.base : a - mod.base + size]
    rebuilt = compile_routine(
        "ov011_021e2b54_usa_UpdateScrollingBackground", a, "nonmatching"
    )
    calls = {0x200906C: 8, 0x2008FAC: 3, 0x200EA20: 2}
    seen = set()
    rng = random.Random(753)
    im = bytearray(0x480000)
    im[mod.base - BASE : mod.base - BASE + len(mod.data)] = mod.data
    for case in range(800):
        pos = rng.choice((-40, 0, 160, 240, 300, 508))
        fields = {
            0x14F00: pos << 12,
            0x150A8: rng.randrange(10) << 12,
            0x15088: rng.randrange(2),
            0x15090: rng.randrange(3),
            0x15094: rng.randrange(3),
            0x15098: rng.choice((0, 3, 57, 63, 68)),
            0x1509C: rng.randrange(4),
            0x150A0: rng.randrange(3),
            0x1494C: case % 9,
            0x14958: rng.choice((0, 58, 60, 72, 123, 124, 176, 220, 241, 416, 490))
            << 12,
        }
        if case >= 384:
            fields[0x15090] = fields[0x15094]
            fields[0x14958] = (0, 60, 123, 124, 176, 230, 241, 416, 490)[
                case // 9 % 9
            ] << 12
        for off, value in fields.items():
            pack_into("<i", im, SCENE - BASE + off, value)
        for i in range(4):
            pack_into(
                "<2i", im, 0x21E36F8 - BASE + 8 * i, rng.randrange(2), rng.randrange(4)
            )
        for i in range(8):
            pack_into("<h", im, 0x21E4120 - BASE + 4 + 64 * i, rng.randrange(-260, 261))
        image = bytes(im)
        expected = execute(retail, a, image, [SCENE], calls, False, case, seen)
        if expected != execute(rebuilt, a, image, [SCENE], calls, False, case):
            raise ValueError(f"scroll case {case}")
    check_paths(retail, a, seen, {0x21E2FA8: set(range(0x21E2FAC, 0x21E2FD0, 4))})
    print("800 scrolling background comparisons passed")


if __name__ == "__main__":
    main()
