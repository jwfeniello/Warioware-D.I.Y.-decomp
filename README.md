<p align="center">
  <img src="docs/logo.png" alt="WarioWare: D.I.Y." width="420">
</p>

# WarioWare: D.I.Y. decompilation

A matching decompilation of the Nintendo DS game, focused on the USA release (UORE).

The recovered C and C++ code is in [src](src). Use the [function index](functions.tsv) to find a routine by ROM address or overlay.

The [microgame action dispatcher](src/nonmatching/usa/mw_calls_typed_size_itcm_01ffb8ac_usa_ExecuteMicrogameRuleActions_arm.cpp) shows how rules move objects, change switches, play animations, and queue sounds. Matching is in progress.

## Progress

The USA build matches **70.91%** of ARM9 function bytes (1,554,614 of 2,192,410), across 9,520 functions.
The [progress report](https://github.com/jwfeniello/Warioware-D.I.Y.-decomp/actions/workflows/usa-report.yml) includes game code and the [SDK and middleware sources](docs/libraries.md).

## Build

With the USA ROM extracted into `extract/usa` and the project toolchain installed, run:

```sh
python scripts/fetch_sources.py
python scripts/batch.py --region usa --link
```

The rebuilt ROM is written to `build/matching/usa.nds`.
