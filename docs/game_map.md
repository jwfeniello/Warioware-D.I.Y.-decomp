# Game map (USA ARM9)

This is a map of the USA ARM9 code: which overlay holds which screen, what
lives where in the main binary, and how names get into the source. It is a
starting point and is incomplete.

**How the descriptions were made.** Most of them come from the function names
in `config/usa/arm9/**/symbols.txt`. Many of those names were assigned
during matching from what each routine does (calls, strings, fields it
touches), so they are provisional. The confidence column says how sure the
mapping is:

- **high**: confirmed by running the game, for example while building the MIDI import.
- **medium**: consistent across many function names.
- **low**: a guess from a few names.

Corrections are welcome.

## Names in the source

The C and C++ files use the names from the symbol files. Each file starts
with a block that maps every readable name to the link name the build uses:

```c
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawPromptWindowText main_02037ebc_usa_ast
#define ConstructTextBox target_0208b098_a5
/* NAMES END */
```

`target_XXXXXXXX` is the retail address of a callee. An `_aN` suffix gives
the argument count the compiler was told about. The preprocessor turns the
names back into link names, so the compiled bytes are unchanged and
`scripts/verify.py` still checks every byte-matched function against the
retail ROM.

To rename a function:

1. Edit its line in the symbol file.
2. Run `python scripts/source_names.py apply`. It rewrites the names block and
   every use in all sources.
3. Run `scripts/verify.py`.

Struct tags that were named after a callee's argument (`Data_func_0208b098_arg0`)
take the callee's name (`Data_ConstructTextBox_arg0`).

A name is not applied in a file where:

- the same identifier already means something else;
- the address is ambiguous between overlays loaded at the same address.

In those cases the file keeps the `target_` name. Variables are named the same
way: give the `data_XXXXXXXX` entry in the symbol file a name and run `apply`.

## Editing for readability

Any edit that does not change behavior is welcome: names for parameters and
locals, struct types instead of offsets, comments. Two tools check that a
matched function still compiles to the same code:

- `python scripts/same_code.py <source>...` compiles the given files and compares
  every function with the object the last `verify.py` run built. It takes seconds.
- `python scripts/verify.py` rebuilds the whole ROM and checks its SHA-256.

Some expressions have to stay in an unusual shape because the compiler
produces different instructions for the obvious form. Keep those and say so in
a comment, as in
[RemoveDuplicateDrumNotes](../src/exact/usa/mw_calls_typed_size_exact_ov018_021eb550_usa_RemoveDuplicateDrumNotes_arm.cpp).

`scripts/trim_prelude.py` removed the declarations each generated file did not
use (types, macros and prototypes shared by every generated file), checking
each file with `same_code.py`.

## Memory layout

| Region | Address | Contents |
| --- | --- | --- |
| ITCM | `0x01FF8000` | Hot code copied to fast memory at boot: canvas copy and decode, and the microgame simulation step (`AdvanceMicrogameSimulation`, `0x01FFB108`). |
| main | `0x02000000`–`0x020B8000` | Always loaded: engine, game systems shared by every screen, and the SDK, NitroSystem, network and C runtime libraries. |
| overlays, slot A | `0x021DE4E0` | One screen at a time (ov000–ov020, ov027, ov028). |
| overlays, slot B | `0x021E8080` | Loaded on top of ov020 for microgame play and its presentation (ov021–ov026). |
| ov029 | `0x021F26E0` | Loaded after ov002 (record rating). |
| ov030 | `0x0220C300` | Network services (loaded after a slot B overlay). |

## Main binary

The main binary in 32 KB steps. "Library" is the share of functions
matched to a known library source (see [libraries.md](libraries.md)).

