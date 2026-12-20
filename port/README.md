# Native port

Runs WarioWare: D.I.Y. on Windows from this repository's decompiled source.
Each ARM9 function of the game, and of the Nintendo libraries it links, is
compiled as native x86 code where its source compiles cleanly for x86: in
the current build that is 7,228 functions (about 76% of the code). The other
1,244 (about 24%; about a quarter of that is Nintendo's networking
libraries) run from the retail code in a small ARM interpreter. The DS hardware is emulated in
software: the 2D engines, timers, DMA, the game card and the sound driver.
3D, the microphone and Wi-Fi are not supported yet. The long-term goal is to
replace the emulated hardware with SDL/OpenGL, by reimplementing the
graphics, sound and input libraries on top of it.

```
python port/build.py
build/port/wwdiy.exe orig/usa/game.nds
```

Mouse = stylus (lower screen), arrows = D-pad, X = A, Z = B, S = X, A = Y,
Enter = Start, Shift = Select, Q/W = L/R. The save file is written next to
the ROM (`game.sav`).

**MIDI import.** Drop a `.mid` file on the window while a song is open in the
music editor (tap Make on a record's song screen, or open a microgame's
music). On a record it replaces the whole song: tempo, length and up to 24
patterns of 8 beats. On a microgame it fills the pattern with the first 8 beats. The
notes are quantized to 16ths, chords are split across the 4 melodic tracks,
each track is moved by octaves into its instrument's range, General MIDI
programs choose the instruments and channel 10 becomes the rhythm track. The
editor redraws when you scroll or switch tracks; save in the game to keep it.
`scripts/diy_music.py tomid` exports the game's songs to MIDI, with text tags
that keep the exact D.I.Y. instruments on re-import. The format is in
[docs/diy_music_format.md](../docs/diy_music_format.md).

**.mio files.** Drop `.mio` files (games, records, comics: the files players
share) on the window to add them to the D.I.Y. Shop shelves. Each goes into
the first empty slot of its shelf and is saved at once; a shelf already open
shows it the next time it is opened. An item already on its shelf is skipped.
F7 exports every creation on the shelves to `mio_export\games`,
`mio_export\records` and `mio_export\comics` next to the ROM. A .mio file is
the creation's block of the save as it is (`runtime/mio.c`); the format is in
[docs/mio_format.md](../docs/mio_format.md).
`python scripts/mio_dump.py FILE.mio [FOLDER ...] [-o OUTDIR]` unpacks .mio
files into readable ones: a game's background, thumbnail and object art as
PNGs, its rules and win conditions as text, and its music as MIDI; a record's
song as MIDI and text; a comic's four panels as PNGs; and the package details
for each. `python scripts/mio_build.py FOLDER` builds a .mio file from such a
folder ([docs/mio_build.md](../docs/mio_build.md)).

**Pictures.** Drop a PNG, JPEG, BMP or GIF on the window while the graphics
editor's paint screen is open. It replaces the picture being edited (a
microgame background, an object's art, a comic panel), fitted to its size
and reduced to the editor's 14 colours; transparent pixels stay empty on
objects. Pictures with many colours are dithered, pixel art keeps its flat
colours. Undo takes the import back (`runtime/image.c`).

**Practice mode.** While playing a stage (Diamond Software, Game Blender),
press P to keep practising the microgame on screen: every round is that
game, lives refill and there are no boss or speed-up rounds. - and = change
the speed by 10 BPM from the next round (a faster speed gets the game's own
speed-up screen). P again goes back to the stage.

**Mods.** `runtime/mods.c` holds port-only changes to the game. They replace
game functions with native code (`port_hook`) when an overlay starts, and do
their work by calling the game's own functions: practice mode, the picture
import's editor tracking, and a third pause menu button in microgame play,
Try Again, between Quit and Continue (the score screen's button; it restarts
the session). `WWDIY_NOMODS=1` turns the mods off. F9 writes a RAM and
screen snapshot (`wwdiy-snapshot-*.bin/.txt`) next to the executable.

## How it works

