<p align="center">
  <img src="docs/logo.png" alt="WarioWare: D.I.Y." width="420">
</p>

# WarioWare: D.I.Y. decompilation

A matching decompilation of the Nintendo DS game, focused on the USA release (UORE).

The recovered C and C++ code is in [src](src). Use the [function index](functions.tsv) to find a routine by ROM address or overlay.

The [microgame action dispatcher](src/nonmatching/usa/mw_calls_typed_size_itcm_01ffb8ac_usa_ExecuteMicrogameRuleActions_arm.cpp) shows how rules move objects, change switches, play animations, and queue sounds. Matching is in progress.

## Progress

| USA ARM9 coverage | Original function bytes | Functions |
| --- | ---: | ---: |
| Byte-matched | 1,575,062 (71.84%) | 9,553 |
| Fuzzy-only | 69,332 (3.16%) | 105 |
| **Combined** | **1,644,394 (75.0039%)** | **9,658** |

The denominator is 2,192,410 original function bytes. Fuzzy-only counts rebuilt functions with retail behavior comparisons. Each function counts once. Run `python scripts/count_usa_coverage.py` to reproduce the totals.

The [progress report](https://github.com/jwfeniello/Warioware-D.I.Y.-decomp/actions/workflows/usa-report.yml) includes game code and the [SDK and middleware sources](docs/libraries.md).

## Build

With the USA ROM extracted into `extract/usa` and the project toolchain installed, run:

```sh
python scripts/fetch_sources.py
python scripts/batch.py --region usa --link
```

The rebuilt ROM is written to `build/matching/usa.nds`.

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
python scripts/check_ending.py
python scripts/check_scrolling_background.py
```

The checks compare memory, return values, and helper calls on generated inputs. Object collision tests also compare against a pixel-by-pixel reference. Save I/O, rendering, and other external calls use fixtures where needed. The dispatcher accepts `--seed` to vary its inputs.