| Range | Library | Contents | Representative names |
| --- | ---: | --- | --- |
| `02000000`–`02008000` | 0% | Boot, BIOS calls, card and file loading, resource and sound setup, the vector and scene base classes. | `LoadFile` |
| `02008000`–`02010000` | 0% | Widget and control system: positions, animations, sprites, tilemaps, text controls. | `GetSpriteTileNumber`, `SetControlVisibility`, `ConstructWidget_0200dc94` |
| `02010000`–`02018000` | 0% | Widget tree (`UpdateWidgetChildren`), canvas drawing (brushes, lines, buffers). | |
| `02018000`–`02028000` | 0% | Saved records and transfer state machines: channels, requests, events, workers. | |
| `02028000`–`02038000` | 0% | Save data, record and object tables, microgame rules and the runtime, the music player (`PlayMicrogameMusicStep`, `02033c84`), prompt windows. | `DrawPromptWindowText` |
| `02038000`–`02048000` | 0% | Text, prompt and keyboard editors, menus, panels, message drawing. | |
| `02048000`–`02050000` | 9% | Script interpreter (commands, branches, variables) used by scenes. | |
| `02050000`–`02088000` | 50–70% | Network libraries: GameSpy, NitroDWC, NitroWiFi, SSL. Low priority for this project. | |
| `02088000`–`020A8000` | 55–60% | NitroSystem (sound archive player, 2D graphics) and NitroSDK (OS, GX, FS, touch panel, wireless). | `NNS_SndArcPlayerStartSeqArcEx` |
| `020A8000`–`020B8000` | 30% | C runtime: printf, string, files, math, floating point, C++ exceptions. | |

The `0x021A....` area holds the main binary's globals (bss). Globals named so far:

| Address | Name | Meaning |
| --- | --- | --- |
| `021A2760` | `gMessageBank` | Message (text) bank used by `GetMessageString` and `LoadMessageBank`. |
| `021A2C1C` | `gMusicSong` | Song shown in the music editor and arrangement screen. |
| `021A2C50` | `gMusicEditSong` | Song whose patterns the note editor edits (for a record, the same song). |
| `021A2BAC` | `gMusicEditPatternIndex` | Index of the pattern being edited. |
| `021A2C48` | `gMusicEditTrack` | Track being edited: 0-3 melodic, 4 rhythm. |

Shared types for the song data are in [include/wwdiy/music.h](../include/wwdiy/music.h).

The song and pattern layout is in [diy_music_format.md](diy_music_format.md).

## Shared headers and module docs

Each header lays its structs out at fixed offsets and checks every named
field's offset at compile time, so a wrong size fails to build.

