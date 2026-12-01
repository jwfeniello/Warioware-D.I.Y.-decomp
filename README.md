<p align="center">
  <img src="docs/logo.png" alt="WarioWare: D.I.Y." width="420">
</p>

# WarioWare: D.I.Y. decompilation

A matching decompilation of the Nintendo DS game, focused on the USA release (UORE).

The recovered C and C++ code is in [src](src). Use the [function index](functions.tsv) to find a routine by ROM address or overlay.

## Build

With the USA ROM extracted into `extract/usa` and the project toolchain installed, run:

```sh
python scripts/fetch_sources.py
python scripts/batch.py --region usa --link
```

The rebuilt ROM is written to `build/matching/usa.nds`.
