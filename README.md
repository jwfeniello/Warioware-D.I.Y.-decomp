<p align="center">
  <img src="docs/logo.png" alt="WarioWare: D.I.Y." width="420">
</p>

# WarioWare: D.I.Y. decompilation

A matching decompilation of the Nintendo DS game, focused on the USA release (UORE).

The recovered C and C++ code is in [src](src). Use the [function index](functions.tsv) to find a routine by ROM address or overlay.

## Progress

The full USA build matches **47.72%** of ARM9 function bytes (1,046,224 of 2,192,410), across 7,876 functions. This includes SDK and middleware code built from external sources. The 50% milestone is 49,981 bytes away.

The [public source report](https://github.com/jwfeniello/Warioware-D.I.Y.-decomp/actions/workflows/usa-report.yml) counts matches compiled directly from this repository’s `src/` directory, covering **24.57%** of the same ARM9 bytes, across 5,553 functions in 1,783 source files.

## Build

With the USA ROM extracted into `extract/usa` and the project toolchain installed, run:

```sh
python scripts/fetch_sources.py
python scripts/batch.py --region usa --link
```

The rebuilt ROM is written to `build/matching/usa.nds`.
