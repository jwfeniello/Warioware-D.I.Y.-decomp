# Game map (USA ARM9)

This is a map of the USA ARM9 code: which overlay holds which screen, what
lives where in the main binary, and how names get into the source. It is a
starting point and is incomplete.

**How the descriptions were made.** Most of them come from the function names
in `config/usa/arm9/**/symbols.txt`. Many of those names were assigned
during matching from what each routine does (calls, strings, fields it
touches), so they are provisional. The confidence column says how sure the
mapping is:

- **high**: confirmed by running the game (for example while building the MIDI
  import), or by the screen's C++ class name, its files and its message texts.
- **medium**: consistent across many function names.
- **low**: a guess from a few names.

Corrections are welcome.

## Names in the source

Sources are grouped by game area: `src/usa/<area>/` (see
[src/README.md](../src/README.md)). Each function's current source is the
file named in the `source` column of [data/functions.tsv](../data/functions.tsv);
the ROM build and the port use only those. A few multi-function files hold
functions that were later matched in another file; each such copy is marked
with a comment starting `/* Older version, not used by the build` that names
the current file. Each area's `_nonmatching/` folder holds drafts of
functions that are not matched yet; the port compiles them, but they do not
produce the retail code.

The C and C++ files use the names from the symbol files. Behind each name is
the link name the build uses, kept in
[data/link_names.tsv](../data/link_names.tsv) (`source`, `name`, `link`).
The build tools compile each file with those mappings as a block on top
(`scripts/src_layout.py` `build_copy`), for example:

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
2. Run `python scripts/source_names.py apply`. It updates data/link_names.tsv
   and every use in all sources.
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
[RemoveDuplicateDrumNotes](../src/usa/ov018_music_editor/remove_duplicate_drum_notes.cpp).

`scripts/trim_prelude.py` removed the declarations each generated file did not
use (types, macros and prototypes shared by every generated file), checking
each file with `same_code.py`.

## Memory layout

| Region | Address | Contents |
| --- | --- | --- |
| ITCM | `0x01FF8000` | Hot code copied to fast memory at boot: canvas copy and decode, and the microgame simulation step (`AdvanceMicrogameSimulation`, `0x01FFB108`). |
| main | `0x02000000`–`0x020B8000` | Always loaded: engine, game systems shared by every screen, and the SDK, NitroSystem, network and C runtime libraries. |
| overlays, slot A | `0x021DE4E0` | One screen at a time (ov000–ov020, ov027, ov028). |
| overlays, slot B | `0x021E8080` | Loaded on top of ov020 for microgame play: the stage (ov021–ov026). |
| ov029 | `0x021F26E0` | Loaded after ov002 (game rating and sales). |
| ov030 | `0x0220C300` | Network services (loaded after a slot B overlay). |

## Main binary

The main binary in 32 KB steps. "Library" is the share of functions
matched to a known library source (see [libraries.md](libraries.md)).

