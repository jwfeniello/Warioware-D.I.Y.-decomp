"""Compare dashed ellipse pixel writes and dash phase with the USA renderer."""

from struct import pack_into
from check_scene_routines import BASE, SCENE, execute
from check_microgame_actions import compile_routine
from modules import modules

ADDRESS = 0x02013C70


def main():
    mod = next(m for m in modules("usa") if m.name == "main")
    size = next(size for _, _, size, pc in mod.symbols if pc == ADDRESS)
    original = mod.data[ADDRESS - mod.base : ADDRESS - mod.base + size]
    compiled = compile_routine(
        "main_02013c70_usa_DrawDashedCanvasEllipse", ADDRESS, "nonmatching"
    )
    image = bytearray(0x480000)
    image[mod.base - BASE : mod.base - BASE + len(mod.data)] = mod.data
    cases = 0
    for w, h in [
        (0, 0),
        (1, 0),
        (1, 1),
        (0, 1),
        (0, 8),
        (8, 0),
        (4, 4),
        (7, 7),
        (11, 3),
        (3, 11),
        (12, 7),
        (7, 12),
        (64, 36),
        (37, 65),
    ]:
        for flags in range(8):
            left, right = -3, w - 3
            top, bottom = -4, h - 4
            if flags & 1:
                left, right = right, left
            if flags & 2:
                top, bottom = bottom, top
            pack_into("<i", image, SCENE - BASE + 32, flags)
            args = [SCENE, left, top, right, bottom, 2, 7, SCENE + 32]
            args = [v & 0xFFFFFFFF for v in args]

            def observe(code):
                return execute(
                    code,
                    ADDRESS,
                    bytes(image),
                    args,
                    {0x1FF89BC: 4},
                    False,
                    flags,
                    math_fixture=True,
                )

            if observe(original) != observe(compiled):
                raise ValueError(f"ellipse {w}x{h} flags {flags}")
            cases += 1
    print(f"{cases} dashed ellipse comparisons passed")


if __name__ == "__main__":
    main()
