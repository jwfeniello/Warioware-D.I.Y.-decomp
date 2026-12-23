<p align="center">
  <img src="docs/logo.png" alt="WarioWare: D.I.Y." width="420">
</p>

# WarioWare: D.I.Y. decompilation

A matching decompilation of the Nintendo DS game, focused on the USA release (UORE).

The recovered C and C++ code is in [src](src), one folder per game area: [src/usa](src/usa) has a folder for each screen overlay (`ov002_shop`, `ov018_music_editor`, ...) and for each part of the main binary (`main/system`, `main/menu_ui`, ...); see [src/README.md](src/README.md). Shared struct types are in [include/wwdiy](include/wwdiy). Use the [function index](data/functions.tsv) to find a routine by ROM address or overlay.

The [microgame action dispatcher](src/usa/itcm/_nonmatching/execute_microgame_rule_actions.cpp) shows how rules move objects, change switches, play animations, and queue sounds.

Curious what was hiding in the game? See the [interesting findings](docs/interesting_findings.md): a debug boot menu's buttons, test tutorials, a hidden button combination and a few bugs in the original.

> **Project status: byte matching is finished as far as this project goes.**
> The game builds from this source into a ROM that works the same as retail: 84.59% of the code compiles to the exact retail bytes, and nearly all of the rest is C/C++ that behaves like retail and is tested against it (see [Playable build from source](#playable-build-from-source)). Only two small networking helpers, 48 bytes in all, still use retail code. For anyone reading, modding or studying the game, that is effectively as good as a 100% byte-matched ROM, so I have no plans to chase the remaining byte differences. The remaining fuzzy functions differ from retail in register use or instruction order, not in what they do.
>
> From here on, the work is organizing and naming: giving functions, structs and fields real names and adding comments so the code is easy to read.
>
> **Readability today:** matching proves the code does what the game does, but it does not make it readable. Nearly all of the code, the game's own and the libraries linked into it, has now had a readability pass: named parameters, shared struct headers ([include/wwdiy](include/wwdiy)) and a comment per function. That covers the [engine](docs/engine.md), the [menus](docs/game_menus.md), the three editors ([graphics](docs/graphics_editor.md), [music](docs/music_editor.md), [AI](docs/microgame_editor.md)), the [microgame engine](docs/microgame_engine.md), the [character stages](docs/stages.md) and the [Distribution Center](docs/distribution_center.md). The network code (ov030) and the SDK, Wi-Fi and C runtime libraries were done last and more quickly: every function has a name, taken from the published library sources where one matches. A name or comment that is only inferred can still be wrong. See [docs/game_map.md](docs/game_map.md) for what each overlay and region of the code does and [docs/mio_format.md](docs/mio_format.md) for the files players share, which [scripts/mio_build.py](docs/mio_build.md) can also make from pictures and text. Renaming and restructuring are safe to contribute: `scripts/same_code.py` and `scripts/verify.py` reject any change that alters a byte-matched function (see [Editing for readability](docs/game_map.md#editing-for-readability)).
>
> Every USA game function now has a name in the symbol tables (`config/usa/arm9/**/symbols.txt`, mirrored in `functions.tsv`). Most are first-pass names. The microgame engine (itcm) and the three editors have had a careful pass, with a one-line description and a confidence rating for each larger function in [docs/function_notes_usa.tsv](docs/function_notes_usa.tsv). The editors are ov017 (graphics), ov018 (music, including the song arrangement screen) and ov019 (microgame rules).


> **Native player:** [`player/`](player/README.md) builds a Windows program that plays microgames by compiling the decompiled engine natively (no emulator): `python player/build.py`, then run `build/player/wwdiy_player.exe` on a `.GP` microgame from your own ROM.

> **Native port (work in progress):** [`port/`](port/README.md) runs the whole game on Windows. The game's code is compiled from this source to native x86, but the DS hardware underneath it is still emulated in software: the 2D graphics engines, timers, DMA, the game card and the sound driver. About 22% of the ARM9 code runs from the retail code in a small ARM interpreter: about a quarter of that is Nintendo's networking libraries, and the rest is functions whose decompiled C doesn't compile cleanly for x86 yet. 3D, the microphone and Wi-Fi aren't supported yet. The goal is to replace the emulated hardware with SDL/OpenGL by reimplementing Nintendo's graphics, sound and input libraries on top of it. The port is separate from the decomp: the decomp's accuracy is measured by byte-matching against the retail ROM, not by the port.

## Progress

| USA ARM9 coverage | Original function bytes | Functions |
| --- | ---: | ---: |
| Byte-matched | 1,854,642 (84.59%) | 10,046 |
| Fuzzy-only | 337,768 (15.41%) | 261 |
| **Combined** | **2,192,410 (100.00%)** | **10,307** |

The same sources also give the exact bytes of 10,986 functions of the European version (77.9% of its function bytes).

The denominator is 2,192,410 original function bytes. Each function counts once. Run `python scripts/count_usa_coverage.py` to reproduce the totals.

- **Byte-matched** functions compile to the exact retail bytes. `scripts/verify.py` splices them into the original ROM and checks the SHA-256. 120 of them are assembly: NitroSDK and NitroWiFi routines that are `asm` in the SDK sources (found by matching instruction sequences with `scripts/find_sdk_asm.py`), CodeWarrior's floating-point and exception runtime, a linker veneer, and five compiler-emitted fragments (four epilogue tails and one exception landing pad) that the symbol list splits off as separate entries. These are listed in `asm_usa_matches.tsv`; their sources sit with the rest of their area (build names starting `mw_calls_asm_` in [data/sources.tsv](data/sources.tsv)). Fuzzy sources later tuned to identical bytes are listed in `exact_usa_matches.tsv`.
- **Fuzzy-only** functions are C or C++ that behaves like retail but compiles to different bytes. They are not part of the verified (SHA-checked) build, but they are used in the [playable build from source](#playable-build-from-source). They are in the `_nonmatching` folder of their area under [src/usa](src/usa), listed in [data/differential_usa.tsv](data/differential_usa.tsv) with their case counts, retail code coverage and comparison strength. One function is accepted below the coverage gate, with its reason recorded in `data/differential_exceptions_usa.tsv`.

Fuzzy matches are behavioral evidence for each function on its own, not proof that the whole game runs from source.

**Scope.** The decomp covers the ARM9 processor, which runs the game. The ARM7 side (sound, touch panel, power, Wi-Fi) is Nintendo's standard system component and is not decompiled. **The assembly sources are not undecompiled game code:** they hold only the 120 routines that were written in assembly in the original sources (NitroSDK/NitroWiFi `asm` routines and CodeWarrior's runtime, plus the five compiler fragments above), and all of them byte-match. Apart from the two 48-byte networking helpers mentioned above, every function has C/C++ or original-assembly source. The `asm/` folder a local build produces is a generated disassembly of the whole ROM, used only as reference.

The [progress report](https://github.com/jwfeniello/Warioware-D.I.Y.-decomp/actions/workflows/usa-report.yml) includes game code and the [SDK and middleware sources](docs/libraries.md).

## Build

With the USA ROM extracted into `extract/usa` and the project toolchain installed, run:

```sh
python scripts/fetch_sources.py
python scripts/batch.py --region usa --link
```

The rebuilt ROM is written to `build/matching/usa.nds`.

## Playable build from source

The game runs on recovered source. `scripts/build_fuzzy_rom.py` takes the retail ROM and replaces the code of every function with code compiled from this repository:

- 10,046 functions compile to the exact retail bytes (the verified build).
- 259 of the 261 fuzzy functions compile to code that behaves like retail and fits in the retail function's space, so they are spliced in too.
- Only two small networking helpers (`main 0x0208422c` and `main 0x02084240`, 48 bytes in all) still run retail code; CodeWarrior compiles them 8 bytes too large.

![The game running from the source build in melonDS: boot screen, D.I.Y. Shop, a microgame starting and the shop's game list](docs/screenshots.png)

## Functional checks

With the same USA extract and toolchain, run the retail comparisons locally.

```sh
python -m pip install unicorn==2.1.4 capstone==5.0.7
python scripts/check_rule_decoder.py
python scripts/check_microgame_actions.py
python scripts/check_microgame_rectangle.py
python scripts/check_object_contact.py
python scripts/check_surface_masks.py
python scripts/check_callback_tables.py
python scripts/check_scene_routines.py
python scripts/check_canvas_ellipse.py
python scripts/check_save_load.py
python scripts/check_music_edits.py
python scripts/check_arrangement_drop.py
python scripts/check_ending.py
python scripts/check_scrolling_background.py
```

The checks compare memory, return values, and helper calls on generated inputs. Object collision tests also compare against a pixel-by-pixel reference. Save I/O, rendering, and other external calls use fixtures where needed. The dispatcher accepts `--seed` to vary its inputs.

### Generic retail comparison

Every source in `differential_usa.tsv` is re-checked with:

```sh
python scripts/check_differential.py --workers 3
```

[`scripts/differential.py`](scripts/differential.py) runs retail and rebuilt code side by side in Unicorn on seeded random machine states:

- Module images are loaded, and other memory is filled lazily with the same seeded data for both copies.
- Every call out of the function is answered by a recording stub. Stubs fill any stack buffer passed to them identically on both sides.
- A case passes when both copies make the same calls with the same arguments (only registers the real callee reads, found by running each callee's retail code and cached in `build/callee_inputs_usa.json`), leave the same bytes outside their frames, restore saved registers and return the same value.
- Results record how much of the retail code the cases reached. Each result also records the comparison strength: stub buffer fill size and bytes of stack data compared at each call.
- A source can have a setup file at `setups/<same name>.py` that shapes inputs and callee results to reach guarded code. Setups never weaken the comparison.

Working tools:

- `scripts/try_differential.py <source> [--promote]` tests one source and adds it to the fuzzy set.
- `scripts/disasm_usa.py <module> <address>` prints retail disassembly.
- `scripts/diff_exact.py <source>` shows instruction-level differences from retail when tuning a fuzzy source toward a byte match.
- `scripts/promote_exact.py <source>` moves a source that now compiles to identical bytes into the byte-matched set; run `verify.py` and `index_matches.py` afterwards.
- `scripts/build_fuzzy_rom.py` builds `build/matching/usa_fuzzy.nds`, a ROM that runs every fuzzy source that fits its retail slot (298 of 300; two small networking helpers still compile 8 bytes too large) and reports the rest. It boots and plays, but it is not part of the verified build.
- `scripts/asm_transcribe.py` and `scripts/install_asm_matches.py` produce the assembly matches. They accept only routines with assembly-only instructions, the CodeWarrior runtime, or an explicit SDK allowlist.
