# Game menus (ov000-ov016, ov027-ov029)

This document covers the screens around the editors and the microgame
player: the title, the main menu (the town), the five buildings and what
they open, the Super MakerMatic 21 and the three makers' home screens, the
ship screen, and the players for records and comics. The Distribution
Center (ov005) has its own page, [distribution_center.md](distribution_center.md).

The code all these screens share (prompt windows, the message bar and
message window, the keyboard, the shelf of creations, the case view, the
tutorial balloon and its script runner, the mask) is in the main binary and
is described in [menu_ui.md](menu_ui.md). The scene base every screen starts
with is described in
[microgame_engine.md](microgame_engine.md#the-scene-base).

Function names are the ones given in the menu clean-up pass. Most were
assigned from what the code does (calls, strings, fields), so they are
provisional. *Probably* marks a reading that the code supports but does not
prove. Texts quoted below were read from the USA message banks
(`extract/usa/files/E/Data/*.bmg`); `0xBBNNNN` is message `NNNN` of bank
`BB`. Class names come from the RTTI strings next to each overlay's vtables.

## Moving between screens

### The scene manager

Every screen is a scene: a C++ object that starts with `SceneBase`
([scene.h](../include/wwdiy/scene.h), 0x24C8 bytes). The scene manager
(`SceneBase.manager`) keeps a stack of scene modes:

| Call | Address | Effect |
| --- | --- | --- |
| `RequestSceneMode(manager, mode)` | | pushes the current mode and builds the new one; the old screen comes back when the new one ends |
| `ReplaceSceneMode(manager, mode)` | `0x02002288` | replaces the current scene; used by the editors to go to the ship screen and back |
| `ReturnToPreviousScene(manager)` | `0x020022B0` | ends the scene and returns to the one below |

The manager keeps the mode stack at `+0x4C`, its depth at `+0x6C` and the
current mode at `+0x74` (ov013's local view `RecordHomeManager`). Several
screens test `+0x74` on start to see where they came back from (28: the ship
screen, 11: the paint screen). The scene factory `func_02026e10` switches on
the mode, allocates the scene and calls the overlay's constructor;
`func_02027794` loads the overlays for the mode.

When a scene comes back to the top of the stack, its virtual slot 13 runs
(*probably* "resumed"); slot 2 runs once at the start. The common scene
vtable slots are: 0 destructor, 1 deleting destructor, 2 start, 5 frame
update, 9 draw (calls the control's slot 8, `DrawWidgetChildren`), 12
release, 13 resume.

### Scene modes

| Mode | Overlays | Class | Screen | Header |
| ---: | --- | --- | --- | --- |
| 0 | none (main `0x020284C0`) | *probably* `CBoot` | the boot scene: the root mode at start and after a soft reset; see [engine.md](engine.md#the-factory-and-the-scene-modes) | - |
| 1 | ov000 | `CTitle` | opening and title | [title_screen.h](../include/wwdiy/title_screen.h) |
| 2 | ov001 | `CMainMenu` | main menu (the town) | [main_menu.h](../include/wwdiy/main_menu.h) |
| 3 | ov008 | `CStudio` | Super MakerMatic 21 | [makermatic.h](../include/wwdiy/makermatic.h) |
| 4 | ov002 + ov029 | `CShop` | the shop (play games, records, comics; sales charts; stages) | [shop.h](../include/wwdiy/shop.h) |
| 5 | ov003 | `CHouse` | D.I.Y. Studio | [diy_studio.h](../include/wwdiy/diy_studio.h) |
| 6 | ov004 | `CCompany` | WarioWare, Inc.: lessons, jobs, the assembly dojo | [company.h](../include/wwdiy/company.h) |
| 7 | ov005 | `CCenter` | the Center: connections, NinSoft Store | - |
| 8 | none | | a 0x5C-byte scene built in main; not identified | - |
| 9 | ov006 | `CFactory` | the Factory: settings | [factory_settings.h](../include/wwdiy/factory_settings.h) |
| 10 | ov012 | | game maker home | [microgame_maker.h](../include/wwdiy/microgame_maker.h) |
| 11 | ov017 | | paint screen (graphics editor) | [graphics_editor.md](graphics_editor.md) |
| 12 | ov018 | | music editor on a game's song | [music_editor.md](music_editor.md) |
| 13 | ov019 | | microgame editor (assembly) | [microgame_editor.md](microgame_editor.md) |
| 14 | ov017 | | object screen (graphics editor) | [graphics_editor.md](graphics_editor.md) |
| 15 | ov015 | `CGTBeit` | job editor (graphics jobs) | [job_editor.h](../include/wwdiy/job_editor.h) |
| 16 | ov013 | `CRTHome` | record maker home | [record_home.h](../include/wwdiy/record_home.h) |
| 17 | ov018 | | music editor on a record | [music_editor.md](music_editor.md) |
| 18 | ov014 | `CMTHome` | comic maker home | [comic_home.h](../include/wwdiy/comic_home.h) |
| 19 | ov020 + ov026 | `CGPTv` | microgame play | [microgame_engine.md](microgame_engine.md) |
| 20-24 | ov020 + ov021-ov025 | `CGPMn`, `CGPJm`, `CGPAs`, `CGPOb`, `CGPNv` | microgame play with a character's presentation | [microgame_engine.md](microgame_engine.md) |
| 25 | ov027 | `CRPlay` | record DJ (plays one record) | [record_dj.h](../include/wwdiy/record_dj.h) |
| 26 | ov007 | `CRRoom` | record room (jukebox of all records) | [record_player.h](../include/wwdiy/record_player.h) |
| 27 | ov028 | `CMPlay` | comic player | [comic_player.h](../include/wwdiy/comic_player.h) |
| 28 | ov016 + ov029 | `CShip` | ship screen | [ship_screen.h](../include/wwdiy/ship_screen.h) |
| 29 | none (main `0x0204D474`) | | tutorial lesson scene (ov004 starts it with `StartTutorial`) | - |
| 30 | ov009 | `CBrowser` | message board (D.I.Y. Forum) | [message_board.h](../include/wwdiy/message_board.h) |
| 31 | ov010 | `COData` | D.I.Y. Data: medals and statistics | [diy_data.h](../include/wwdiy/diy_data.h) |
| 32 | ov011 | `CStaff` | staff roll | [staff_roll.h](../include/wwdiy/staff_roll.h) |

Modes 20-24 go with the shop's stages 0-4 (Mona, Jimmy T., Ashley,
Orbulon, 9-Volt): the shop requests mode 20 + the stage's rule, and the
slot B overlays ov021-ov025 carry the classes `CGPMn`, `CGPJm`, `CGPAs`,
`CGPOb` and `CGPNv`, the presentations of those five characters (their files are
in `Menu/GPMn` ... `Menu/GPNv`). Mode 19 (ov026, `CGPTv`, the TV stage) is used for everything else (test play, a game
from the shelf, the other stages).

Each screen's message banks come from the table at `data_020c03d8` (file
names) and are loaded with `LoadMessageBank`.

### From the title to the buildings

The title (mode 1) leaves for the main menu with `LeaveTitleForMainMenu`
(mode 2). The main menu (ov001) shows five buildings; a building opens only
while its `SaveRecord.progressFlags` byte is set
(`data_ov001_021e037c` maps option to flag: {1, 0, 3, 2, 4}):

| Option | Building | Bank 1 description | Opens |
| ---: | --- | --- | --- |
| 0 | House: D.I.Y. Studio | "your place to make games and get information" | mode 5, ov003 |
| 1 | Shop | "play games, read comics, listen to music" | mode 4, ov002 + ov029 |
| 2 | Center | "connect to Wii consoles or other Nintendo DS systems ... NinSoft Store" | mode 7, ov005 |
| 3 | Company: WarioWare, Inc. | "lessons, tips, and freelance jobs" | mode 6, ov004 |
| 4 | Factory | "change settings, view the credits, or test the microphone" | mode 9, ov006 |

Each building's screen returns to the main menu with
`ReturnToPreviousScene` after its back button's fade.

What each building leads to:

- **D.I.Y. Studio** (ov003): the Super MakerMatic 21 (mode 3, ov008), D.I.Y.
  Data (mode 31, ov010) and the message board (mode 30, ov009).
- **Shop** (ov002): play games (mode 19 or 20-24), listen to records (DJ,
  mode 25; record room, mode 26), read comics (mode 27), the stages
  (modes 19-24), the sales charts, and edit an item from the shelf in its
  maker (modes 10, 16, 18).
- **Company** (ov004): Penny's lessons (tutorials in mode 29), freelance
  graphics jobs (the job editor, mode 15), the assembly dojo (technique
  games in the microgame editor, mode 13, or played in mode 19).
- **Factory** (ov006): name, brand, sound, microphone test, erase all data,
  and the staff roll (mode 32, ov011).
- **Center** (ov005): transfers; it also opens the record DJ and the
  players for received items (`TryProduct`).

### The studio and the Super MakerMatic

The studio's first option opens the Super MakerMatic 21 (mode 3). It
shows a category screen (game, record, comic), then two slots (A and B)
for the chosen kind. Each kind's slots are save group 10, two entries per
kind. From a slot the player makes a new creation, edits, renames, copies,
deletes, or imports one from the shop (mode 4, entry mode 2). Editing or
making opens the kind's maker home:

| Kind | Mode | Overlay | Opened by |
| --- | ---: | --- | --- |
| game | 10 | ov012 game maker home (GTH) | `OpenGameMaker` |
| record | 16 | ov013 record maker home (RTH) | `OpenRecordMaker` |
| comic | 18 | ov014 comic maker home (MTH) | `OpenComicMaker` |

The creation being edited is always `SaveManager.writeRecord`
(`gSaveWriteRecord`, `0x021CB850`). The MakerMatic points it at
`workBuffers[1]` (`0x021B5D24`); the shop, when it opens a maker for an
item on its shelf, points it at `workBuffers[0]` and sets `gEditLock` 1
(read only: "Quit viewing ...?").

### The maker home screens

The three "tool homes" (game, record and comic: the file prefixes GTH, RTH
and MTH) work the same way. Each shows the creation's parts on one or more
tabs, a menu of four buttons (quit, save, test or view, ship), and opens an
editor for a part with `RequestSceneMode` (the editor returns to the home
when it ends):

| Home | Opens |
| --- | --- |
| game (ov012) | paint screen (11) for the background, object screen (14) for an object, music editor (12) on the game's song, microgame editor (13), test play (19), the shop for imports (4) |
| record (ov013) | music editor (17) on the record, record DJ (25), the shop is not used |
| comic (ov014) | paint screen (11) on a panel, comic player (27), the shop for imports (4) |

Quitting asks to save when the creation differs from the last saved copy
(the pointer at `gSaveManager + 0x23000`, compared with `AreGamesEqual`,
`AreRecordsEqual` or `AreComicsEqual`); it then returns to the screen below
(the MakerMatic or the shop).
Saving shows the saving window (below).

### Shipping and the shop round trip

"Ship it?" in a maker home or in the job editor replaces the scene with the
ship screen (`ReplaceSceneMode(manager, 28)`), after setting `gShipKind`
(`0x021A2C90`) to the kind, `gShipPlaced` (`0x021A2CA0`) to 0 and
`gShipShowIntro` (`0x020C0B54`) to 1. The ship screen then:

1. plays an intro and shows its pages: package colour and shape, logo
   colour and style, import setting (lock), and a description typed with
   the keyboard. Jobs (`gEditLock` 2) skip the pages.
2. pushes the shop (`GoToShopForShipping`: mode 4, `gShopEntryMode` 1,
   `gShopEntryBooth` = the kind). The shop asks the player to place the
   new item on its shelf ("Place the new game wherever you like").
3. When the shop ends, it has set `gShipPlaced` to 1 (`EndShopPlaced`) or 0
   (`EndShopNotPlaced`). Back on the ship screen (slot 13,
   `ResumeShipScreen`), 0 reopens the description page and 1 plays the
   shipping animation (box, conveyor, truck) while the save is written.
4. The shipped message ("... its data has been deleted from the ...
   MakerMatic"), then `ReturnToPreviousScene`: back to the screen under
   the editor (the MakerMatic, the company).

Cancelling the ship screen replaces it with the editor again
(`ReturnToCreationEditor`: mode 10, 16 or 18 by kind for `gEditLock` 0,
mode 15 for `gEditLock` 2).

### The shop's entry modes

Callers set these globals and then request mode 4:

| Global | Address | Meaning |
| --- | --- | --- |
| `gShopEntryMode` | `0x021A2C60` | 0 from the main menu; 1 from the ship screen (place the new item); 2 to choose an item to import (MakerMatic, ov012, ov014, ov018) |
| `gShopEntryBooth` | `0x021A2B94` | the booth (kind) to open |
| `gShopFreshEntry` | `0x020C0B55` | 1 resets the shop's view and selection on start |
| `gShopEntryMessage` | | a message offset in entry mode 2: message 0x50008 + it ("Select the game you want to import a background from", ...) |
| `gShopEntryHome` | | entry mode 2: open the home view instead of the booth; also lets the booth arrows show |
| `data_021a2b68` | | *probably* music timing; copied to the shelf's `showSlotMark` |
| `data_020c0b56` | | set by `ExitShop`; meaning unknown |

### Playing an item from the shop

`StartItemPlayer` (the play button) finishes loading the item into
`workBuffers[0]`, makes it `SaveManager.writeRecord`, sets `gEditLock` 1 and
requests mode 19 (a game: `gPlayHighScores` = the item's scores), 25 (a
record) or 27 (a comic). `StartItemEditor` (the edit button) requests mode
10, 16 or 18. `StartStagePlay` plays a stage (modes 19-24) or, in the record
booth, opens the record room (mode 26).

### The edit lock

`gEditLock` (`0x021A2C24`) tells a maker what may be changed:

| Value | Set by | Meaning |
| ---: | --- | --- |
| 0 | the studio (opening the MakerMatic) | the player's own creation |
| 1 | the shop (`StartItemPlayer`, `StartItemEditor`); ov004 `EditTechniqueExample` | read only: the homes hide save, test play, ship and the edit buttons and ask "Quit viewing ...?" |
| 2 | ov004 `OpenJobEditor` | a job: per-part lock bytes; the ship screen skips its pages |
| 3 | | *probably* a lesson: the ship screen's lock text "anyone but Wario", lesson progress through `gTutorialScript`; nothing locked in ov012; the comic home skips its guide's slide-in |
| 4 | ov004 `OpenTechniqueGame` | a dojo technique game in the microgame editor; ov013 calls it the lesson value |

The notes of the different screens do not agree on 3 and 4 (open question).

### Patterns every screen uses

- **Object layout.** `SceneBase` (0x24C8 bytes), the screen's members, then a
  virtual base (`ConstructResourceHandle`) whose `+0x1C` is the frame time,
  found through `vtable[-3]`. Members are laid out from the constructor and
  destructors; every header checks its field offsets at compile time.
- **Sprite groups.** A `MenuList` (0xD8 bytes, the widget list) followed by
  an array of `MenuSprite` (0x170 bytes each), attached from a table of
  0x40-byte `MenuLayout` records (x, y, animation, press callback at
  `+0x18`, press sound at `+0x14`). See [menu_ui.md](menu_ui.md).
- **Callback tables.** Each overlay has a table of `SceneCallback` records
  (`gShopSteps`, `gCompanyCallbacks`, `gMakerCallbacks`, ...). Handlers copy
  an entry into a sprite's callback or the fade's `done` with the `this`
  adjustment lowered by 0x70 (`SCENE_CALLBACK_ADJUST`). Each header has an
  enum of the entries its sources use. `__sinit` functions copy entries into
  the layout tables as press handlers.
- **Fades.** Every screen change goes through a `SceneFade` (0xDC bytes,
  `ConstructListControl`): `ShowControlWithParams(&fade, 2, 16, 1, 1)` fades
  out, mode 1 fades in, and `fade.done` holds the next step. Its byte
  `+0xC8` is the set of screens it covers (0x10 main, 0x20 sub, 0x30
  both).
- **Prompts.** `SizePromptToText(scene, frame, message, firstTile, 1, 11, 12,
  20)` lays out the prompt window from the message (first tile 512, 640 or
  768 by screen), then `ShowPromptChoice2` (two buttons), `ShowPromptSingleA`
  (one) or `ShowPromptPlain` (none) opens it.
- **Help bar.** `SceneBase + 0x22E4` is the sub screen's scrolling help text
  (`ResetScrollState`, `SetModeIfChanged`; text pointer at `+0x2324`,
  changed flag at `+0x2334`). scene.h names it `helpText` (it used to call it `audioStream`).
- **Saving window.** A `MenuPromptSprite` (0x190 bytes) shown with
  `ShowPromptPlain(scene, sprite, gNoCallback)` and started with
  `StartSaveJob(sprite, variant)`; sound 88. Its message is
  `MesgCommonW` 0 "Saving game!", 1 "Saving record!", 2 "Saving comic!",
  4 "Saving job!" or, once the counter at `gGameApp + 0x18` has passed
  108000 frames (30 minutes), a random one of 5-7 ("How about taking a
  break?"). While the window is up `data_0219f010 + 0xD3` is 1.
- **Edit-time counter.** While a maker home is shown (and its saving window
  is not running) or the MakerMatic's slot screen is visible, the frame
  update calls `IncrementCounter(scene, kind)`:
  `SaveRecord.editTime[kind]`.
- **Tutorial scripts.** Screens that run lessons embed an `EventProc` (0x30C
  bytes, `ConstructEventProc`), a sprite and a `MenuMask` for it, and start
  it with `ResumeTutorialScript`.

## Title screen (ov000)

Scene mode 1, class `CTitle`, type `TitleScreen` (0x9860 bytes). Graphics
from `Menu/Title` (`Op*`, `Title*`, `NintendoLogo*`, some `../Ship/ShipTC*`),
messages bank 0x3C `MesgTitle.bmg`: 0 "Diamond City", 1 "Crygor", 2 "Labs",
3 "Dr. Crygor", 4 "Super MakerMatic 21", 5-9 spoken lines ("Hey! Fix my
TV!" ...).

The opening is a 16-step sequence (`UpdateTitleSequence`,
`0x021DE96C`, not matched) kept in `sequence` (`TitleSequence`:
step, next, frames, time, previous time; `ClearStepSequence` /
`AdvanceStepSequence`). `LayoutTitleScreen` requests step 14; `ShowTitle`
starts step 15 (the title with its three panels and music 0x14E,
*probably*). The widget's press callback `SkipOpening` jumps to step 15
from any step but 0 and 15, so a touch skips the opening. Captions: caption
n shows message n - 1; caption 3 also puts "Crygor" in the second caption.
Leaving (`LeaveTitleForMainMenu`) requests mode 2.

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x24C8` | `sprites[2]` | `Op.NCER/NANR`, `Title.NCER/NANR` (`SetUpTitleScene`) |
| `0x24E8` | `images[25]` | canvas surfaces; character files `SetUpTitleScene_data_021e2fec` |
| `0x28D0` | `tilemaps[39]` | files `SetUpTitleScene_data_021e3158` |
| `0x2BE8` / `0x2CC0` | `actorList`, `actors[36]` | layout `data_ov000_021e2110`; 27-32 shown at the title |
| `0x6080` / `0x6158` | `particleList`, `particles[32]` | animations 3-11 |
| `0x91A0` | `widget` | press callback `SkipOpening` |
| `0x9268` | `fade` | fade in over 30 or 16 frames on entry |
| `0x9344` | pad (0x300 bytes) | nothing matched constructs or touches it |
| `0x9644` | `captions[2]` (`TitleCaption`) | `ConstructTitleCaption`; at (128, 180) and (128, 160) |
| `0x97FC` | `sequence` | the step machine |

Panels (`LoadTitlePanelMainBg0` and three variants for sub BG0, main BG1,
sub BG1): panel k is tilemap k with image `data_ov000_021e1ee8[k]` and
palette file `data_ov000_021e1f84[k]`. `LoadTitlePalette` loads only a
palette. `SetBothScreensBrightness` writes mode 2, the layers and a level to
`gScreens[0]` and `[1]` at `+0x118`, `+0x11C` and `+0x12C` (the colour
effect registers, see [menu_ui.md](menu_ui.md#display-globals));
`SetTitleBrightnessDark` / `SetTitleBrightnessLight` clamp to -16..0 and
0..16.

Open questions: the pad at `0x9344`; the meaning of `StartScreenFadeOnce`
and `LoadScreenSoundGroup` on `data_020ca010` (they take sound ids 0x14E,
0x14F, 0x150, 0x15, 0x3D, 0x0B; the names look wrong).

## Main menu (ov001)

Scene mode 2, class `CMainMenu`, type `MainMenu` (0x44C8 bytes). Banks 1
(`MesgMainMenuW.bmg`) and 2; graphics `Menu/MainMenu`. The five buildings
and their modes are listed [above](#from-the-title-to-the-buildings); the
selection is `gMainMenuSelection` (`0x021A2B88`). Opening the shop also
clears some shop globals and sets `0x020C0B55`/`0x020C0B56` to 1.

Selecting a building (`SelectMainMenuBuilding`) scrolls the top-screen
picture (`ScrollMainMenuPicture`): sub BG1 moves by `pictureSpeed` (0x20) a
frame; at 256 the new picture is loaded, at 512 the scroll ends. A
selection made after the halfway point waits in `pendingSelection` and the
scroll speeds up to finish in 8 frames. Opening a building
(`OpenMainMenuBuilding`, `EnterMainMenuBuilding`) zooms sub BG2 and BG3
(`ZoomMainMenuPictures`: the zoom grows by 0x800 - step * 0x80 a frame; the
matrices get `FX_Inv` of it), then `RequestSceneModeOfButton` requests the
mode in the button's id.

Start-up questions (`SetUpMainMenu`, not matched): without
`SAVE_FLAG_STARTED`, message 5 "Is the current date/time of ... accurate?"
(`ShowDateTimeQuestion`); yes shows message 6, the calendar warning, sets
the flag and saves (`SaveMainMenuDate`); no shows message 7 ("set the
date, tap OK to turn off", `AskToSetSystemDate`), then
`FadeOutForPowerOff` and `PowerOffForDateChange`. With the flag:
`SaveManager.dayWentBack` shows message 8 (`ShowDateChangeWarning`);
`savedLaterElsewhere` shows message 9 and then the date question again
(`AskDateTimeAgain`).

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x24D8` | `pictures[5]` | the top-screen pictures |
| `0x2604` / `0x2618` | `signTilemap`, `windowTilemap` | `MainMenuSignBoard.NSCR`; `MBaseWindow2.NSCR`, the prompt frame |
| `0x263C` / `0x2714` | `buttonList`, `buttons[11]` | 0-4 buildings, 5-9 highlights, 10 cursor |
| `0x3E54` / `0x3F2C` | `signList`, `sign[1]` | `ShowMainMenuSign`, `DrawMainMenuDescription` |
| `0x409C` | `fade` | |
| `0x4178` | `scriptPanel` | an `EventProc`; `ResumeTutorialScript` starts the lesson scripts with it; its done callback requests the mode in the button's id |
| `0x4484`-`0x44A0` | picture scroll and zoom state | |

Callbacks: `gMainMenuCallbacks` (`0x021E0580`, 21 entries, enum
`MainMenuCallback`).

Open questions: the two lists at `0x36E4` and `0x3A9C` (two sprites each).

## Shop (ov002, ov029)

Scene mode 4, class `CShop` (the stage plate is `CShop::CStagePlate`), type
`ShopScene` (0x2EA64 bytes and a virtual base). Everything is under
`Menu/Shop`; texts are bank 5 (`MesgShopW.bmg`) and bank 6
(`MesgShopB.bmg`). ov029 is loaded right after ov002 (`0x021F26E0` is the
end of ov002) and rates games and rolls their sales.

### Views, booths and options

The shop has a home view and four booths on a 2 x 2 grid (`gShopBooth`;
the arrows move by 2 vertically and 1 horizontally): G (games), R
(records), M (comics), and I, the sales charts. Booths 0-2 set `gShopKind`
to the booth; booth 3 sets it to 0. The view is `gShopView` (`0x020C0B64`,
kept in `ShopScene.view`):

| View | Contents | Set-up (`SetUpViewControls`) | Buttons |
| ---: | --- | --- | --- |
| 0 | home with the blind (`ShopHBack`, `ShopBlind`, `ShopHSelect`) | | |
| 1 | home, blind open | `SelectHomeOption(gShopBooth)` | the exit button |
| 2 | booth G, R or M: its options | `SelectBoothOption(gShopOption)` | action set 2 |
| 3 | booth I | `SelectRankingBoothOption` | action set 3 |
| 4 | a booth's shelf (`ShopBShelf`, `ShopFrame`, `ShopRack*`) | `SetUpShopShelf`, `SetUpShelfView` | secondary set 4 |
| 5 | the top-10 sales ranking | `OpenSalesRanking` | secondary set 5 |
| 6 | a second board (`ShopFrame.NSCR`) | `SetSceneTransitionMode` | action set 6 |
| 7 | the stage select (game booth, option 2) | `OpenStageMenu` | secondary set 7 |

Booth messages 0x50000 + booth: "You can play games here", "listen to
records", "read comics", "This is where we post game-sales data". Booth
options (`gShopBoothOptionMessages`): games 0x50035-0x50037 ("your original
and customized games", "games from Diamond Software", "play different mixes
of games"), records 0x5003A-0x5003C likewise, comics 0x50038-0x50039 (two
options). Option 2 of the game booth opens the stages (view 7); option 2
of the record booth opens the record room (mode 26). `ShowBoothOptionLogo`
draws the option's logo from `ShopLogo.NSCR` on sub BG1.

`ChangeView(scene, view, frames)` fades to another view; the fade's `+0xC8`
picks the screens (from view 1 or a booth to a view below 4: sub; otherwise
main). `EnterView` (step 24, the fade's `done`) loads the new view's
backgrounds (`LoadViewBackgrounds`, `SetViewDisplay`) and fades in. The
booth slide (`StartBoothSlide`, `FinishBoothSlide`) moves BG2's affine
position, and `StartMenuZoom` zooms BG2 (`gScreens` main words
`0x94`-`0xA0` the matrix, `0xA4`/`0xA8` the centre).

### The shelf

Each booth's shelf is the main binary's `Shelf` (`CShelf`, 0x99E4 bytes,
[menu_ui.md](menu_ui.md#the-shelf-cshelf)) drawn with `ShopO_Shelf`. Pressing
an item loads it into `workBuffers[0]`. The shelf buttons (secondary set 4)
are [0] `CloseShopShelf`, [1] delete (`AskDeleteShelfItem`:
0x50061 + kind "Is it OK to delete this game?", or 0x5005D + kind for
corrupted data), [2] edit (`EditShelfItem`, shown only while the byte at
`SaveRecord + 0x6B6 + kind` is set, never for comics) and [3] play
(`PlayShelfItem`). Buttons 1-3 are enabled only when work buffer 0 holds a
valid creation. The stat panel
(`ShowStatPanel`, games only) shows the three best scores
(`DrawStatPanelScores`) or, on page 2, the day's and total sales and their
ranks (`DrawStatPanelSales`).

In entry mode 1 (shipping) the done button runs `FinishPlacingItem` ("You
will lose the game resting on the hand. Is this OK?"), then
`SaveShelfAndLeave` saves the shelf (`SaveShelf`) and ends with
`EndShopPlaced`; `LeaveWithoutPlacingItem` ends with `EndShopNotPlaced`. In
entry mode 2 `ChooseShelfItem` (step 146) is the choose button.
`OpenShopRecordMusic` replaces the shop with mode 17 (the music editor on a
record) when `gShopEntryBooth` is 0 and the kind is 1. `ExitShop` clears
work buffer 0, saves when the save is dirty (entry mode 0) and returns.

### Stages (view 7)

22 stages, tiles `stageTiles[0-21]`; state `SaveRecord.stageState[22]`
(*probably* 0 locked, 1 new, 2 open), scores `stageScores[22][3]`. Names
0x60016 + stage, descriptions 0x60000 + stage:

| Stage | Name |
| --- | --- |
| 0-4 | Mona, Jimmy T., Ashley, Orbulon, 9-Volt |
| 5, 6 | Diamond Software: Shuffle; ... Ultra Hard! |
| 9-13 | D.I.Y. 1-5: Shuffle (available when the player has a game in that row of 18 slots) |
| 14, 15 | D.I.Y. Mix: Shuffle; ... Ultra Hard! (when any of 9-13 is) |
| 18-20 | Mix All: Shuffle, Ultra Hard!, Mirror |
| 7, 8, 16, 17, 21 | no text |

Stages 18-21 exist only when `stageState[18]` is set and `SaveRecord.flags`
has bit 0x20000 (`SHOP_FLAG2_LAST_STAGES`); otherwise the tiles are
re-centred. Unlock announcements (`announcedStage`): 5 when every built-in
game has item status 1 or 2; 6 when `stageScores[5][0] >= 30`; 18 when
`stageScores[6][0] >= 15` (the thresholds are entry 0 of `gShopSteps`,
{15, 30}). `OpenUnlockAnnouncement` opens the text window over the tile,
`RunUnlockAnnouncement` flashes it (`FlashStage5Tile`, `FlashStage6Tile`)
and unlocks it (`UnlockStage5`, `UnlockStage6`, or `UnlockFinalMenuEntries`
for 18), `CloseUnlockAnnouncement` closes the window.

Shuffle stages 9-13 have themes: `gSaveStageThemes` (`0x021A5A97`,
`SaveRecord + 0x2D73`) holds a theme 1-4 per stage, chosen in the "Change
Design" window (`OpenStageThemeDialog`, 0x50060, offered once the last
stages exist; `ApplyStageTheme`). `StartStagePlay` plays a stage: the
round rule is the stage, or the theme's rule (1->0, 2->2, 3->3, 4->4);
rules 0-4 use mode 20 + rule, others mode 19; `gPlaySet` = stage,
`gPlayHighScores` = `&stageScores[stage]`, `gPlayMode` 2 (10 while
tutorial script 0x42 runs). "Delete high scores?" (0x50064,
`AskDeleteStageScores`, `DeleteStageScores`) is not offered for stages 0-8.

### Notices

`SaveRecord.flags` bits 2-8 are pending notices. `ShowPendingNotice` shows
the lowest one (0x5003E + bit - 2: new Mona / Jimmy T. / Ashley / Orbulon /
9-Volt games, Diamond Records records, Diamond Publishing comics), clears
it and, for bits 2-6, sets the character's stage from 0 to 1. The sales
notice ("The newest sales rankings are in!", 0x5003D) wins when the daily
records changed; it draws the top five (`ShowTopFiveSales`).
`HasPendingNotice` is 0 during a tutorial.

### Sales charts (views 5 and 6, ov029)

A top-10 sales chart, not a list of records. `ownRanks[period][10]` are the
player's games (group 0), `builtinRanks[period][10]` the built-in ones
(group 1, item status 1 or 2); periods (enum `ShopRankingPeriod`): 0 the day,
1 the week, 2 total. Lists (in `gShopShelfPage`): 0 both merged, 1 built-in,
2 own; the period is in `gShopEntryTab`, the rank under the cursor in
`gShopSlot`. So in views 5 and 6 those three globals do not mean shelf page,
entry tab and slot. `RankShopSales` collects the counts into three
heaps (180 entries each) and sorts them (value descending, then group * 100
+ index); `SplitRankingByGroup` fills `itemRanks[4][90]` (own day, own total,
built-in day, built-in total; 255 not ranked). `DrawSalesRanking` shows the
day before `SaveRecord.saveDay`, the week before it, or no date.

The counts are save tables that `UpdateDailyRecords` fills each day:
`SaveRecord.salesToday` / `salesTodayBuiltin` (the last day rolled, own / built-in),
`salesYesterday` (the day before it; the top five rank by it), `salesLastWeek` / `salesLastWeekBuiltin`
(last week; `salesThisWeek` the running week), `totalSales` / `totalSalesBuiltin` (total).
For each day rolled it moves `salesToday` to `salesYesterday` first.

ov029 rates a game when it is shipped and rolls its sales:

- `RateShippedGame` (called by ov016): three scores in 20.12 (0-1.0). Art
  (`ComputeArtScore`): animation counts of the objects by group (weights
  1-4, cap 130) / 130 times the share of 3 hours in `editFrames[0]`. Music
  (`ComputeMusicScore`): the share of one hour in `editFrames[1]`. Rules
  (`ComputeRulesScore`): (preview plays, cap 800, plus two per-object rule
  sums, cap 270) / 1070 times the share of 3 hours in `editFrames[2]` (the
  microgame editor's time). Rating = 8 art + 4 music + 9 rules (0-21),
  clamped to 0-19 and varied at random (19 stays only on a 1-in-5 roll with
  at least 80 used slots; +1 for <= 17 with 60 or more used slots). Stored
  at game `+0xEA` (rating) and `+0xEC` (the strongest aspect,
  `GetStrongestRatingAspect`), both in the `CreationHeader`'s `0xE8` bytes.
- `RollDailyGameSales(game, unused, age)`: `gShopSalesRolls[saveDay % 84]`
  (10-30) tries with chance `gShopSalesChance[aspect][rating][age / 7]`
  percent minus a random 0-10, clamped to 1-100; returns that day's sales.
  `UpdateDailyRecords` calls it for each slot of both groups for the days
  since the last save, while the game is less than 12 weeks old.

### Preview music and the name keyboard

`StartPreviewMusic` / `UpdatePreviewMusic` play the song of the item in
work buffer 0 while its panel is open (`gShopGameSong`, `0x021B167E`, for a
game; `gShopRecordSong`, `0x021A5E24`, for a record): notes on sound
players 11-14, drums on 15, as the music editor does. It runs only while
`data_0219f010 + 0xD0` is set.

`StartNameKeyboard` (called directly, not from `gShopSteps`) fades out to
`OpenNameKeyboard` (step 117): `Menu/Factory` backgrounds, the keyboard on
`editedName` (blank refused, random names from bank 54, no cancel).
`ConfirmNameKeyboard` (step 147) copies the name into `editedName` and
`SaveRecord.playerName` (`0x021A2D5F`) and fades to `CloseNameKeyboard`.

### The scene object

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x024C8` | `spriteSets[3]` | `ShopO_00`, `ShopO_01`, `ShopO_Shelf` |
| `0x03E8C` / `0x03F64` | `homeList`, `homeSprites[9]` | [5]-[8] the four booths, [4] the marker |
| `0x04C54` / `0x04D2C` | `categoryList`, `categorySprites[16]` | [0]-[2] booth options, [3] marker, [4]-[6] marks, [7]-[10] booth arrows |
| `0x06B9C` / `0x06C74` | `tabList`, `tabSprites[25]` | ranking tabs, period tabs, date digits |
| `0x09064` / `0x0913C` | `entryList`, `entrySprites[21]` | ranking icons and places, [20] the cursor |
| `0x0AF6C` / `0x0B044` | `stageList`, `stageTiles[26]` | stages 0-21, [22] cursor |
| `0x10274` | `pairList` | *probably* the exit button (`SetExitButtonEnabled`; press = `ExitShop`) |
| `0x1062C`, `0x109E4` | `actionList`, `secondaryActionList` | `SetMenuActionButtons`, `SetMenuSecondaryActionButtons` |
| `0x12854` | `itemPanel` | a `CCase` (`ShopCase`): the item's case |
| `0x170E8` | `stagePlate` | `CShop::CStagePlate` (`ConstructStagePlate`, `DrawStagePlate`) |
| `0x18128` | `shelf` | `CShelf` |
| `0x21B0C` | prompt sprite (0x190) | |
| `0x21C9C` | `textWidget` (0x3F0) | the unlock announcement window, a `CMask` |
| `0x2208C` | `fade` | |
| `0x222D8` | `script` (0x30C) | the tutorial `EventProc` |
| `0x225E4` | `keyboard` | the name keyboard |
| `0x2DC44` | `view` | copy of `gShopView` |
| `0x2DC52` / `0x2DC53` | `flags` / `flags2` | `SHOP_FLAG_*`, `SHOP_FLAG2_*` |
| `0x2DC54` | `stageAvailable[22]` | `OpenStageMenu` |
| `0x2DC78`-`0x2DC80` | `zoomTarget`, `zoom`, `zoomStep` | 20.12 |
| `0x2DC84` | `topFive[5]` | `BuildTopFiveMenuEntries` |
| `0x2DD74` / `0x2E314` | `ownRanks`, `builtinRanks` | |
| `0x2E8B4` | `itemRanks[4][90]` | |
| `0x2EA20` | `musicTiming` | `ShopMusicTiming` |

`flags`: bit 0 daily records changed, bit 1 first rank entry valid, bit 3
item ready, bit 4 *probably* "chart needs drawing", bit 5 *probably* "panel
animating", bit 6 badge shown, bit 7 `statsShown`. `flags2`: bit 0 panel
toggled, bit 1 panel page, bit 2 `nameKeyboard`, bit 3 last stages exist.

Life cycle (vtable `vtable_CShop_021f0420`): slot 2 `StartShopScene`
(fresh-entry reset, tutorials 0x18-0x1A, `SetUpShopScene`, fade in, view by
entry mode, ranking), slot 5 `UpdateShopFrame`, slot 12
`SaveSceneStateAndRelease` (keeps the shelf's page and slot in
`gShopShelfPage` / `gShopSlot`), slot 13 `ResumeShopScene`. The step table
`gShopSteps` (`0x021EF7C0`) has 185 entries; `enum ShopStep` names
those the sources store.

Open questions: view 6 and how it is reached (booth 3 has one option);
`flags` bit 2; who reads `gShipPlaced` besides the ship screen; `gEditLock`
values 2 and 3 in the shop; `data_0219f010 + 0xD3` (set when
`data_021a2b68` is set and the shelf opens); whether `topFive` is the
previous ranking; `DrawRankingLine` and `CancelShelfLoad` (called with the
shelf on every view change); which editors `editFrames[0]` and `[1]` count.

## D.I.Y. Studio (ov003)

Scene mode 5, class `CHouse`, type `DiyStudio` (0x4C8C bytes). Bank 0x22
(`MesgHouseW.bmg`). The studio has three options and a desk calendar that
shows today's date (`GetLatestDate`) in digit sprites:

| Option | Messages (unlocked / locked) | Opens |
| ---: | --- | --- |
| 0 Super MakerMatic 21 | 1 "I am the Super MakerMatic 21" / 3 (empty) | mode 3, ov008; clears `gEditLock` |
| 1 D.I.Y. Data | 2 / 4 "D.I.Y. Data refers to your play records" | mode 31, ov010 |
| 2 message board | 6 / 5 | mode 30, ov009 |

The selection is `gStudioSelection` (`0x021A2CBC`); `SelectStudioOption`,
`PressStudioOpen`, `EnterStudioOption`. Making is locked while the three
bytes `SaveRecord.gameMakerOpen`-`comicMakerOpen` (one per kind, *probably*
"this kind's maker is open") are all 0
(`makingUnlocked` 0): the MakerMatic is hidden and, on the first locked
visit (flag 0x40000 of `SaveRecord.flags` clear; it is then set and saved),
`OpenLessonFirstMessage` shows message 0 "Welcome to D.I.Y. Studio! ...
Finish all the steps of Lesson 1 ... at WarioWare, Inc.".

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x24D8` / `0x25B0` | `buttonList`, `buttons[9]` | 0-2 options, 3-5 highlights, 6 cursor, 7 open, 8 back |
| `0x32A0` / `0x3378` | `infoList`, `infoSprites[14]` | [2] shown while the message window waits; [5]-[13] the date |
| `0x4798` | `fade` | |
| `0x4874` | `speech` (0x3F0) | a `CMask` (`ConstructMask`) around the message window |
| `0x4C64` | `makingUnlocked` | |

The message window (`SceneBase.messageWindow`) shows the option texts; its
`wide` byte is set while making is locked. Callbacks: `gStudioCallbacks`
(`0x021DFA00`, 13 entries, enum `StudioCallback`).

## Company: WarioWare, Inc. (ov004)

Scene mode 6, class `CCompany`, type `CompanyScene`. Files from
`Menu/Company` (`CompanyBHome*` the lobby, `CompanyBTut*` the lessons,
`CompanyBBeit*` the jobs, `CompanyBDojo*` the dojo); messages bank 8
(`MesgCompanyW.bmg`), for example 0x16C "Come in here for lessons on using
the Super MakerMatic 21!", 0x167 "Here you'll draw art to complete games I
didn't feel like finishing.", 0x168 "To learn advanced assembly tricks,
this is the place to go!".

### Rooms

The room is `gCompanyRoom` (`0x021A2B5D`, enum `CompanyRoom`). A fade's
`done` changes room (`SwitchCompanyRoom`): the old room is reset, the new
room (the fade's byte `+0xBC`, `CompanyScene.nextRoom`) is set up
(`SetUpCompanyRoomDisplay`, `LoadCompanyRoomGraphics`, `EnterCompanyRoom`)
and its opening message shown (`ShowCompanyRoomMessage`).

| Room | Contents |
| ---: | --- |
| 0 | lobby: three doors (`gCompanyDoor`: 0 class, 1 jobs, 2 dojo); OK enters the door (`EnterSelectedDoor`, a zoom), back leaves the building |
| 1 | jobs: a scrolling list of 16 jobs with thumbnails (`BeitTImg`) |
| 2 | class: games, records, comics (`gCompanyLessonKind`); records and comics start a tutorial unless the shelf is full (messages 0x194, 0x193) |
| 3 | the three game lessons (Ladybug, Balloon POP!, Butterflies) |
| 4 | the steps of a lesson (a scrolling list); OK starts the tutorial |
| 5 | dojo: 32 techniques |
| 6 | a technique's problem: Start, play, back |
| 7 | *probably* a worked example: "Game NN", a picture, "Object NN"; its button opens the example in the microgame editor |
| 8 | the result (judge) |
| 9 | the technique's explanation pages |

- **Lessons.** `GetLessonProgress(save, kind, lesson)` reads
  `SaveRecord + 0xA8B [kind][lesson]` (steps cleared). Game lessons have 6,
  8 and 8 steps (`gLessonStepCounts`); the steps of all three are numbered
  together (`gCompanyStep`, from 0, 6, 14). `StartSelectedLesson` requests
  mode 29 and calls `StartTutorial(gTutorialScript, kind, lesson, step)`.
- **Jobs.** `StartSelectedJob` loads the job (`StartCreationLoad(save, work
  buffer 1, 0, group 6, job)`) and stores it in
  `SaveManager.selection[0]`; if the save was dirty the "Saving!" window
  runs first. `OpenJobEditor` makes work buffer 1 the `writeRecord`, sets
  `gEditLock` 2 and `gGameApp + 0x1C` to 1, and requests mode 15.
  `AskEraseJob` / `EraseSelectedJob` erase a job's saved data. Job states
  (`GetJobStatus(save, 0, job)`, `SaveRecord + 0xA6D + job`): 3
  complete.
- **Dojo.** Technique states (`GetTechniqueStatus`): 0 locked, 1 new,
  2 open, 3 complete. In the problem room, Start (`PressProblemStart`)
  runs the board animation and after 80 frames `OpenTechniqueGame` loads
  the technique's game into work buffer 1, sets `gEditLock` 4 and requests
  mode 13 (the microgame editor). The play button (`PlayTechniqueGame`)
  requests mode 19 with `gPlayMode` 8. The result room
  (`UpdateResultRoom`): judge frames at 23 and 54, the verdict at 100
  (`ShowDojoVerdict`; passed when `gCompanyDojoResult`, `0x021A2B62`, is 1),
  then at 213 the explanation (passed) or "Try again?" (0xE2: yes room 6,
  no room 5). The explanation (room 9) shows pages of text and a picture
  per page (`gExplanationPictures`).

### Notices and the brand keyboard

`CheckCompanyNotice` picks a notice (`CompanyScene.notice`): 1
`SaveRecord.flags` bit 0x10000 clear (*probably* "name the company"), 2 the
record lesson opens, 3 the comic lesson opens, 4/6/7 a kind's maker opens,
5 when `startState` was 2, 8 `CanOpenDojo`, 9 new jobs, 10 new techniques,
11 all techniques complete. The window opens with
`StartMaskTransition(1, 16)` on the speech window (a `CMask`). Notice 4 (the
Super MakerMatic 21 opens) closes into `OpenBrandKeyboard`: `FactBrd.NSCR`,
the keyboard on `CompanyScene.brand` (no cancel, blank refused, random from
bank 55); `AcceptBrand` copies it to `SaveRecord.brand` (`gSaveBrand`,
`0x021A2D4C`) and message 0x16F shows '"<brand> Software," huh?'.

### The scene object

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x24C8` | message tables | `LoadCompanyMessages`; the job loops write 30 entries into 16-slot tables, so only 16 jobs survive (retail oddity) |
| `0x2B38`-`0x2C3E` | lesson progress, list and scroll state, zoom, `notice`, `jobStates[16]`, `techniqueStates[32]` | |
| `0x2C50`-`0x30EC` | tilemaps | named by the room that loads them |
| `0x3160` | `labels` (`CompanyLabels`, 0x8C8) | text surfaces and caches (`DrawCachedRowLabel`, `DrawCenteredLabel`) |
| `0x3A28` | prompt sprite (0x190) | the saving window |
| `0x3BB8` | speech window (0x3F0) | a `CMask`; `id` at `+0xBC` |
| `0x3FA8` | `keyboard` | the brand keyboard |
| `0xF5F4` | `brand[19]` | |
| `0xF608` | 14 widget lists and 14 sprite groups (enum `CompanyGroup`) | the zoom sprites are `CompanySwingSprite` (0x17C) |
| `0x239E0` | `fade` | `nextRoom` at `+0xBC` |
| `0x23ABC` | `widgets[5]` | [0] list scroll position, [2] hint page scroll |

The scrolling list (rooms 1 and 4) shows four rows; the handle's length is
320 / count units of 10. Dragging the handle (`UpdateListHandle`) maps its
y to `widgets[0].y`; past -36 or 28 it scrolls (`FinishListScroll` is
`widgets[0]`'s done). Callbacks: `gCompanyCallbacks`
(`0x021EB480`, 162 entries, enum `CompanyCallback`).

`gCompanyEntryMode` (`data_021a2b72`) says where the scene opens
(`StartCompanyScene`): 0 the lobby, 1 the problem room with its leave
button, 2 the hint room. The microgame editor sets 1 or 2 before it asks for
the company's scene (`GoToCompanyProblemRoom`, `GoToCompanyHintRoom`).

Open questions: what save groups 8 and 9 hold
(*probably* the problem game and the worked example of each technique);
whether notice 1 is about the brand; `fade.unknownC8` values 48, 32, 16;
`gScreens[1]` words 127-130 (`UpdateDetailsPanel`, *probably* a window).

## Factory (ov006)

Scene mode 9, class `CFactory`, type `FactoryScene`. Files from
`Menu/Factory`. A settings screen with six items (enum `FactoryMenuItem`):

| Item | What it does |
| ---: | --- |
| 0 name | keyboard on the player's name (`OpenNameEntry`, `FactNam.NSCR`, random names from bank 54); `SaveRecord.playerName` |
| 1 brand | keyboard on the brand (`OpenBrandEntry`, `FactBrd.NSCR`, random from bank 55); three labels join the brand with "games", "records", "comics" while typing (`PreviewBrandLabels`, `DrawBrandLabels`); `SaveRecord.brand` |
| 2 sound | two options, applied at once (`SetSoundOutputMode`); OK keeps it, cancel restores `savedSoundMode`; `SAVE_FLAG_SOUND_MODE` (flags bit 0) |
| 3 mic test | volume 50, mic stream on, meter 0-4 from the mean of the last 8 levels (`OpenMicTest`, `UpdateMicTestMeter`) |
| 4 erase all data | two questions (0x18000B, 0x18000C), then a timing game; only a hit erases (`EraseAllSaveData`), message 0x18000E; a miss shows 0x18000F |
| 5 staff roll | `LeaveFactoryForStaffRoll`: mode 32; hidden while `progressFlags[8]` is 0; moves that byte from 1 to 2 and saves (*probably* a "new" mark) |

Item 0 is hidden while `SaveRecord.medalState[0]` (medal 0) is 0 and item 1
while `SaveRecord.gameMakerOpen` is 0. `ResumeFactoryScene` starts with item 5
selected (*probably* back from the staff roll). The back button fades out and
returns (`LeaveFactoryScene`).

The erase timing game (`OpenEraseTimingGame`): a target swings around x 128,
25 px each way, in a 120-frame loop; the button launches a piece 28 px up
over 8 frames (`LaunchErasePiece`); a horizontal distance under 8 px is a
hit (`CheckEraseTimingHit`, sound 329, `eraseConfirmed` = 1), else a miss
(sound 330). After the erase, `FinishEraseAllData` calls
`SetSpriteFieldA4(manager, 0)` (*probably* back to the start of the game).

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x2528` / `0x2600` | `menuList`, `menuItems[7]` | [6] the cursor |
| `0x3010` / `0x30E8` | `brandList`, `brandSprites[6]` | [3]-[5] brand labels |
| `0x40F8` / `0x41D0` | `eraseList`, `eraseSprites[3]` | button, piece, target |
| `0x4620` / `0x46F8` | `buttonList`, `buttons[4]` | back, cancel, mic back, OK |
| `0x52A8` | prompt sprite | |
| `0x5438` | `fade` | |
| `0x5514` | `keyboard` | |
| `0x10B60` / `0x10B73` | `name[19]`, `brand[19]` | from the save (`LoadFactorySettings`) |
| `0x10B88` | `micInput` (0x1038) | |
| `0x11BE0` | `savedSoundMode` | |
| `0x11BE4` | `menuItem` | |

Callbacks: `gFactorySteps` (`0x021E17A0`, 40 entries, enum
`FactoryStep`). The code reaches the save through `gSaveRecord2000`
(`gSaveManager + 0x2000`).

Open questions: what `SetSpriteFieldA4(manager, 0)` does;
`data_0219f010 + 0xD3`; `data_020ca010`, passed to every sound call
(*probably* the sound manager).

## Record room (ov007)

Scene mode 26, class `CRRoom`, type `RecordPlayer` (0x19054 bytes and a
virtual base). A jukebox for all records: it loads records from the save,
plays them with the sound archive player, and has transport buttons, a
playlist, a row of banks and a card of the record playing. The shop's
record booth opens it (option 2). The exit button's fade ends in
`ShutdownSceneAndExit` (not matched: stops the voices,
`StopStreamEffect`, `ReturnToPreviousScene`).

- **Buttons** (`buttons[8]`): exit, play/pause, stop, next, previous,
  repeat, shuffle, volume knob. **Display** (`display[9]`): the time played,
  the record's length (`ShowRecordLength`), the position bar and knob.
- **Banks** (`banks[12]`): an "all" tab, ten discs (one per bank), a cursor.
  Banks 0-4 are source 0 pages 0-4, banks 5-9 source 1 pages 0-4
  (`InitRecordPlayerBanks`); a record is `StartCreationLoad(gSaveManager,
  workBuffers[0], SAVE_KIND_RECORD, source == 1, page * 18 + slot)`. Source
  1 is *probably* the built-in records, source 0 the player's own. The
  discs can be dragged to reorder the row (`DragRecordBankDisc`,
  `DropRecordBankDisc`).
- **List** (`list[61]`): five visible rows with icon, slot number and title;
  rows can be dragged (`StartRecordRowDrag`, `DragRecordListRow`,
  `DropRecordListRow`, not matched); a scroll bar.
- **Card** (`card[6]`): the title (`CreationHeader + 0x1C`), the author
  (`0x48`), an animation chosen by header byte `0xA5`, the brand (`0x35`,
  hidden when `0xA5` is set), tempo and option.

Playback (`UpdateRecordPlayback`): while playing, `SeekTempoTiming` by the
frame time (or counts down the 180-frame gap between records); each new
step plays the four melodic notes (`PlayRecordNote`: player 11 + track,
`instrument / 8`, `note + 25 * (instrument % 8)`) and up to four drums
(`PlayRecordDrum`: player 15, sequence archive 6, `drum + 14 * kit`); past
the last pattern `PlayNextRecord`. Repeat modes: 0 off, 1 all, 2 one.
Previous restarts the record if it played past position 0x3C000.

| Offset | Field | Evidence |
| --- | --- | --- |
| `0xF24C` | `fade` | |
| `0xF328` / `0xF348` | `voices[4]`, `drumVoice` | |
| `0xF360` | `recordBanks[10]` | {source, page, position} |
| `0xF3DC` | `slots[10][18]` | {title, present} |
| `0x11380` | `selectedBank` | 0 all, else bank + 1 |
| `0x11388` | `playlist[180]` | {bank, slot} |
| `0x11C40` / `0x11C44` | `current`, `order[180]` | shuffle reorders `order` |
| `0x11F14` | `timing` | `MusicTiming` |
| `0x11FB0` | `record` | the loaded `RecordFile` |
| `0x11FB8` / `0x17418` | `rowTitles`, `cardTitles` | pre-drawn titles of every record |

`RecordFile` (record_player.h) is a `CreationHeader` and the song at
`+0x100`; ov013 and ov027 use it too. Callbacks: `gRecordPlayerCallbacks`
(`0x021E5260`).

Open questions: what sources 0 and 1 are exactly; `0x11928`, `0x11FB4`,
`0x19048` (written, not read); `data_021a2b3c[5]` bits 3, 6, 7;
`data_0219f010 + 0xD0` (playback is skipped while 0); the set-up
`SetUpRecordPlayer` and the row drop are not matched.

## Super MakerMatic 21 (ov008)

Scene mode 3, class `CStudio`, type `MakerMatic` (0x3B19C bytes and a
virtual base). Opened by the D.I.Y. Studio's first option. Banks 3 and 4
(`MesgStudioW.bmg`, `MesgStudioB.bmg`: "Which game?", "Name the game.",
"You have two slots for making games: Game A and Game B ..."); graphics in
`Menu/Studio`.

1. **Category screen** (`SetUpMakerMaticScreen`): Game, Record and Comic
   MakerMatic (`categories[0..2]`). A kind is greyed out until
   the byte `SaveRecord + 0x6B6 + kind` is set. A music switch
   (`ToggleMakerMaticMusic` flips `SaveRecord.flags` bit 1) and a back
   button (`LeaveMakerMatic`, then `ExitMakerMatic`: commit the save and
   return to the studio).
2. **Slot screen** (`ChooseMakerCategory` -> `OpenMakerSlotScreen`): the
   kind's two slots are loaded with `LoadWholeCreation(gSaveManager,
   slotData[i], kind, 10, i)`; a 60-frame opening, then
   `ShowMakerSlotScreen`. Slots A and B with their titles ("Empty..."), a
   thumbnail (games), the pattern list (records) or the four panels
   (comics). An empty slot offers new and import; a filled one edit,
   delete, copy (only when the other slot is empty) and rename
   (`UpdateMakerSlotButtons`).
   - Edit (`PressMakerSlotEditOrNew`): the creation goes to
     `workBuffers[1]` with the save's brand and player name copied in, and
     the maker opens (modes 10, 16, 18).
   - New: a blank creation of the kind made by this save
     (`InitMicrogameArchive`, `InitRecordArchive`, `...Type2`), then the
     name entry.
   - Import (`PressMakerSlotImport` -> `OpenShopForImport`): mode 4 with the
     shop globals set for the kind. Back in slot 13 (`ReenterMakerMatic`) a
     valid creation in `workBuffers[0]` is stored in the slot (loadSource 0:
     the save's slot entry; 1: `SLOT_BUILTIN | id + 1`), "You imported a
     game!".
   - Copy (`PressMakerSlotCopy` -> `StartMakerSlotCopy`, "Copy?",
     `CopyMakerSlot` or `CancelMakerSlotCopy`, then `EndMakerSlotCopy`).
   - Delete (`AskDeleteMakerSlot`, "Delete this game?", `DeleteMakerSlot`).
3. **Name entry** (`OpenMakerNameEntry`): the keyboard on the title
   (`writeRecord + 0x1C`, 24 bytes), random names from banks 29, 30, 31.
   OK (`ConfirmMakerName`): blank gives "Input something. Anything."; a
   record or comic opens its maker; a game goes to the length screen.
4. **Length screen** (`OpenGameLengthScreen`, games only): "Set to what game
   length?", short (240 frames, 8 marks) or long (480 frames, 16 marks),
   with a looping demonstration (`StartGameLengthDemo` and the steps after
   it; `gMakerMaticLengthFrames`). OK writes the length to game byte
   `0xE605` and opens the game maker.

`AdoptMakerSlotCreations` runs on both slots each time they load: if header
byte `0xA5` is 1-4 or `0xA6` is 8, the five statistics at `0xEA6C` (three
frame counts with limits 3 h, 1 h, 3 h and two counts up to 800) are reset;
if the creation is from another save they are clamped and halved. Then
`0xA5` (`enum CreationOrigin`) = 0 and the author fields become this save's, so a creation in a
MakerMatic slot always counts as made by this save.

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x024C8` | `slotData[2][0x10000]` | slots A and B (group 10) |
| `0x224D8` | `thumbnails[2]` | 24 x 16 tiles |
| `0x22550` | `comicPanels[4]` | 96 x 64 |
| `0x2266C` / `0x22744` | `categoryList`, `categories[11]` | |
| `0x237EC` | `slotButtons[13]` | attached to `slotButtonList` (`0x24A9C`); visible = slot screen |
| `0x24B74` | `slots[5]` | |
| `0x2537C` | `lengthSprites[4]` | `lengthList` runs the demonstration |
| `0x2A684` | `patternSprites[48]` | records |
| `0x2FA44` | `fade` | all screen changes run from `fade.done` |
| `0x2FB20` / `0x2FB24` | `length`, `copySource` | -1 none |
| `0x2FB50` | `keyboard` | |

Globals: `gMakerMaticKind` (`0x021A2C34`), `gMakerMaticSlot`
(`0x021A2BEC`), `gMakerMaticLabel` (`0x021A2BF0`, 1 + 2 * kind + slot, 7
while naming), `gMakerMaticCallbacks` (`0x021E5540`, 50 entries).
`gGameApp + 0x1C` is set when a maker is opened from here;
`data_0219f010` bytes `0xD8`, `0xD3`, `0xD4` are set on the category screen
(meaning unknown). Music: files 0x15 (category) and 0x16 + kind (slots).

Open questions: which press handler each slot button has (the layout
table's handler words are not decoded; the names follow the active-bit
pattern); `categories[9]`, `[10]` and `slotButtons[8]`, `[9]`; the
statistics at `0xEA6C`; the list at `0x23714` with no sprites.

## Message board (ov009)

Scene mode 30, class `CBrowser`, type `MessageBoard` (0x112DC bytes). The
studio's third option, "The most popular message board" (the medals call
it the "D.I.Y. Forum"). Files `Menu/Browser`, messages bank 0x21
(`MesgBrowser.bmg`), music 0x13A.

Up to 128 threads. Thread t has title 0x210400 + t, posts 0x210000 + 4t + n
and authors 0x210200 + 4t + n (n 0-3; an empty author ends the list). Each
text starts with a tag `[[2:xxxxNN]]` (`DrawOrientedTaggedText` returns
NN): the title's tag is the thread icon 0-6, the author's the author
picture 0-19, the post's its number of lines. Example: thread 0 "Making
games is HARD!", authors AAAaaah, VROOM, KAGE.

The save holds the order of the list in `gBoardThreadOrder` (`0x021A5855`,
`SaveRecord.collectedOrder`) and a state per thread in `gBoardThreadStates`
(`0x021A58D5`, `SaveRecord.threadStates`): 0 not on the board, 1 unread, 2
read. `StartMessageBoard` calls `CollectUnlockedItems(&gSaveManager)` first,
so the "collected items" of save.h are *very probably* the board's threads
(and `SaveRecord.itemsToday`, limit 10, the threads added per day).

The bottom screen shows the thread list (19-px rows, 7 visible) with a
scroll bar and a back button; the top screen the thread window (title,
posts with author pictures and balloons) that slides in by `detailY`.
`RunMessageBoardSequence` runs the start: 0 draws one title a frame, 1
shrinks the start screen, 2 scrolls to the first new thread and opens it
(marks it read, save dirty), 3 slides the window in, 4 out after a touch.

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x2568` | `titleImages[128]` | |
| `0x3E30` / `0x3F08` | `rowList`, `rowSprites[100]` | 5 columns of 20 (enum `BoardRowColumn`) |
| `0xD3F0` / `0xD4C8` | `scrollBarList`, `scrollBar[12]` | |
| `0xE608` / `0xE6E0` | `detailList`, `detail[27]` | the thread window |
| `0x11168` | `fade` | |
| `0x11244` | `sequence` | |
| `0x11258` | `threadCount` | |
| `0x11264`-`0x11270` | scroll state | 8-frame interpolation |

Handlers: `gBoardHandlers` (`0x021E1B80`, 45). Retail oddity:
`SizeMenuScrollBar`'s second loop writes `scrollBar[i].y` where the first
writes `scrollBar[i + 1].y`; `PositionBoardScrollBar` rewrites them every
frame. Open question: `detail[18..26]`.

## D.I.Y. Data (ov010)

Scene mode 31, class `COData`, type `DiyData` (0x274B8 bytes). The studio's
second option ("D.I.Y. Data refers to your play records"). Files
`Menu/OData`, bank 0x39 (`MesgOData.bmg`). Medals and statistics.

- **Medals.** 120 medals; message 1 + m title, 122 + m description, 243 + m
  locked description ("???"). Medals 30-35 ("Rookie Creator" ...
  "Legendary Creator") show a game name from `gMedalGameNames`
  (`0x021A5A00`, `SaveRecord + 0x2CDC`, six 25-byte names, the first
  game that reached 50 ... 500 sales). The state is `gMedalStates`
  (`0x021A5955`, `SaveRecord.medalState`): 0 locked, 1/2 earned, 3/4 and
  5/6 after rewards (`GiveMedalRewards`); odd values are "new" and
  selecting the medal adds 1 (save dirty); 5/6 show the reward icon
  (`gMedalRewardIcons`). Four pages of 30, 256 px apart, 16-frame slides.
  When all medals are earned and `SaveRecord.flags` bit 0x800 is clear, a
  prompt (0x390000, "You've earned all the medals!") shows once
  (`MarkAllMedalsMessageShown`).
- **Statistics** (top screen, `statDigits[33]`):

| Digits | Value | Meaning |
| --- | --- | --- |
| 0-5 | `SaveRecord.brandCopiesSold` | copies sold of the brand (medals 23-29) |
| 6-17 | `creationsShipped[0..2]` | games, records, comics shipped |
| 18-22 | their sum | |
| 23-25 | `challengesEntered` | design challenges entered (medals 111-113) |
| 26-28 | `jobGamesShipped` | job games shipped (medals 45-46) |
| 29-32 | `friendConnections` | connections to a friend's DS (medals 89-93) |

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x24EC` / `0x25C4` | `buttonList`, `buttons[2]` | [0] back; [1] use unknown |
| `0x28A4` / `0x297C` | `statList`, `statDigits[33]` | enum `DiyDataStat` |
| `0x58EC` / `0x59C4` | `detailList`, `detail[8]` | the medal's details |
| `0x6544` / `0x661C` | `gridList`, `gridSprites[361]` | frames, cursor, pictures, new marks |
| `0x27310` / `0x27314` | `page`, `selectedMedal` | |
| `0x27328` | `medalNew[120]` | `IsMedalNew` |

Handlers: `gDiyDataHandlers` (`0x021E1920`, 126). Open questions:
medal states 3/4 vs 5/6;
`0x273A0`-`0x27493`; `buttons[1]`.

## Staff roll (ov011)

Scene mode 32, class `CStaff`, type `StaffRoll` (0x150F4 bytes). Opened from
the Factory's item 5; it returns with `ReturnToPreviousScene`. Files
`Menu/Staff`, font `OrderFont16.NFTR`, bank 0x3A (`MesgStaff.bmg`): 0
"Thanks for watching all the way to the end!", 1 "Perfect!
Congratulations!", 2 "Keep on playing!", 3-0x1F the roles, 0x20-0xD6 the
names. Music 0x242.

The credits are a touch game. 63 sections (`gStaffSections`, 0x4C bytes
each: role, six names, six creature kinds, six hit counts). For each
section the role appears on a board on the top screen, then up to six
names come in on the touch screen, each carried by a creature. Touching a
creature frees its name (kinds 0-4: one touch; a lone name is kind 5 with 3
hits; kind 6 can be hit only during part of a 100-frame cycle and only from
below). Freed names score (3 digits, max 999). Every 10 points the board
crossfades to the next colour (Black, Blue, Red) and one more part of it
lights up. A figure hangs between the screens at each section's start;
three touches knock it down (`PokeHangingFigure`). The pen leaves a trail
and plays a sound whose pan and pitch follow the touch. A pause button
opens a menu with continue and quit.

After the last section: "Thanks for watching..." or, if no name escaped,
"Perfect! Congratulations!", which sets `SaveRecord.medalState[119]`
(medal 119) to 1 and marks the save dirty; then the copyright screens,
"Keep on playing!" and a fade out.

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x24E4` / `0x2520` | `boardOff[3]`, `boardOn[3]` | the board tilemaps by colour |
| `0x27A4` / `0x287C` | `targetList`, `targetSprites[18]` | creature, name plate, name |
| `0x146B4` | `fade` | |
| `0x14790` | `captions[2]` | the board's text lines (`StaffCaption`) |
| `0x1494C` | `sequence` | steps 0-9 (enum `StaffRollStep`) |
| `0x14964` | `section` | 0-63 |
| `0x1496C` | `targets[6]` (`StaffTarget`) | |
| `0x14B84` | `score`, `streak`, `perfect` | |
| `0x150A8` | `speed` | falling sprites and scroll, up to 6x |

Steps (`gStaffSteps`, enum `StaffStep`): pause, poke, exit, resume, quit,
continue. Sequence: 0 intro (480 frames), 1 open the board, 2 the role, 3
start a section, 4 the section (touch until 210, ends at 240), 5 closing
message, 6 sub BG3 scroll, 7 "Keep on playing!", 8 wait and fade, 9 done.
`NNS_SndPlayerPause` (`0x0208C2DC`) pauses `gMusicHandle` (`0x0219F0F0`).

Open questions: what the creatures and the hanging figure look like;
stage sprites 3-5 and 10; lone-target motions 3 and 4 are handled but never
chosen; the set-up functions `SetupStaffRoll` and `SetupStaffSection` and the
formation tables are not matched; `unknown14968`, `unknown150A4`.

## Game maker home (ov012)

Scene mode 10, type `MicrogameMaker` (0x29EB0 bytes; no RTTI string). Banks
10 (`MesgGTHW.bmg`) and 11 (`MesgGTHB.bmg`, the help bar). The screen a
microgame is made from: four tabs (`tabGroup`, `gMakerTab`, enum
`MakerTab`), each with a preview and an editor that `OpenMakerPartEditor`
opens:

| Tab | Opens | Preview and extras |
| --- | --- | --- |
| 0 Art | background: mode 11 (`gGraphicsEditTarget` 0); object: mode 14 (creates the object when unused) | art buttons (background and 15 objects), free art capacity digits, animation previews, the object's name |
| 1 Music | mode 12 (`gMusicEditSong` = game + `0xB95A`) | note overview of the game's one pattern, play/pause preview with playhead, bar marks (two passes for a long game) |
| 2 Assembly | mode 13 (ov019) | item 0 the AI (start picture), item 1 the command text (keyboard) |
| 3 Info | - | item 0 the title (`CreationHeader + 0x1C`, keyboard, random button); item 1 the length (short or long, the length picker) |

The game buttons are quit, save, test play and ship. Test play
(`StartMakerTestPlay`) requests mode 19 with `gPlayMode` 3 and tempo 120.
Ship (`PressMakerShipButton`, "Ship it?", then `StartMakerShipping` and
`OpenShipScreenForGame`) replaces the scene with mode 28. Quit (`PressMakerQuitButton`, "Quit editing this
game?") asks to save if the game changed (`AreGamesEqual` with the pointer
at `gSaveManager + 0x23000`); the music keeps playing when the scene below
is the MakerMatic. The microgame editor returns with
`RequestSceneMode(6)`, which is the company, not this screen: *probably*
the end of a dojo technique.

Session globals (main bss): `gMakerTab` (`0x021A2CB0`), `gMakerArtItem`
(`0x021A2CA8`, 0 background, 1-15 object + 1), `gMakerObject`
(`0x021A2C98`), `gMakerAssemblyItem` (`0x021A2CA4`), `gMakerInfoItem`
(`0x021A2BD4`), `gMakerItemIcon` (`0x021A2CB4`), `gMakerImporting`
(`0x021A2B66`). `StartMicrogameMaker` keeps them when the manager's mode is
28 (back from the ship screen).

- **Import.** `PressMakerImportButton` sets `gMakerImporting` and fades to
  `OpenMakerImportSource`: mode 4, entry mode 2, message 0x50008 + 1, 2 or 3
  ("Select the game you want to import a background / an object from",
  "Select the product you want to import a phrase from"). Back in the hub
  (`ResumeMicrogameMaker`) the chosen game is in `workBuffers[0]` and the
  edited one waits in `workBuffers[1]`. A background asks "Import the
  background from <game>?" (`AskImportMakerBackground`,
  `ImportMakerBackground`: `CopyGameBackground`); an object opens the
  object picker (`OpenMakerImportObjectPicker`) and, for objects with two or
  more animations, the animation chooser ("Which of these do you want?",
  "Gimme" / "Nah"), then `ImportMakerObject` (`ImportObjectAnimations`); a
  phrase is imported at once. 0xA0002: "You don't have enough points to
  import objects!".
- **Object copy.** `PressObjectCopyButton` (refused when the art does not
  fit) -> `BeginObjectCopy` (used objects greyed) -> `ConfirmObjectCopyTarget`
  ("copy the AI too?": `CopyMakerObjectWithRules` /
  `CopyMakerObjectWithoutRules`) or `CancelObjectCopy`.
- **Edit locks.** With `gEditLock` 1 (`ApplyMakerReadOnly`) save, test play,
  ship and the edit buttons are hidden; edit buttons show "view". With 2 and
  4 each part has a lock byte: title `0xE9` in the header
  (`IsMakerTitleLocked`), background `0x3100`, object `0xB8FC + n`, song
  `0xBA70`, AI `0xE615`, command `0xE616`, length `0xE618`.

Game offsets used: `0xB95A` the song, `0xB961` its pattern, `0xE605` the
length (0 short, 1 long), `0xEA6C` edit statistics (play counter at
`+0xE`, max 800).

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x285C` | `sound` | 3 error, 8 text done, 13 tab, 14 select |
| `0x2894` / `0x297C` | `tabGroup`, `tabButtons[4]` | `selected` at `0x296A` |
| `0x47A4` / `0x487C` | `importList`, `importWidgets[19]` | the import object picker |
| `0x98A4` | `artPanel` | |
| `0x997C` / `0x9A54` | `artList`, `artButtons[35]` | [0] background, [1-15] objects, [16] marker, [17] cursor |
| `0x10A04` | `musicPanel` | |
| `0x1152C` | `songWidgets[50]` | playhead, track flashes |
| `0x182EC` / `0x183C4` | `lengthPicker`, `lengthWidgets[6]` | |
| `0x1E414` | `fade` | |
| `0x1E838` | `songTiming` | `MusicTiming` |
| `0x1E854` | `textEditor` | the keyboard: 9 cells for an object name, 12 otherwise |

Song preview (`songState`): 0 stopped (`StopSongPreview`), 1 playing
(`StartSongPreview`), 2 *probably* paused (`PauseSongPreview`).
Callbacks: `gMakerCallbacks` (`0x021ECD00`, 142 entries, enum
`MakerCallback`).

Open questions: the non-matching functions `LayoutMakerAnimationPreviews`,
`StoreMakerGameLength`, `AskImportMakerObject`, `AskImportMakerBackground`
and the set-up `021e00d8` were read from their sources only;
`artButtons[33]`; `ScreenSettings + 0x08` and `unknown60` of the sub screen;
the shop flags set for a phrase import.

## Record maker home (ov013)

Scene mode 16, class `CRTHome`, type `RecordHome`. Opened by the MakerMatic
(`OpenRecordMaker`) and by the shop's edit button for a record. Files
`Menu/RTH`, banks 12 (`MesgRTHW.bmg`) and 13 (`MesgRTHB.bmg`).

Two pages, chosen with two tabs (`pageTabGroup`, `page`):

- **Song page:** 24 bars (one per pattern), a timeline of 24 pattern
  thumbnails in two rows (`DrawPatternThumbnail`), the goal flag after the
  last pattern, the tempo and option sign, a playhead, play/pause and
  rewind, the time played and the length. A blank song shows one Make
  button; otherwise Make and Delete.
- **Title page:** the title (`writeRecord + 0x1C`, 24 bytes); its button
  opens the keyboard (random titles from bank 30).

Menu buttons: Quit, Save, a third button that requests mode 25 (the record
DJ, `OpenRecordDj`), Ship. Make (`OnRecordMakeButton`) fades out and
`OpenRecordInMusicEditor` sets `data_021a2c20` = `writeRecord`, `gMusicSong`
= the record's song and requests mode 17. Ship ("Ship it?",
`GoToShipScene`) sets `gShipKind` 1 and replaces the scene with mode 28.
Quit asks to save when `AreRecordsEqual(writeRecord, *data_021c5d24)` fails
(`AskSaveRecordBeforeQuit`, `AskDiscardRecordChanges`). Delete ("Delete
this music?") runs `ClearEditedSong` (not matched).

| Id | Text |
| --- | --- |
| 0xC0000 | Delete this music? |
| 0xC0001 | Quit record editing? |
| 0xC0002 | Save and return? (no user in matched code) |
| 0xC0003 | Your changes will not be saved. OK? |
| 0xC0004 | Quit viewing record? |
| 0xC0005 | Save? |
| 0xC0006 | Ship it? |
| 0xC0007 | Name the record. |

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x2550` / `0x2570` | `trackSounds[4]`, `rhythmSound` | the preview players |
| `0x2588` / `0x2670` | `pageTabGroup`, `pageTabs[2]` | |
| `0x2958` / `0x2A30` | `menuList`, `menuButtons[4]` | |
| `0x2FF0` / `0x30C8` | `barList`, `bars[27]` | 24 bars, play, rewind |
| `0x6398` / `0x6470` | `topList`, `topSprites[8]` | header, title, lock, goal flag, playhead, marker |
| `0x7968` / `0x7A40` | `patternList`, `patternSprites[52]` | labels, thumbnails, tempo, option |
| `0xC500` | `savingWindow` | |
| `0xC690` | `fade` | |
| `0xCCCC` | `script` (0x30C) | the lesson's `EventProc` |
| `0xCFD8` | `keyboard` | |
| `0x18624` / `0x18628` | `page`, `playing` | |
| `0x1862C` | `timing` | step / 32 = pattern |

Handlers: `gRecordHomeHandlers` (`0x021E3440`, 41 entries, enum
`RecordHomeHandler`; entry 4 is the two page background file names).
`gEditLock` 4 (a lesson) makes the play sequence do nothing.

Open questions: the delete function and the page loaders are not matched;
what `StartSaveJob`'s variants 9 and 11 select; bar 24 and
`patternSprites[48]`, `[49]`; `SceneBase.unknown24C5`.

## Comic maker home (ov014)

Scene mode 18, class `CMTHome`, type `ComicHome`. Opened by the MakerMatic
(`OpenComicMaker`, editing) and by the shop for a comic (`workBuffers[0]`,
`gEditLock` 1). Files `Menu/MTH`, banks 0x1A (`MesgMTHW.bmg`) and 0x1B
(`MesgMTHB.bmg`): "Use four panels to create a comic. Drawing the panels is
mostly the same as drawing game graphics, but you're limited to black and
white."

The comic (`ComicData`, 0x3800 bytes): a `CreationHeader` (kind 2), four
panels of 192 x 128 pixels at 1 bpp (`0x100 + panel * 0xC00`,
`GetComicPanel`), `panelStarted[4]` at `0x3100` and `panelLocked[4]` at
`0x3104`; the title lock is header byte `0xE9` (`IsComicTitleLocked`). The
graphics editor's "record slot" target (`GRAPHICS_EDIT_COMIC_PANEL`, formerly `GRAPHICS_EDIT_RECORD_SLOT`, 2) is a
comic panel.

Two tabs (`gComicHomeTab`: 0 panels, 1 title). Menu buttons: Quit, Save,
View (mode 27), Ship. A panel's buttons: Draw and Import (unused panel), or
Edit, Copy, Delete (used panel); on the title tab only Edit.

- Draw / Edit (panels) -> `OpenComicPanelPainter`: mode 11 with
  `gGraphicsEditTarget` 2 and `gGraphicsEditFrame` = the panel.
- Edit (title) -> `OpenComicTitleKeyboard` (random from bank 31,
  `PickRandomComicTitle`) -> `CommitComicTitle` / `CancelComicTitle`.
- Copy -> "Copy to where?" -> `StartComicPanelCopy` -> Paste
  (`PasteComicPanel`, `CopyComicPanel`) or Cancel -> `EndComicPanelCopy`.
- Delete -> "Delete this panel?" -> `DeleteComicPanelAndRefresh`.
- Import -> the shop (`OpenImportShop`: booth 2, entry mode 2,
  `gShopEntryMessage` 7); back in slot 13 (`ResumeComicHome`) the import
  picker ("Import which panel?") -> "Import this panel?" ->
  `ImportComicPanel` (`CopyComicPanelFrom`) -> "You imported a panel!".
  "Other comic" goes back to the shop (`PressOtherComic`).
- Quit -> "Quit comic editing?" / "Quit viewing comic?" -> unchanged:
  `LeaveComicHome`; changed: "Save?" -> yes saves and leaves; no -> "Your
  changes will not be saved. OK?".
- Save -> `FinishComicSave` (`UpdateSavedCreationCopy(gSaveManager,
  workBuffers[1], 2)`).
- Ship -> "Ship it?" -> `ShipComic`: mode 28 (replace), `gShipKind` 2.

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x2500` / `0x2528` | `preview`, `thumbnails[4]` | the large panel; 8 x 8-tile thumbnails |
| `0x262C` / `0x2714` | `tabGroup`, `tabs[2]` | |
| `0x29FC` | `menuList`, `menuButtons[4]` | Quit, Save, View, Ship |
| `0x3094` / `0x344C` | `emptyList`, `panelButtonList` | Draw, Import / Edit, Copy, Delete |
| `0x3D2C` | `panelList`, `panelSprites[9]` | thumbnails, marks, cursor |
| `0x4EAC` | `importList`, `importSprites[11]` | the import picker |
| `0x65EC` | `guideList`, `guide` | slides in from the left; pose `gComicGuidePose` |
| `0x6834` | `savingWindow` | |
| `0x69C4` | `fade` | |
| `0x7000` | `script` (0x30C) | |
| `0x7318` | `keyboard` | |
| `0x12964` / `0x12968` | `copySource`, `shownPanel` | |

Globals: `gComicHomeTab` (`0x021A2C10`), `gComicGuidePose` (`0x021A2C18`),
`gComicSelectedPanel` (`0x021A2C28`), `gComicImporting` (`0x021A2B6E`); they
are reset on entry unless the manager's mode is 28. Callbacks:
`gComicHomeCallbacks` (`0x021E2C00`, 56 entries, enum
`ComicHomeCallback`).

Open questions: which modes return to slot 13 besides the shop;
`headerSprites[2]` and `[3]` (animation = `pairSlot[2]` / `gEditLock`); the
guide and pose 0; `gEditLock` 3 and 4 for comics; the thumbnail drawing
and set-up functions are not matched.

## Job editor (ov015)

Scene mode 15, class `CGTBeit` ("Beit": part-time work), type `JobEditor`.
The editor of a freelance graphics job, opened from the company's jobs
room (`OpenJobEditor`, `gEditLock` 2). Bank 0x35 (`MesgGTBB.bmg`): "You've
been hired for a job drawing game graphics to finish games. You're given a
simple design spec for reference, but you can design it however you
like!"; bank 0x34 (`MesgGTBW.bmg`): 0 "Delete this job graphic?", 1 "Exit
job editing?", 2 "Your changes will not be saved. OK?", 3 "Save?", 4 "Ship
it?", 5 "Name the game.", 6 and on the part labels.

- 16 jobs: the built-in games `E/G/B/B00.GP`-`B15.GP`. The job is
  `gSaveManager.selection[0]`. The game is `writeRecord` = `workBuffers[1]`;
  `InitializeJobEditor` loads the job from save group 7 when the buffer is
  not valid. `originalGame` (`0x24C8`, 0x10000 bytes) is the job as shipped;
  parts are restored from it.
- Each job has 1-5 parts to draw (`gJobParts`): an area of an object frame
  or of the background. Labels 0x340006 + job * 5 + part (job 4: EYES,
  NOSE, MOUTH). Painting (`OpenJobPartPainter`) opens the graphics editor
  (mode 11) in its part mode (`GRAPHICS_EDIT_OBJECT_PART` 4 or
  `GRAPHICS_EDIT_BACKGROUND_PART` 3) on the part's area.
- Game bytes `0xF680`-`0xF684`: one flag per part, 1 while the part is
  unpainted (`IsGamePartPainted`, `MarkGamePartUnpainted`,
  `MarkGamePartPainted`). `RestoreJobPartIfEmpty` sets the flag again and
  restores the shipped frame when the painted area is empty.
- Two tabs (parts, title). Menu buttons: exit, save, play, ship. Play
  (`PlayJobGame`): mode 19, `gPlayMode` 3, tempo 120. Ship (`ShipJob`) sets
  header byte `0xA5` to 2, then `LeaveShippedJob` replaces the scene with
  mode 28. Saving writes the job index to `SaveRecord.selectedEntry`
  (`0x2D72`, copied to `selection[0]` at load) and raises the job's state
  to 2 (*probably* "started").
- `ReenterJobEditor` (slot 13) redraws the parts when the manager's mode is
  11 (back from the graphics editor).

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x024C8` | `originalGame[0x10000]` | |
| `0x12500` | `partCanvas` | the chosen part's preview |
| `0x125B4` / `0x1269C` | `tabGroup`, `tabs[2]` | |
| `0x12984` | `menuList`, `menuButtons[4]` | exit, save, play, ship |
| `0x13E24` | `partList`, `partWidgets[17]` | frames, icons, painted marks, cursor |
| `0x15EDC` | `savingSprite` (0x190) | |
| `0x1606C` | `fade` | |
| `0x16148` | `scriptPanel` (0x30C) | |
| `0x16454` | `titleEditor` (0xB64C) | a `Keyboard` |
| `0x21AA0` | `job` | 0-15 |

Callbacks: `gJobEditorCallbacks` (`0x021E3040`, enum
`JobEditorCallback`). Open questions: `JobPart.layers` (nine frames drawn
over a part and then discarded); `tilemap12534`, `widgets130F4[0..1]`,
`partWidgets[0]`, `titleWidgets[0]`.

## Ship screen (ov016)

Scene mode 28, class `CShip`, type `ShipScreen` (0x17D40 bytes and a
virtual base). Banks 9 (`MesgShipW.bmg`), 0x1C (`MesgShipB.bmg`) and 0x20
(`MesgBCode.bmg`, 100 four-letter codes); graphics `Menu/Ship`. How the
player gets here and back is described in
[Shipping](#shipping-and-the-shop-round-trip).

Pages (`page`, `nextPage`, enum `ShipPage`): 0 intro, 1 package colour and
shape ("Select the cartridge shape and color.", "Select the shape and color
of the label.", "Select the book color."), 2 logo colour and style, 3
import setting ("Lock this game and prevent other people from importing
it", "... anyone but Wario ...", "Other people can freely import this ..."),
4 description ("Write a brief description.", the keyboard), 5 the shipping
animation. Next (`PressShipNext`) writes the page's choices into the
creation's header; back (`PressShipBack`, also the keyboard's cancel) goes
to the previous page. The description page zooms the screen to 2.0
(`StartShipZoom`, `ApplyShipZoom`: the BG affine matrix of `gScreens[1]`)
and shows the package as a `CCase`.

Header bytes written (see `CreationHeader` in save.h): `0x35` brand (from
`SaveRecord.brand`), `0x48` author (from `SaveRecord.playerName`), `0x5B`
description (72 bytes, ends at `0xA3`), `0xA6` package shape, `0xA7` logo
style, `0xA8` colour, `0xA9` logo colour, `0xCF` the four-letter code
(`MakeShipCode`), `0xE8` import lock (0 free, 1 locked).

On start (`StartShipScreen`) the creation is stamped (with
`creationsShipped[kind]` or `jobsShipped[kind]`, a random value, today) and
the intro plays when `gShipShowIntro` is set. The shipping animation
(`StartShippingAnimation`, when `gShipPlaced` is 1): `ShipCreation` updates
counters and checksums and starts the saving window; the finale tiles,
the box lifts and closes (sound 369), the conveyor drops the pairs (sound
243) and waits for the save (`WaitForShipSave`), the truck drives off
(sound 250), then the shipped message (300 frames) and the return
(`ReturnFromShipScreen`). Lessons return right after the animation.

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x2700`, `0x34C8`, `0x4400`, `0x51C8` | choice rows: colours, shapes, logos, locks | each with its cursor last |
| `0x56F0` | `navButtons` | 0 quit (*probably*), 1 back, 2 next (*probably*) |
| `0x7358` / `0x8D78` | `conveyor[16]`, `truck` | |
| `0x94D8` / `0x9794` | `packageCase` (`CCase`), `caseSprites[29]` | |
| `0xC144` | `savingWindow` | |
| `0xC2D4` | `fade` | |
| `0xC6BC` | `creation` | |
| `0xC6C0` / `0xC6C4` | `page`, `nextPage` | |
| `0xC6F4` | `keyboard` | |

`StartSaveJob`'s variant for the saving window is 5 + 7 * kind for
an own creation, 6 + 7 * kind for a lesson, 7 + 7 * kind for a job.
Callbacks: `gShipCallbacks` (`0x021E53F0`, 65 entries, enum
`ShipCallback`); file names `gShipFiles` (`0x021E419C`; entry 0 is
"wari", the code of jobs and lessons).

Retail oddities: `SelectShipLock`, out of range, hides the colour cursor
instead of the lock cursor; `DropShipSprite` starts sprites 192 pixels
higher on the main engine, so the main engine is *probably* the upper
screen here.

Open questions: `navButtons[0]` and `[2]` are inferred from visibility;
`sprite8B30` / `list8A58` and the intro previews [0]-[2].

## Record DJ (ov027)

Scene mode 25, class `CRPlay`, type `RecordDj` (0xD1DC bytes and a virtual
base). Plays one record on a turntable: the counterpart of the comic
player. Files `Menu/RPlay`; no message bank. Opened by the shop's play
button for a record, by the record home's third button and by the
transfer code (`TryProduct`, type 1). The record is
`SaveManager.writeRecord`, a `RecordFile`. The exit button's fade ends in
`ExitRecordDj` (stops the voices and the effect, `ReturnToPreviousScene`).

Main screen: play/pause, stop, the disc and its label (pattern number),
loop, volume and pitch knobs with 25 pitch lamps, 24 pattern buttons, five
track mute buttons, an effect knob and four effect buttons, and four
sample pads with five banks. Sub screen: speakers, level meters, the card
(title, author, brand, tempo, option, the transfer count while a transfer
runs) and the description (`0x5B`-`0xA3`) drawn on sub BG.

- Playback (`UpdateRecordDjPlayback`): `SeekTempoTiming(frame time *
  speed)`; at the end of a pattern `nextPattern` starts (the same one when
  looping). Each step plays the unmuted melodic tracks (players 11-14) and
  up to four drums (15).
- The disc turns once per pattern. A touch within 12 px of its centre
  restarts the pattern; elsewhere it scratches (`ScratchRecordDjDisc`): the
  stylus angle against the disc becomes a playback time
  (`ConvertDiscAngleToTime`: angle * 15 * 120 / BPM).
- Pitch knob: -12..12 semitones, 2 px each, a sticky notch at the centre;
  BPM = bpm + bpm * pitch / 12 (up) or / 24 (down); the notes get the tempo
  ratio and the track pitch, so pitch and tempo move together.
- Effects: off, `LoadSoundBuffer` kind 0 (a delayed copy of the output),
  kind 5 (`/Sound/NoiseData2_Grange_32k.bin`), kind 4
  (`/Sound/NoiseData1_32k.bin`). The effect knob writes
  `data_0219f010 + 0xEC`, *probably* the mix level.
- Pads: keys up/X, left/Y, right/A, down/B or touch play
  `gRecordDjPadSounds[bank][pad]` (sounds 251-270) with the pitch applied.

| Offset | Field | Evidence |
| --- | --- | --- |
| `0xD050` | `fade` | |
| `0xD12C` / `0xD14C` / `0xD154` | `voices[4]`, `drumVoice`, `sound` | |
| `0xD15C`-`0xD169` | `playing`, `pattern`, `nextPattern`, `loopPattern`, `trackOn[5]` | |
| `0xD19C`-`0xD1A0` | `scratching`, `touchAngle`, `scratchTime` | |
| `0xD1A4` | `timing` | `MusicTiming`; `stepReached` is read as a byte |
| `0xD1C0`-`0xD1D8` | `volume`, `effectLevel`, `speed`, `pitch`, `padBank`, `effect` | |

Callbacks: `gRecordDjCallbacks` (`0x021E2180`). Open questions:
`0xD198` and `unknownD1C8`; what effect kind 0 sounds like; the set-up
`SetUpRecordDj` is not matched.

## Comic player (ov028)

Scene mode 27, class `CMPlay`, type `ComicPlayer`. Files `Menu/MPlay`, fonts
`OrderFont24.NFTR` and `OrderFont16.NFTR`. Opened by the shop for a comic and
by the comic home's View button. The comic is `SaveManager.writeRecord`.

`SetUpComicPlayer` (not matched) loads both fonts and picks a jingle
at random. The title page (`DrawComicTitlePage`) shows the title
(`CreationHeader + 0x1C`) and the author (`+0x48`) with the 16-pixel font
and loads the comic's colours from header bytes `0xA8` and `0xA9`. Each
touch or A press (`ShowNextComicPage`, `ShowNextComicPageOnA`) shows the
next page; pages 1-4 draw a panel (`DrawComicPanel`) scaled into a canvas
on main BG3. After page 4 the end jingle plays and back and replay become
active (`PressComicBackButton`, `PressComicReplayButton`, `RestartComic`).
`UpdateTransferCountDisplay` shows a count while a transfer runs, so the
player is *probably* also used by the transfer screens.

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x24D8` | `canvas` | the scaled panel |
| `0x2768` / `0x2840` | `buttonList`, `buttons[2]` | back, replay |
| `0x2FA0` / `0x307C` | `titleText`, `subtitleText` | `ComicText` (0xDC); the second holds the author |
| `0x3158` | `fade` | |
| `0x3240` | `page` | 0 title, 1-4 panels, 5 the end |
| `0x3244` | `comic` | `writeRecord` |
| `0x3260` | `jingle` | 0-3; `gComicStartJingles`, `gComicEndJingles` |

Steps: `gComicSteps` (`0x021DFA68`, 8 entries, enum `ComicStep`).
Open question: `list2EC8` (activated after each page, meaning unclear).

## Save data used by the menus

| Field | Meaning | Used by |
| --- | --- | --- |
| `SaveRecord.brand` (`0x28`, 19 bytes) | the player's brand | Factory, company brand keyboard, copied to header `0x35` |
| `SaveRecord.playerName` (`0x3B`, 19 bytes) | the player's name | Factory, shop name keyboard, copied to header `0x48` |
| `gameMakerOpen`-`comicMakerOpen` | one per kind, the kind's MakerMatic is open | studio, MakerMatic, shop's edit button, Factory's brand item |
| `groupPairSlots[3][2]` (`0x6D4`) | *probably* the MakerMatic's slot entries | ov008 |
| `jobStatus` (`0xA6D`) / `techniqueStatus` (`0xA94`) | job and technique states, 3 complete | ov004, ov015 |
| `lessonStepsDone[3][3]` (`0xA8B`) | lesson steps cleared | ov004 (`GetLessonProgress`) |
| `stageState[22]`, `stageScores[22][3]` | the shop's stages | ov002 |
| `progressFlags` (`0x2B1C`) | buildings open; `[7]` the dojo door; `[8]` the staff roll item | ov001, ov004, ov006 |
| `flags` (`0x2B2C`, `gSaveFlags`) | bit 0 sound mode, bit 1 MakerMatic music, bits 2-8 shop notices, 0x800 all-medals message shown, 0x10000 company notice 1, 0x20000 last stages, 0x40000 studio welcome shown | many |
| `threadOrder`, `threadStates` (`0x2B31`, `0x2BB1`) | the message board's thread order and states | ov009 |
| `medalState[120]` (`0x2C31`) | medal states | ov010, ov011 (medal 119), ov006 (medal 0) |
| `editTime[3]` (`0x2CB0`) | time spent in each kind's maker | `IncrementCounter` |
| `0x2CAC`-`0x2CD4` | copies sold, job games shipped, connections, products sent and received, friend codes, design challenges | `UpdateMedals`, ov010 |
| `0x2CDC` | six 25-byte game names (medals 30-35) | ov010 |
| `selectedEntry` (`0x2D72`) | the job last saved; `SaveManager.selection[0]` at load | ov004, ov015 |
| `0x2D73` | `gSaveStageThemes[5]` | ov002 |
| `totalSales`-`salesLastWeekBuiltin`, `salesThisWeek` | per-slot sales by day, week and total | ov002, ov029 |

`SaveManager` fields used: `workBuffers[0]` (`0x3000`, the shop's item, an
import source) and `[1]` (`0x13000`, the creation being edited);
`gSaveManager + 0x23000` holds a pointer to the last saved copy of the
creation (`SaveManager.savedCopy`, formerly `headerCount`); `loadSource` (`0x28B10`, 0 a
creation from a save slot, 1 a built-in one); `writeRecord` (`0x28B2C`);
`pairSlot[3]` (`0x28B30`); `selection[0]` (`0x28B48`, the job number);
`dirty` (`0x28B08`). `gSaveRecord2000` is `gSaveManager + 0x2000`; several
screens reach the record's flags through it.

## Other globals

| Address | Name | Meaning |
| --- | --- | --- |
| `021A2C24` | `gEditLock` | see [The edit lock](#the-edit-lock) |
| `021A2CD4` | | `+0x18` the saving window's break counter (frames); `+0x1C` set when a maker is opened from the MakerMatic |
| `0219F010` | | `+0xD0` *probably* sound on (previews play only while set); `+0xD3` busy while saving or playing; `+0xD8`, `+0xD4` set by the MakerMatic; `+0xEC` the DJ's effect level |
| `020CA010` | | *probably* the sound manager or menu music player; passed to every sound call |
| `021CC990` | `gTutorialScript` | the tutorial script state |
| `021A2C90`, `021A2CA0`, `020C0B54` | `gShipKind`, `gShipPlaced`, `gShipShowIntro` | the shipping round trip |
| `021A2B5E` | | set: the record home does not restart the menu music |

## Open questions

Questions that span several screens (each screen's section lists its
own):

- The meaning of `gEditLock` 3 and 4: the ship screen reads 3 as a lesson,
  ov013 reads 4 as one, ov004 sets 4 for a dojo technique.
- Scene mode 8 (a 0x5C-byte scene built in main).
- `data_0219f010` bytes `0xD0`, `0xD3`, `0xD8` and `data_020ca010`.
