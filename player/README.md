# Native microgame player

Plays WarioWare: D.I.Y. microgames on Windows by compiling the **decompiled
microgame engine** natively. No emulator: the rules, movement, collision,
timing and win/lose logic are the game's own code from `src/`, built for x86.

```
python player/build.py
build/player/wwdiy_player.exe extract/usa/files/E/G/Mn/MN00.GP
```

Click to tap, **R** restarts, **Esc** quits. The title bar shows the beat and
the result. Any built-in microgame (`extract/usa/files/E/G/*/*.GP`, extracted
from your own ROM) or a raw 64 KB game image works.

## How it fits together

- `build.py` walks the engine's call graph from its entry points
  (`UpdateMicrogameInputAndSimulation`, `DecodeMicrogameRulesAndInitializeObjects`, …),
  takes each reached function's decompiled source from `src/` (byte-matching
  where available, otherwise the behaviour-checked version), and compiles every
  one natively as 32-bit code, since the engine structs assume 32-bit pointers.
  Tables the engine reads (speeds, sine table, timer lengths) are copied
  from the ROM image, and the palettes from `GPBaseB/GPBaseO.NCLR`.
- `platform.c` stands in for the DS library routines the engine calls:
  runtime division, memory fills, `FX_Atan2`, and the hardware square-root
  unit (whose registers are redirected to a host array).
- `host.cpp` sets up a `MicrogameRuntime` the way the game's player scene
  does, runs the engine at 60 Hz, implements the `Display` interface from
  `include/wwdiy/microgame.h` (touch, drawing, win/lose), and draws the
  background and objects with Win32.

Two porting details are handled in `build.py`: `#pragma pack(4)` in
`microgame.h` keeps the DS layout (64-bit values are 4-byte aligned on the
DS), and a few m2c call sites that relied on ARM registers passing through
unchanged get their arguments spelled out (`PASSTHROUGH`).

## Not yet

Sound and music, screen effects, the bottom screen, and the intro/outro
around a microgame. Headless testing: `--frames N [--dump out.bmp] [--seed S]`,
with `WWDIY_TAPS=n` for random taps and `WWDIY_DEBUG=1` for object state.