| Module | Header | Doc |
| --- | --- | --- |
| Music editor (ov018) | [music_editor.h](../include/wwdiy/music_editor.h), [music.h](../include/wwdiy/music.h) | [music_editor.md](music_editor.md) |
| Graphics editor (ov017) | [graphics_editor.h](../include/wwdiy/graphics_editor.h) | [graphics_editor.md](graphics_editor.md) |
| Microgame editor (ov019) | [microgame_editor.h](../include/wwdiy/microgame_editor.h), [rule_editor.h](../include/wwdiy/rule_editor.h) | [microgame_editor.md](microgame_editor.md) |
| Microgame engine (ITCM, main, ov020) | [microgame_engine.h](../include/wwdiy/microgame_engine.h), [microgame.h](../include/wwdiy/microgame.h), [microgame_play.h](../include/wwdiy/microgame_play.h), [canvas.h](../include/wwdiy/canvas.h), [save.h](../include/wwdiy/save.h) | [microgame_engine.md](microgame_engine.md) |
| Scene base class of every screen (main) | [scene.h](../include/wwdiy/scene.h) | [microgame_engine.md](microgame_engine.md#the-scene-base) |

## Overlays

| Overlay | Size | Functions | Screen | Confidence |
| --- | ---: | ---: | --- | --- |
| ov000 | 20 KB | 37 | Intro and title screen: fades, tile layouts, screen graphics by index. | low |
| ov001 | 11 KB | 35 | A small menu screen that shows the date and time and a background message per option. | low |
| ov002 | 82 KB | 223 | Grid menu of saved items: choose a slot, open a record tile menu, save and close. ov029 (rating) is loaded on top of it. | medium |
| ov003 | 7 KB | 28 | Calendar screen. | medium |
| ov004 | 77 KB | 163 | Paged storage list: slots, labels, record buttons, zoom transitions. | low |
| ov005 | 172 KB | 837 | Transfer: sending and receiving games, records and comics. Channels, queues, prompts, date checks. | medium |
| ov006 | 16 KB | 55 | Profile: selection, name entry, settings, microphone meter. | medium |
| ov007 | 35 KB | 74 | Record player: play order, playback, list scrolling and dragging, tempo. | medium |
| ov008 | 33 KB | 68 | Record slot picker and name entry after creating something. | medium |
| ov009 | 23 KB | 39 | Scrolling list with a scroll bar, used for sound selection. | low |
| ov010 | 39 KB | 29 | Grid of entries with a details view and slide transitions. | low |
| ov011 | 33 KB | 52 | Record list with falling particle effects. | low |
| ov012 | 69 KB | 157 | Creation mode hub (Make): choose what to create, capacity indicators, previews. | high |
| ov013 | 24 KB | 66 | Record song screen: arrangement preview and playback, the Make button into the music editor. | high |
| ov014 | 22 KB | 85 | Record tabs and slot picker, with transfer channel controls. | low |
| ov015 | 22 KB | 62 | Rule editor: categories and rule frames. | medium |
| ov016 | 32 KB | 89 | Record selection prompt with palettes and pulse animations. | low |
| ov017 | 166 KB | 394 | Graphics editor: the paint screen (canvas, tools, frames, zoom, undo) and the object screen (objects, animations, sizes, names). See [graphics_editor.md](graphics_editor.md). | high |
| ov018 | 190 KB | 377 | Music editor: the note editor, the song arrangement screen, the instrument picker and the song generator. See [music_editor.md](music_editor.md). | high |
| ov019 | 201 KB | 338 | Microgame editor: objects, rules and their set-up panels, win conditions, the preview window, lessons. See [microgame_editor.md](microgame_editor.md). | medium |
| ov020 | 40 KB | 124 | Microgame play scene: the step machine, rounds and sets, tempo speed-ups, lives, score, pause. See [microgame_engine.md](microgame_engine.md). | high |
| ov021 | 160 KB | 61 | Microgame presentation: affine intros, stage indicators. Slot B. | low |
| ov022 | 277 KB | 55 | Microgame presentation: scene frames and sprites. Slot B. | low |
| ov023 | 389 KB | 57 | Microgame stage: actors, tokens, endings (`ConstructMicrogamePlayScene`). Slot B. | low |
| ov024 | 230 KB | 67 | Microgame presentation: actors, tile gauges, results. Slot B. | low |
| ov025 | 74 KB | 56 | Microgame presentation: scrolling and cued sprite tracks. Slot B. | low |
| ov026 | 148 KB | 61 | Microgame presentation: timeline, stage player markers, score. Slot B. | low |
| ov027 | 22 KB | 53 | Profile-style screen with a dial, item previews and an instrument voice. | low |
| ov028 | 7 KB | 33 | Small profile or record list screen with transfer counts. | low |
| ov029 | 2 KB | 8 | Record rating calculation (`CalculateRecordRating`). | medium |
| ov030 | 305 KB | 1780 | Network services: HTTP, downloads, access points, accounts (DWC and GameSpy based). Mostly unnamed. Low priority. | medium |

The slot B overlays (ov021–ov026) are large because of their `.data` sections
(40–360 KB each, likely graphics and layout data); their code is 13–32 KB.

## What is still missing

- Most functions still take `arg0`, `arg1` parameters and use raw offsets
  instead of struct members. Struct types for the main classes (scene,
  widget, record, song) are the next step.
- Global variables are mostly unnamed (`data_XXXXXXXX`).
- The overlay descriptions marked low need to be checked in the game.
