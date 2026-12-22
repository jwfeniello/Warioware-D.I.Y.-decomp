# Source layout

`usa/` is the USA game, `eur/` the European one (its overlays are numbered
differently, so they keep plain `ovNNN` names). Inside, each folder is one
part of the game:

| Folder | What it is |
| --- | --- |
| `ov000_title` | Opening and title screen |
| `ov001_main_menu` | Main menu: the town map with five buildings |
| `ov002_shop` | The shop: games, records, comics, sales charts, stages |
| `ov003_diy_studio` | D.I.Y. Studio |
| `ov004_company` | WarioWare D.I.Y. Inc.: lessons, jobs, dojo |
| `ov005_center_transfer` | The Center: sending and receiving games, records and comics |
| `ov006_factory_settings` | Settings: name, brand, sound, mic test, erase data |
| `ov007_record_room` | Record room (jukebox) |
| `ov008_makermatic` | Super MakerMatic 21: slots for games, records and comics |
| `ov009_message_board` | D.I.Y. Forum message board |
| `ov010_diy_data` | D.I.Y. Data: medals and statistics |
| `ov011_staff_roll` | Staff roll, played as a touch game |
| `ov012_game_maker` | A game's home screen in the maker (art, music, assembly, info) |
| `ov013_record_maker` | A record's home screen in the maker |
| `ov014_comic_maker` | A comic's home screen in the maker |
| `ov015_job_editor` | Graphics jobs |
| `ov016_ship` | Shipping a creation to the shop |
| `ov017_graphics_editor` | Paint and object editor |
| `ov018_music_editor` | Music editor |
| `ov019_microgame_editor` | Microgame editor (objects, rules, assembly) |
| `ov020_microgame_play` | The microgame play scene |
| `ov021_mona_stage` ... `ov026_tv_stage` | The stages: what the screens show around the microgames, one overlay per character |
| `ov027_record_dj` | Record DJ turntable |
| `ov028_comic_player` | Comic player |
| `ov029_sales` | Game rating and daily sales |
| `ov030_network` | Network services (Nintendo Wi-Fi Connection, GameSpy) |
| `itcm` | Hot code: the microgame simulation step, canvas copy |
| `main/system` | Boot, scene manager, save storage, sound |
| `main/graphics` | VRAM, tilemaps, sprites, motion, message banks |
| `main/display` | Display objects, canvas drawing, help text, microphone |
| `main/wireless` | Local wireless send and receive |
| `main/wifi` | Nintendo Wi-Fi Connection worker |
| `main/game_systems` | Save data, records, microgame rules and runtime, music player |
| `main/menu_ui` | Shared menu code: prompts, keyboard, shelf, tutorial balloon |
| `main/script` | Script interpreter |
| `main/lib_*` | Library code: networking, NitroSDK/NitroSystem, C runtime |
| `_several_areas` | Files that define functions from several areas |

The docs explain each area: [game_menus.md](../docs/game_menus.md),
[engine.md](../docs/engine.md), [menu_ui.md](../docs/menu_ui.md),
[music_editor.md](../docs/music_editor.md),
[graphics_editor.md](../docs/graphics_editor.md),
[microgame_editor.md](../docs/microgame_editor.md),
[microgame_engine.md](../docs/microgame_engine.md). Shared struct types are
in [include/wwdiy](../include/wwdiy).

**File names.** A file is named after the function it holds, or after what
its functions do when it holds several (`ov012_game_maker/open_maker_part_editor.cpp`,
`itcm/canvas_vram_copy.c`). European files outside the readability pass are
named by address (`func_021e3ccc.c`). The compiler and options each file is
built with, and the address-based link names the verification tools need,
are kept in [data/sources.tsv](../data/sources.tsv) and
[data/link_names.tsv](../data/link_names.tsv) (see
[scripts/src_layout.py](../scripts/src_layout.py)), so the source text only
uses readable names. Rename or move files with git and then update the
`source` column of both tables.

**Shared declarations.** A routine or global that several sources call is
declared once, in [include/wwdiy/decls](../include/wwdiy/decls): one header
for each `main/` folder and `itcm` (the routines defined there),
`main_data.h` for the main binary's globals, and one for each overlay. A
source includes the headers it needs; it keeps its own declaration only when
it sees the routine or global through another type (a typed view of a
struct, for example) or uses it alone.

**Which files to read.** Every file here is the current version: the build
uses it. A `_nonmatching` folder holds drafts of functions that don't compile
to the original code yet.

New matches that tools write under their build name (anywhere in `src/`) are
renamed, moved into place and registered with `python scripts/src_layout.py tidy`;
`python scripts/src_layout.py check` confirms every file is registered.
