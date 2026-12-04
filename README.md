<p align="center">
  <img src="docs/logo.png" alt="WarioWare: D.I.Y." width="420">
</p>

# WarioWare: D.I.Y. decompilation

A matching decompilation of the Nintendo DS game, focused on the USA release (UORE).

The recovered C and C++ code is in [src](src). Use the [function index](functions.tsv) to find a routine by ROM address or overlay.

The [microgame action dispatcher](src/nonmatching/usa/mw_calls_typed_size_itcm_01ffb8ac_usa_ExecuteMicrogameRuleActions_arm.cpp) shows how rules move objects, change switches, play animations, and queue sounds. Matching is in progress.

## Progress

The USA build matches **71.84%** of ARM9 function bytes (1,575,062 of 2,192,410), across 9,553 functions.

Fuzzy-only coverage adds **1.96%** (43,016 original function bytes across 77 functions). The action dispatcher accounts for 2,064 bytes and the object-in-rectangle hit test accounts for 400. Region placement adds 732 bytes and bounded motion adds 512. Ten overlay callback-table initializers add 10,852 bytes. The packed rule decoder adds 3,464 bytes. The 62 scene, menu, and editor routines add 24,992 bytes. The functional checks below compare each routine with retail.

Combined coverage is **73.80%** (1,618,078 of 2,192,410 bytes across 9,630 functions). Each function counts once. The attached-object position update already counts toward the byte-matched total.

The [progress report](https://github.com/jwfeniello/Warioware-D.I.Y.-decomp/actions/workflows/usa-report.yml) includes game code and the [SDK and middleware sources](docs/libraries.md).

## Build

With the USA ROM extracted into `extract/usa` and the project toolchain installed, run:

```sh
python scripts/fetch_sources.py
python scripts/batch.py --region usa --link
```

The rebuilt ROM is written to `build/matching/usa.nds`.

## Functional checks

With the same USA extract and toolchain, run the action dispatcher against the retail ARM code on generated microgame rules.

```sh
python -m pip install unicorn==2.1.4 capstone==5.0.7
python scripts/check_rule_decoder.py
python scripts/check_microgame_actions.py
python scripts/check_microgame_rectangle.py
python scripts/check_callback_tables.py
python scripts/check_scene_routines.py
```

The check compares runtime memory and helper calls. The dispatcher, region placement, bounded motion, and attached-object position update are rebuilt together. Movement helpers run against a synthetic game record. The effect callback is stubbed. The rectangle check compares object hit tests against retail and a pixel-by-pixel reference. Use `--seed` to vary the inputs.
