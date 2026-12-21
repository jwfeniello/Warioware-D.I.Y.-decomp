"""Compare the ending scene's phase and frame transitions with USA retail."""

from struct import pack_into
from check_scene_routines import SCENE, BASE, arities, execute, check_paths
from check_microgame_actions import compile_routine
from modules import ROOT, modules
from src_layout import find, nonmatching
from src_layout import build_stem, link_source


def main():
    mod = next(m for m in modules("usa") if m.name == "ov023")
    a = 0x021ECFD4
    symbol = "ov023_021ecfd4_usa_UpdateStageFinalScene"
    compiled = compile_routine(symbol, a, "nonmatching")
    text = link_source(find("mw_calls_typed_size_" + symbol + "_arm.cpp"))
    calls = arities(text.split(symbol)[0])
    n = next(n for _, _, n, pc in mod.symbols if pc == a)
    retail = mod.data[a - mod.base : a - mod.base + n]
    seen = set()
    cases = 0
    for phase in range(4):
        im = bytearray(0x480000)
        im[mod.base - BASE : mod.base - BASE + len(mod.data)] = mod.data
        pack_into("<I", im, SCENE - BASE + 0x45018, phase)
        for i, frame in enumerate(
            (
                0,
                7,
                8,
                15,
                16,
                17,
                18,
                129,
                130,
                136,
                137,
                209,
                210,
                274,
                275,
                350,
                351,
                358,
                366,
                367,
                376,
                390,
            )
        ):
            im[SCENE - BASE + 0x4501C] = i % 2
            im[SCENE - BASE + 0x46068] = i // 2 % 2
            image = bytes(im)
            args = [SCENE, frame << 12]
            expected = execute(retail, a, image, args, calls, True, i, seen)
            if expected != execute(compiled, a, image, args, calls, True, i):
                raise ValueError(f"phase {phase}, frame {frame}")
            cases += 1
    check_paths(retail, a, seen)
    a = 0x021EBBAC
    symbol = "ov023_021ebbac_usa_AnimateEndingCharacterSequence"
    compiled = compile_routine(symbol, a, "nonmatching")
    source = (
        find("mw_calls_typed_size_" + symbol + "_arm.cpp")
    )
    calls = arities(link_source(source).split(symbol)[0])
    size = next(n for _, _, n, pc in mod.symbols if pc == a)
    retail = mod.data[a - mod.base : a - mod.base + size]
    im = bytearray(0x480000)
    im[mod.base - BASE : mod.base - BASE + len(mod.data)] = mod.data
    seen = set()
    for phase in range(4):
        for i in range(96):
            frame = (0, 24, 108, 118, 136, 230, 348, 358, 361, 365, 377, 390)[i % 12]
            pack_into("<I", im, SCENE - BASE + 0x45784, phase)
            pack_into(
                "<II", im, SCENE - BASE + 0x45788, (0, 2, 8, 9)[i // 2 % 4], i // 8 % 4
            )
            pack_into(
                "<5I",
                im,
                SCENE - BASE + 0x46030,
                2,
                *([(1, 4, 6, 9, 14, 3)[i // 3 % 6]] * 4),
            )
            pack_into("<I", im, SCENE - BASE + 0x4605C, i % 3)
            pack_into("<I", im, SCENE - BASE + 0x411F4, 1)
            pack_into("<I", im, 0x021A2C44 - BASE, 3)
            image = bytes(im)
            args = [SCENE, frame << 12]
            expected = execute(retail, a, image, args, calls, False, i, seen)
            if expected != execute(compiled, a, image, args, calls, False, i):
                raise ValueError(f"character phase {phase} case {i}")
            cases += 1
    check_paths(retail, a, seen)
    print(cases, "ending comparisons passed")


if __name__ == "__main__":
    main()