**Same addresses as the DS.** `pe_reserve.py` makes the executable reserve
0x01ff8000-0x07001000, so main memory, the TCMs, I/O, palettes, VRAM and OAM
exist at their DS addresses. The runtime loads the ARM9 image from the ROM
there, as the DS boot code does, so the game's data, vtables, function-pointer
tables and heap work unchanged.

**One native function per DS function.** `build.py` compiles each function's
decompiled source (byte-matching where available, otherwise the
behaviour-checked version) on its own. Every `target_XXXXXXXX` reference in
the sources becomes an absolute symbol at that DS address, and at each
function's DS address the runtime writes a jump to its native code. A call
through a pointer, a vtable or a direct reference therefore lands in native
code whichever way it is made. Overlays get their jumps when the SDK starts
them (`runtime/overlay.c`).

**Nintendo's libraries from the reconstructions.** Library functions come
from the library sources under `tools/` that byte-match the cartridge, each
file compiled whole. `port_link.py` points their globals and statics at the
cartridge's addresses (from `sdk_sources.json` and the Metrowerks objects), so
library and game share state exactly as on the DS.

**What is not native.** A small ARM interpreter (`runtime/arm.c`) runs, from
the retail code itself, the functions that have no native build: hand-written
assembly, networking code that has no source, and decompiled sources that do
not compile natively yet (mostly calls whose arguments the C gets wrong, and
C++ pointers to members, whose layout differs between ARM and x86). Routines
that are assembly on the DS and touch the CPU itself (thread contexts,
interrupt bits, Halt, BIOS calls, memory copies, caches) are replaced by
native code in `runtime/` (`HLE_FN`). Division by zero in native code is
caught (`runtime/io.c`) and gets the result the DS library routine gives
(the DS never traps on it). The WarioWare, Inc. lobby's zoom divides by
zero on entry.

**Hardware.** `runtime/io.c` keeps the I/O page inaccessible and handles each
access in a fault handler: timers, VCOUNT, the divider and square root, DMA,
VRAM bank mapping, the IPC FIFO and the game card's command protocol. Threads
are Windows fibers driven by the SDK's own scheduler (`runtime/os.c`). The
2D engines are drawn from VRAM, OAM and registers (`runtime/ppu.c`). The
ARM7's services answer over the IPC FIFO (`runtime/arm7.c`): sound through
Nintendo's ARM7 sound driver (`snd7.dll` from the player build), touch panel,
power management, RTC and card backup.

## Debugging

Environment variables (addresses in hex):

- `WWDIY_SAVE=path` uses another save file; `-` starts with no save and
  writes none, so runs are repeatable.
- `WWDIY_INTERP=spec` runs functions in the interpreter instead of natively:
  a comma-separated list of `rLO-HI` address ranges, `0xADDR` functions and
  module numbers (0 main, 1 ITCM, 2 DTCM, 3+N overlay N). Bisecting over it
  finds a native function that behaves differently from the retail code.
- `WWDIY_CALLTRACE=LO-HI` counts interpreted calls between those frames;
  `WWDIY_ARGTRACE=ADDR` (with call tracing on) logs the arguments of each
  call to ADDR.
- `WWDIY_WATCH=ADDR` logs interpreted stores to a word;
  `WWDIY_CHANGE=ADDR` logs at the next interpreted branch whenever the word
  has changed, whoever wrote it.
- `WWDIY_CARDTRACE=1` logs card commands (2: also page reads and DMA).
- `WWDIY_EFFECT=frame:effect,...` starts a microgame screen effect (0
  flash, 1 shake, 2 confetti, 3 freeze) on the running scene through the
  game's own `StartMicrogameSceneEffect`.
- `WWDIY_MIDI=frame:path` imports a MIDI file at that frame, as if it had
  been dropped on the window.
- `WWDIY_OVDUMP=dir` writes each overlay's image as it starts;
  `WWDIY_PEEK=ADDR` logs a word at each overlay start.

`--script file` plays `frame tap X Y N` / `frame shot` lines; `--shots
prefix` names the screenshots, `--frames N` stops, `-v` logs overlays and
per-frame state. Scripts can also `drop <path>` a file and press the port's
own keys (`hostkey P`, `MINUS`, `PLUS`, `F7`).