| Range | Library | Contents | Representative names |
| --- | ---: | --- | --- |
| `02000000`–`02008000` | 0% | Core engine: boot, the task base and update lists, the scene manager (stack of scene modes), the DMA queue, the display settings block, the game card's NAND save driver and the backup device, touch history, the sound system and its stream effects, palettes. See [engine.md](engine.md#how-a-frame-runs). | `main`, `UpdateSceneStack`, `ApplyDisplaySettings`, `WriteCardData`, `SetStreamEffect` |
| `02008000`–`02010000` | 0% | Graphics layer (VRAM targets, tilemaps, sprite images, OAM, tagged text), message banks, the motion (keyframe animation) and its curves, `CDisplayObject` and its touch state machine. See [engine.md](engine.md#graphics-layer). | `UploadBgLayers`, `InitOamSystem`, `GetMessageString`, `AdvanceKeyframes`, `UpdateButton` |
| `02010000`–`02018000` | 0% | Display object classes (`CDisplayObjectContainer`, `CSprite`, `CRadioButtonContainer`, `CDisplayObjectFade`, `CActiveMessage`), canvas drawing (`CBitmapData`: brushes, lines, shapes stepped per frame, clear effects, tile layers), the help text line, the microphone and pitch detector. See [engine.md](engine.md#display-objects). | `ProcessContainerTouch`, `StepBrushEllipse`, `DrawNextHelpTextCharacter`, `DetectPitch` |
| `02018000`–`02020000` | 0% | Local wireless (DS to DS, used by the Center): the send/receive manager `CMpSRMgr` with its handles and records, the session `CMpMgr` and its WM state machine. See [engine.md](engine.md#local-wireless). | `HandleMpRecord`, `ProcessSendResults`, `UpdateMpSession` |
| `02020000`–`02028000` | 0% | The WM callbacks of `CMpMgr`, the Nintendo Wi-Fi Connection worker (levels, login, download library), the lid, the scene factory and modes, `CGameApp` and the main loop. See [engine.md](engine.md#the-wi-fi-connection-worker). | `ExchangeTransferRequests`, `LoginStep`, `CreateScene`, `RunSceneLoop` |
| `02028000`–`02038000` | 0% | Save data, record and object tables, microgame rules and the runtime, the music player (`PlayMicrogameMusicStep`, `02033c84`), prompt windows. | `DrawPromptWindowText` |
| `02038000`–`02048000` | 0% | Shared menu code: prompt window helpers, the message bar and message window, the keyboard (`CKeyboard`), the shelf of creations (`CShelf`), the case view (`CCase`), the tutorial balloon, the mask and the tutorial script runner (`CEventProc`). See [menu_ui.md](menu_ui.md). | `ConstructKeyboard`, `ConstructShelf`, `StartMaskTransition` |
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
| Core engine: tasks, scene manager, DMA queue, display settings, save chip, touch, sound (main `02000000`-`02008000`) | [system.h](../include/wwdiy/system.h) | [engine.md](engine.md#tasks-and-the-scene-manager) |
| Scene factory and modes, application object, lid, scene heap (main) | [scene_manager.h](../include/wwdiy/scene_manager.h) | [engine.md](engine.md#how-a-frame-runs) |
| Graphics layer, message banks, motion (main `02008000`-`02010000`) | [widget.h](../include/wwdiy/widget.h) | [engine.md](engine.md#graphics-layer) |
| Display object classes (main `0200c000`-`02013000`) | [display.h](../include/wwdiy/display.h) | [engine.md](engine.md#display-objects) |
| Local wireless (main `02018000`-`02020120`) | [multiplayer.h](../include/wwdiy/multiplayer.h) | [engine.md](engine.md#local-wireless) |
| Wi-Fi Connection worker (main `02020120`-`02026560`) | [transfer_worker.h](../include/wwdiy/transfer_worker.h) | [engine.md](engine.md#the-wi-fi-connection-worker) |
| Shared menu code (main `02038000`-`02048000`) | [menu_ui.h](../include/wwdiy/menu_ui.h) | [menu_ui.md](menu_ui.md) |
| Title screen (ov000) | [title_screen.h](../include/wwdiy/title_screen.h) | [game_menus.md](game_menus.md#title-screen-ov000) |
| Main menu (ov001) | [main_menu.h](../include/wwdiy/main_menu.h) | [game_menus.md](game_menus.md#main-menu-ov001) |
| Shop (ov002, ov029) | [shop.h](../include/wwdiy/shop.h) | [game_menus.md](game_menus.md#shop-ov002-ov029) |
| D.I.Y. Studio (ov003) | [diy_studio.h](../include/wwdiy/diy_studio.h) | [game_menus.md](game_menus.md#diy-studio-ov003) |
| Company (ov004) | [company.h](../include/wwdiy/company.h) | [game_menus.md](game_menus.md#company-warioware-inc-ov004) |
| Factory (ov006) | [factory_settings.h](../include/wwdiy/factory_settings.h) | [game_menus.md](game_menus.md#factory-ov006) |
| Record room (ov007) | [record_player.h](../include/wwdiy/record_player.h) | [game_menus.md](game_menus.md#record-room-ov007) |
| Super MakerMatic 21 (ov008) | [makermatic.h](../include/wwdiy/makermatic.h) | [game_menus.md](game_menus.md#super-makermatic-21-ov008) |
| Message board (ov009) | [message_board.h](../include/wwdiy/message_board.h) | [game_menus.md](game_menus.md#message-board-ov009) |
| D.I.Y. Data (ov010) | [diy_data.h](../include/wwdiy/diy_data.h) | [game_menus.md](game_menus.md#diy-data-ov010) |
| Staff roll (ov011) | [staff_roll.h](../include/wwdiy/staff_roll.h) | [game_menus.md](game_menus.md#staff-roll-ov011) |
| Game maker home (ov012) | [microgame_maker.h](../include/wwdiy/microgame_maker.h) | [game_menus.md](game_menus.md#game-maker-home-ov012) |
| Record maker home (ov013) | [record_home.h](../include/wwdiy/record_home.h) | [game_menus.md](game_menus.md#record-maker-home-ov013) |
| Comic maker home (ov014) | [comic_home.h](../include/wwdiy/comic_home.h) | [game_menus.md](game_menus.md#comic-maker-home-ov014) |
| Job editor (ov015) | [job_editor.h](../include/wwdiy/job_editor.h) | [game_menus.md](game_menus.md#job-editor-ov015) |
| Ship screen (ov016) | [ship_screen.h](../include/wwdiy/ship_screen.h) | [game_menus.md](game_menus.md#ship-screen-ov016) |
| Record DJ (ov027) | [record_dj.h](../include/wwdiy/record_dj.h) | [game_menus.md](game_menus.md#record-dj-ov027) |
| Comic player (ov028) | [comic_player.h](../include/wwdiy/comic_player.h) | [game_menus.md](game_menus.md#comic-player-ov028) |

## Overlays

| Overlay | Size | Functions | Screen | Confidence |
| --- | ---: | ---: | --- | --- |
| ov000 | 20 KB | 37 | Opening and title screen (`CTitle`, scene mode 1): the Crygor Labs opening with its captions, the title panels; leaves for the main menu. See [game_menus.md](game_menus.md#title-screen-ov000). | high |
| ov001 | 11 KB | 35 | Main menu (`CMainMenu`, mode 2): the town with five buildings (studio, shop, center, company, factory), picture scroll and zoom, the start-up date questions. See [game_menus.md](game_menus.md#main-menu-ov001). | high |
| ov002 | 82 KB | 223 | Shop (`CShop`, mode 4): booths for games, records and comics with their shelves, the 22 stages, the sales charts; plays or edits an item, places a shipped one. ov029 is loaded on top of it. See [game_menus.md](game_menus.md#shop-ov002-ov029). | high |
| ov003 | 7 KB | 28 | D.I.Y. Studio (`CHouse`, mode 5): opens the Super MakerMatic 21, D.I.Y. Data and the message board; a desk calendar. See [game_menus.md](game_menus.md#diy-studio-ov003). | high |
| ov004 | 77 KB | 163 | Company, WarioWare, Inc. (`CCompany`, mode 6): lessons, freelance graphics jobs, the assembly dojo, the brand name. See [game_menus.md](game_menus.md#company-warioware-inc-ov004). | high |
| ov005 | 172 KB | 837 | Distribution Center (`CCenter`, mode 7): exchanging creations with a DS or Wii, the Warehouse, the NinSoft Store and the friend roster. See [distribution_center.md](distribution_center.md). | high |
| ov006 | 16 KB | 55 | Factory (`CFactory`, mode 9): name, brand, sound setting, microphone test, erase all data, the staff roll. See [game_menus.md](game_menus.md#factory-ov006). | high |
| ov007 | 35 KB | 74 | Record room (`CRRoom`, mode 26): a jukebox of all records with banks, a playlist, shuffle and repeat. See [game_menus.md](game_menus.md#record-room-ov007). | high |
| ov008 | 33 KB | 68 | Super MakerMatic 21 (`CStudio`, mode 3): two slots per kind for games, records and comics (new, edit, import, copy, delete), name entry, game length; opens the makers. See [game_menus.md](game_menus.md#super-makermatic-21-ov008). | high |
| ov009 | 23 KB | 39 | Message board (`CBrowser`, mode 30): threads with posts, read states kept in the save. See [game_menus.md](game_menus.md#message-board-ov009). | high |
| ov010 | 39 KB | 29 | D.I.Y. Data (`COData`, mode 31): 120 medals and play statistics. See [game_menus.md](game_menus.md#diy-data-ov010). | high |
| ov011 | 33 KB | 52 | Staff roll (`CStaff`, mode 32): the credits played as a touch game. See [game_menus.md](game_menus.md#staff-roll-ov011). | high |
| ov012 | 69 KB | 157 | Game maker home (mode 10): art, music, assembly and info tabs; opens the editors, test play, imports parts from other games, ships. See [game_menus.md](game_menus.md#game-maker-home-ov012). | high |
| ov013 | 24 KB | 66 | Record maker home (`CRTHome`, mode 16): song and title pages, preview playback, the Make button into the music editor, ship. See [game_menus.md](game_menus.md#record-maker-home-ov013). | high |
| ov014 | 22 KB | 85 | Comic maker home (`CMTHome`, mode 18): four panels and the title; paint, copy and import panels, view, ship. See [game_menus.md](game_menus.md#comic-maker-home-ov014). | high |
| ov015 | 22 KB | 62 | Job editor (`CGTBeit`, mode 15): a freelance graphics job: parts to paint, the title, test play, ship. See [game_menus.md](game_menus.md#job-editor-ov015). | high |
| ov016 | 32 KB | 89 | Ship screen (`CShip`, mode 28): package, logo, import lock and description pages, the trip to the shop, the shipping animation. See [game_menus.md](game_menus.md#ship-screen-ov016). | high |
| ov017 | 166 KB | 394 | Graphics editor: the paint screen (canvas, tools, frames, zoom, undo) and the object screen (objects, animations, sizes, names). See [graphics_editor.md](graphics_editor.md). | high |
| ov018 | 190 KB | 377 | Music editor: the note editor, the song arrangement screen, the instrument picker and the song generator. See [music_editor.md](music_editor.md). | high |
| ov019 | 201 KB | 338 | Microgame editor: objects, rules and their set-up panels, win conditions, the preview window, lessons. See [microgame_editor.md](microgame_editor.md). | medium |
| ov020 | 40 KB | 124 | Microgame play scene: the step machine, rounds and sets, tempo speed-ups, lives, score, pause. See [microgame_engine.md](microgame_engine.md). | high |
| ov021 | 160 KB | 61 | Mona's stage (`CGPMn`): what both screens show around the microgames. A subclass of the play scene (ov020) that overrides its hooks (`MicrogamePlayScene`). Slot B. See [stages.md](stages.md). | high |
| ov022 | 277 KB | 55 | Jimmy T.'s stage (`CGPJm`): what both screens show around the microgames. A subclass of the play scene (ov020) that overrides its hooks (`MicrogamePlayScene`). Slot B. See [stages.md](stages.md). | high |
| ov023 | 389 KB | 57 | Ashley's stage (`CGPAs`): what both screens show around the microgames. A subclass of the play scene (ov020) that overrides its hooks (`MicrogamePlayScene`). Slot B. See [stages.md](stages.md). | high |
| ov024 | 230 KB | 67 | Orbulon's stage (`CGPOb`): what both screens show around the microgames. A subclass of the play scene (ov020) that overrides its hooks (`MicrogamePlayScene`). Slot B. See [stages.md](stages.md). | high |
| ov025 | 74 KB | 56 | 9-Volt's stage (`CGPNv`): what both screens show around the microgames. A subclass of the play scene (ov020) that overrides its hooks (`MicrogamePlayScene`). Slot B. See [stages.md](stages.md). | high |
| ov026 | 148 KB | 61 | The TV stage (`CGPTv`): shuffle and ultra-hard stages, test play and single games: what both screens show around the microgames. A subclass of the play scene (ov020) that overrides its hooks (`MicrogamePlayScene`). Slot B. See [stages.md](stages.md). | high |
| ov027 | 22 KB | 53 | Record DJ (`CRPlay`, mode 25): plays one record on a turntable with scratching, pitch, effects and sample pads. See [game_menus.md](game_menus.md#record-dj-ov027). | high |
| ov028 | 7 KB | 33 | Comic player (`CMPlay`, mode 27): the title page and four panels. See [game_menus.md](game_menus.md#comic-player-ov028). | high |
| ov029 | 2 KB | 8 | A shipped game's rating and its daily sales for the shop's sales charts (`RateShippedGame`, `RollDailyGameSales`). See [game_menus.md](game_menus.md#sales-charts-views-5-and-6-ov029). | medium |
| ov030 | 305 KB | 1780 | Network services: HTTP, downloads, access points, accounts (DWC and GameSpy based). Mostly unnamed. Low priority. | medium |

The slot B overlays (ov021–ov026) are large because of their `.data` sections
(40–360 KB each, likely graphics and layout data); their code is 13–32 KB.

## What is still missing

- Most functions still take `arg0`, `arg1` parameters and use raw offsets
  instead of struct members. Struct types for the main classes (scene,
  widget, record, song) are the next step.
- Global variables are mostly unnamed (`data_XXXXXXXX`).
- The overlay descriptions marked low need to be checked in the game.
