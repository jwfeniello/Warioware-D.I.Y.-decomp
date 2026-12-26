# Shared menu code (main 0x02038000-0x02048000)

This range of the main binary holds the classes and helpers that every menu
screen uses: the sprite controls the screens are built of, the scene base's
prompt window and message bar, the message window, the on-screen keyboard,
the shelf of saved creations, the case view of a creation, the tutorial
balloon and the script runner behind it, and the mask (a display window
that opens and closes). The screens themselves are described in
[game_menus.md](game_menus.md); the scene base in
[microgame_engine.md](microgame_engine.md#the-scene-base).

The types are in [include/wwdiy/menu_ui.h](../include/wwdiy/menu_ui.h)
(prefix `MENU_UI_`). It includes [scene.h](../include/wwdiy/scene.h), so a
source needs only this header for `SceneBase`, `SceneList`, `SceneSprite`,
`SceneCallback`, `gSceneSteps`, the BG layers and `CanvasSurface`.
`MENU_UI_FIELD` checks each named field's offset at compile time; gaps are
padding named after their start offset.

Function names are the ones given in the menu clean-up pass; they are
provisional. *Probably* marks a reading the code supports but does not
prove.

## Classes

The classes come from the RTTI names next to their vtables:

| Class | vtable | Size | Built by | Header type |
| --- | --- | --- | --- | --- |
| `9IMenuBase` | `020C1998`, `020C19F8` (control), `020C1A68` (virtual base) | 0x24C8 | `ConstructSceneBaseControls` | `SceneBase` (scene.h) |
| `14CDisplayObject` | (typeinfo `020C0544`) | 0xC8 | `ConstructWidget_0200dc94` | `SceneWidget`, `MenuWidget` |
| `23CDisplayObjectContainer` | (typeinfo `020C0558`) | 0xD8 | `ConstructDisplayContainer` | `SceneList`, `MenuList` |
| `7CSprite` | (typeinfo `020C054C`) | 0x170 | `ConstructWidgetList_02011758` | `MenuSprite` (= `SceneSprite`) |
| `9CKeyboard` | `020C1B7C` | 0xB64C | `ConstructKeyboard` (`0x0203A888`) | `Keyboard` |
| (prompt sprite) | `020C1844` | 0x190 | `ConstructSavingWindow` (`0x02039E10`) | `MenuPromptSprite` |
| `6CShelf` | `020C1D70` | 0x99E4 | `ConstructShelf` (`0x0203D560`) | `Shelf` |
| `N6CShelf6CMediaE` | `020C1D28` | 0x174 | `ConstructShelfMedia` | `ShelfMedia` |
| `5CCase` | `020C209C` | >= 0x2BC | `ConstructCase` / `ConstructCaseBase` (`0x020406DC` / `0x02040814`) | `CreationCase` |
| `16CTutorialBalloon` | `020C2164` | 0x1404 | `ConstructTutorialBalloon` (`0x02043D54`) | `TutorialBalloon` (`SceneBase.panel`) |
| `5CMask` | `020C2244` | >= 0x3F0 | `ConstructMask` (`0x02045D24`) | `MenuMask` |
| `10CEventProc` | `020C2860` | 0x30C *probably* | `ConstructEventProc` (`0x02046AD8`) | `EventProc` |
| (no class) | - | 0xD8 | `InitMessageWindow` (`0x020435B8`) | `MessageWindow` (`SceneBase.messageWindow`) |

Other RTTI names seen next to these: `14CActiveMessage`,
`18CDisplayObjectFade`, `21CRadioButtonContainer`, `10CSpriteEx2`,
`6CEvent`, `5CShop`. `CMask` derives from `CDisplayObject` (fields from
0xC8), not from `CSprite`.

The 0x3F0-byte object that several screens build with `ConstructMask` and
use as a speech or text window (ov003 `StudioSpeechWindow`, ov004
`CompanySpeechWindow`, ov002 `ShopTextWidget`, the `scriptText` of the
maker homes) is this `CMask`: ov003's fields `flags` (0xC8) and `state`
(0xC9) are the mask's `bits` and `mode`, and the company opens its window
with `StartMaskTransition`.

## Controls

The menus are trees of controls: widget lists (`MenuList`) with sprites
(`MenuSprite`) attached.

- **Flags.** Byte 0x20 of every control: bit 3 visible (`SetControlVisibility`
  writes it; `MENU_CONTROL_VISIBLE`), bit 7 locked (`SCENE_CONTROL_LOCKED`).
  Byte 0x21 bit 6 held (`MENU_CONTROL_HELD`). Some code tests these as bit
  fields; use `MENU_CONTROL_BITS(c)->visible` or `MENU_HELD_BITS(c)` there (a
  mask test compiles differently).
- **Callbacks.** Press handlers get (receiver, control). They are
  `SceneCallback` member pointers copied from a screen's table with the
  `this` adjustment lowered by 0x70.

`MenuSprite` (0x170 bytes):

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x04` | `layout` | the `MenuLayout` record it was attached with; the page buttons read the press sound at `+0x14` |
| `0x08` | `parent` | the list it is attached to |
| `0x10` / `0x12` | `screenX`, `screenY` | the sprite's screen position (ov004, ov010); subtracted from the touch while dragging |
| `0x14` / `0x16` | `x`, `y` | |
| `0x18` | `order` | drawing order (shelf item i gets i + 3, a dragged one 1) |
| `0x1A` / `0x1C` | touch width, height | the keyboard sets 8 x 8 keys, 12 x 8 tabs, 18 x 8 and 24 x 8 buttons |
| `0x1E` | `touchIndex` | the touch history entry of the press |
| `0x24` | `motion` | the motion object; `motionFlags` `0x2C` (bit 0 the active bit `SetAnimationActive` writes), `motionX` / `motionY` `0x38` / `0x3A` |
| `0x58` / `0x5C` | `receiver`, `step` | `step` runs every frame |
| `0x6C` | `press` | called with the sprite when touched |
| `0x74` | `release` | |
| `0x7C` | a callback | set with `release` on arrows and page areas; *probably* "the touch left the sprite" |
| `0x8C`, `0x94`, `0x9C` | `hold8C`, `hold94`, `callback9C` | named after what the shelf stores there |
| `0xB4` | `done` | the end of a motion |
| `0xBC` | `id` | |
| `0xC0` | `sound` | |
| `0xC8` | `image` | the sprite image; its first short is the NCER cell while it has no NANR (`MENU_SPRITE_CELL`); `+0x04` (sprite `0xCC`) nonzero while an animation plays; `+0x78` the animation index |
| `0x164` | attributes | OAM bit fields (tile, priority, palette) |
| `0x16C` | `target` | VRAM target: 0x10 main, 0x20 sub (`GRAPHICS_*` of canvas.h) |

`MenuWidget` (0xC8, `CDisplayObject`) has x, y, motion (`motionY` 0x3A),
receiver, step, done and sound. `MenuList` (0xD8, the container) adds
`parent` 0x08, touch size 0x1A / 0x1C, `callbackA4` 0xA4 (the balloon's tag
callback), `sound` 0xC0 and a byte at 0xD4. `MenuLayout` is the 0x40-byte
layout record: halfwords 0 VRAM target, 2 x, 4 y, 8 animation, `pressSound`
`0x14` (`MENU_NO_SOUND` -1), press callback `0x18` (filled by each overlay's
`__sinit`).

`ShowButtonStateAndPlaySound(scene, sprite, set, animation, soundOffset)`
(`0x02037BD4`, just below this range) is called on almost every button
press: it casts the control to `CSprite`, sets the animation and, when the
layout's sound is not -1, plays it plus `soundOffset` on `scene->sounds[0]`.

## Prompt windows and scene steps

The prompt window belongs to the scene base (its fields and step routines
are described in [microgame_engine.md](microgame_engine.md#the-prompt-window)).
The functions at the start of this range open it: they store the callbacks,
draw the message into BG1 characters, show the prompt list, play
`openSound` and start an opening step of `gSceneSteps`:

| Function | Address | Window | Step |
| --- | --- | --- | --- |
| `ShowPromptPair` | `0x0203812C` | pair, button 1 animation 0 | 34 `OpenPromptPairWindow` |
| `ShowPromptPairSecondLit` | `0x0203822C` | pair, button 1 animation 1 | 34 |
| `ShowPromptChoice2` | `0x02038290` | choice, two buttons | 25 `OpenPromptChoice2Window` |
| `ShowPromptChoice3` | `0x02038340` | choice, three buttons | 32 |
| `ShowPromptChoice` | `0x020383E8` | common part of the two above: `closeSound` 12, unlocks buttons 2-4 | its argument |
| `ShowPromptSingleA` / `ShowPromptSingleB` | `0x02038514` / `0x02038600` | single, button 5 or 6, no `promptControl` | 31 / 26 |
| `ShowPromptPlain` | `0x020386EC` | plain (no buttons; the saving window) | 29 |
| `CancelPromptWindow` | `0x020387D4` | closes at once: hides `promptControl` and buttons 0, 1, 2, 3, 5, 6 | 7 `CloseCancelledPrompt` |

`CancelPromptWindow` is the user of `gSceneSteps[7]` that scene.h had not
found (`MENU_SCENE_STEP_CLOSE_SINGLE_ALT`).

- `SetPromptLayout` (`0x02038880`) sets every layout field `0x130`-`0x198`
  of the scene base in one call.
- `SizePromptToText(scene, tiles, message, textFirstTile, darkenBehindPrompt,
  openSound, closeSound, extraHeight)` (`0x020388FC`) computes the window
  from the message's text size and calls `SetPromptLayout`. The screens call
  it as `SizePromptToText(scene, frame, message, 512 / 640 / 768, 1, 11, 12,
  20)`. `ShowSizedPromptChoice2` (`0x02038A28`) does that and then
  `ShowPromptChoice2`.
- Usual sounds: open 11, close 12 (`MENU_PROMPT_OPEN_SOUND`,
  `MENU_PROMPT_CLOSE_SOUND`).
- `DrawPromptText` (`0x02038BBC`) draws one centred line over an image into
  main BG2 characters at 0x6600 (32 x 3 characters); it is not the prompt
  window.

### The prompt sprite (`MenuPromptSprite`)

A `MenuSprite` with a 23-state machine (`UpdateSavingWindow`,
`0x02039E48`): `state` 0x170, `sequence[5]` 0x174 (`ClearStepSequence`,
`AdvanceStepSequence`), `finished` 0x188, `unknown18C`. Built by
`ConstructSavingWindow`. The screens use it as the saving window: shown with
`ShowPromptPlain(scene, sprite, gNoCallback)` and started with
`StartSaveJob(sprite, variant)` (`0x0203A2DC`; the ship screen
passes 5, 6 or 7 + 7 * kind). `FinishSavingWindow` (`0x0203A394`) ends it:
state 0, the done callback, sound 89 (`MENU_PROMPT_SPRITE_SOUND`) and bit 2
of `data_021a2b3c[5]`. ov006 `FactoryPromptSprite`, ov015 `JobSavingSprite`
and shop.h's prompt sprite are the same class; the clean-up replaces them.

### The fade (`SceneFade`)

A 0xDC-byte control built by `ConstructListControl`:
`ShowControlWithParams(&fade, mode, frames, ...)` fades in (mode 1) or out
(mode 2), and `done` (0xB4) runs when it ends. Byte 0xC8 is the set of
screens it covers (0x10 main, 0x20 sub, 0x30 both). Every screen has one;
the overlay headers used to carry copies of the definition and local
duplicates under other names (`FactoryFade`, `JobFade`, `ShopFade`,
`ComicFade`, `RecordHomeFade`, `PlayFade`); the clean-up replaces them with
`SceneFade` where the sources still match.

## The message bar

Rows 20-23 of the sub screen (described in
[microgame_engine.md](microgame_engine.md#the-message-bar)).

- `widgets[2]` of the scene base is the bar's widget (`MENU_BAR_WIDGET`,
  `MENU_BAR_WIDGET_OF`). `InitializePromptTextLayers` puts it at (2, 32);
  its step `SCENE_STEP_BG_SCROLL_1E4` copies it to a sub-screen BG scroll,
  its `callbackA4` is `DrawMessageBarText` and its done `UpdateMessageBar`.
  `ShowMessageBarText` (`0x02039324`) and `ReturnMessageBar` (`0x02039864`)
  move it back to y 32 (`MENU_BAR_REST_Y`). `gSceneSteps[22]` is a second
  `UpdateMessageBar` entry.
- `barMessage` (`0x23C8`) is a `const char *`, the next character to draw:
  `DrawNextMessageGlyph` (`0x02039198`) types the bar text one character
  per call and advances it. `ShowMessageBarText` stores a text pointer in
  `barMessage`, `barShownMessage` and `barPendingMessage`. `0x23DC` and
  `0x23E0` are the pen x and y in pixels (reset to 2, 1; a newline sets x 2
  and adds 11 to y); `0x23E4` the text colour (2 after a reset, changed by
  colour tags, 14 at construction). `barCanvas.methods[1]` is the canvas
  clear (`MenuCharCanvasMethods`).
- Sub BG1 and BG2 scroll x are set to -2.

### Message texts

A message is UTF-8 text with tags: byte 26 (`MESSAGE_TAG_START`), a length
byte, then a command parsed by `ParseMessage` (`0x0200BA7C`) into a
`MessageCommand` (`MenuMessageCommand`, 0x28 bytes). `ReadMessageGlyph`
reads one character (up to 30 bytes) or runs the tags in front of it;
reading stops after a tag that set a command kind. `MeasureMessageWidth`
gives the widest line up to a tag that changes the balloon (5; 13 with
value <= 3) or, with its second argument, also up to tags that take time
(1, 2, 4, 6, 10, 12, 15; 8, 9, 11 with value >= 2). `CountMessageLines`
counts non-empty lines up to tag 0, 5 or 13 (value <= 3).

The tag kinds as the tutorial balloon runs them (`RunBalloonTag`, enum
`BalloonTag`):

| Kind | Effect |
| ---: | --- |
| 0 | clear the text, pen to the start |
| 1 | pause until a touch or A; `nextIcon` shown |
| 2 | delay `value & 0xFF` frames |
| 3 | speed = value (frames per character) |
| 4 | centre the following text (up to the next timed tag) |
| 5 | show or hide the panel, with the speakers and the balloon |
| 6 | move the panel (`RunBalloonMoveTag`) |
| 7 | select the speaker (0 left, 1 right); loads its palette on both screens |
| 8, 9, 11 | a speaker command on both, left, right |
| 10, 12 | move the left, right speaker |
| 13 | a balloon command (hide, show, open, close, keyframes) |
| 15 | move the balloon list (y follows the panel) |
| 17 | show or hide `sprite918` and the pointer |
| 18 | next message entry |
| 19-21 | call `list.callbackA4` on `list.receiver` |
| 22 | sound `value` (< 9) from `RunBalloonTag_data_020b8104` |
| 23 | `data_0219f010` byte 0xD3 = value != 0 |

The message window knows only 0 (clear) and 1 (pause); 4 and 0x12 are
listed there with no effect.

## The message window (`SceneBase.messageWindow`)

A text window at `SceneBase + 0x23E8` (`MessageWindow`, 0xD8 bytes,
`MESSAGE_WINDOW_OF(scene)`): a canvas of 23 (wide: 30) x 3 tiles on sub BG2
(target 0x26, VRAM 0x200) with a frame tilemap (`str_MBaseBalloon_NSCR`, or
`str_MBaseBalloonL_NSCR` when wide), a character and a text canvas, a text buffer
(0x64) and a sound. `InitMessageWindow` and `LoadMessageWindow` build it.

| Offset | Field | Meaning |
| --- | --- | --- |
| `0xBC` / `0xC0` / `0xC4` | `delay`, `wait`, `speed` | typing timing |
| `0xC5` | `width` | columns while opening or closing (-1 closed); `DrawMessageWindowFrame` redraws the frame at that width |
| `0xC6` | `color` | |
| `0xC8` / `0xCA` | pen x, y | |
| `0xCC` | `bits` | 0 stopped, 1 open, 2 done, 3 paused (waiting for a touch: the studio shows a "more" sprite), 4 skip |
| `0xCD` | `wide` | the 30-column layout (the studio sets it while making is locked) |
| `0xD0` | `sound` | |

The window opens and closes 4 columns a frame (`OpenMessageWindow`
`0x02043AA0`, `CloseMessageWindow` `0x02043AD0`); `SetMessageWindowText`
(`0x02043AE4`) gives it a text, which `UpdateMessageWindow` types. A newline
moves the pen 13 px down (`MessageWindowNewLine`); nothing is drawn below
pen y 20 (two lines). `ClearMessageWindow` clears it.

## The keyboard (`CKeyboard`)

The text entry screen for names and titles (`Keyboard`, 0xB64C bytes). Scenes
embed it: the shop's name keyboard, the company's brand keyboard, the
Factory's name and brand, the MakerMatic's name entry, the maker homes'
titles, the job editor's title, the ship screen's description, the object
screen's object names (ov017) and ov005.

Use from a scene:

1. `ResetKeyboardResult(kb)`: unlock, clear `confirmed` and `cancelled`.
2. `LoadKeyboard(kb, characterOffset, length, x, y)` (for example 880, 9 or
   12, 104, 52) or, for a keyboard already loaded, `SetKeyboardPage(kb,
   page)`.
3. Set `allowBlank` (0xB626) and `alternateKeys` (0xB62C).
4. `ShowKeyboardRandomButton(kb, visible)`.
5. `SetKeyboardText(kb, text)` or `SetKeyboardOriginalText`: the starting text.
6. Store `onConfirm`, `onCancel`, `onChange` (table entries with the
   adjustment lowered by 0x70) and `randomText` (`PickRandomGameTitle`,
   `30`, `54`, `55` or `PickRandomComicTitle` (bank 31): 12 cells of a random
   entry 0-99 of that bank).
7. Show the keyboard (`SetControlVisibility`).
8. In `onConfirm`: `GetKeyboardResult(kb, out, allowLong)`.

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x0000` | `list` | the base; children attached to it; flags bit 7 set by OK and cancel; `list.done` (0xB4) is the close callback |
| `0x00D8` | `sprites` | |
| `0x00E8` / `0x0110` | `keyFace`, `keyFacePressed` | the key backgrounds `DrawKeyboardGlyph` copies |
| `0x0138` | `cellImages[36]` | |
| `0x06E0` | `keys[65]` | 13 per row, 16 px apart from (44, 84) or (76, 108); handler 6 |
| `0x6450` | `pageTabs[3]` | handler 3 |
| `0x68A0` | `sprites68A0[10]` | only built and destroyed |
| `0x7700` | `backspaceButton` | handler 2 |
| `0x7870` | `cells[36]` | handler 1 |
| `0xAC30` / `0xADA0` / `0xAF10` | `okButton`, `cancelButton`, `randomButton` | at (234, 181), (22, 181), (128, 181); handlers 5, 4, 0 |
| `0xB080` | `cursor` | at x + cursorIndex * 16 |
| `0xB4D0` | `layout` | 0 full, 1 numbers (enum `KeyboardLayout`) |
| `0xB4D4` | `page` | clamped to 3; message 26 + page |
| `0xB4D8` / `0xB4DC` | `length`, `cursorIndex` | length clamped to 36 |
| `0xB4E0` / `0xB54C` / `0xB5B8` | `text`, `original`, `result` | [36][3] UTF-8 cells |
| `0xB624`-`0xB626` | `confirmed`, `cancelled`, `allowBlank` | |
| `0xB628` / `0xB62A` | `okAnimation`, `cancelAnimation` | 0 / 2 at construction; pressed = + 1 |
| `0xB62C` | `alternateKeys` | `GetKeyboardKeyString`: pages 0 and 1 use messages 29 and 30 |
| `0xB630` / `0xB638` / `0xB640` | `onConfirm`, `onCancel`, `onChange` | run on `list.receiver` |
| `0xB648` | `randomText` | `void (*)(unsigned char *)` |

Handlers (`gKeyboardHandlers`, `0x020C1B1C`, enum `KeyboardHandler`): 0
random (`PressKeyboardRandom`), 1 cell (`PressKeyboardCell`), 2 backspace
(`PressKeyboardBackspace`), 3 page tab (`PressKeyboardPageTab`), 4 cancel
(`PressKeyboardCancel`), 5 OK (`PressKeyboardOk`), 6 key press
(`PressKeyboardKey`, not matched), 7 key release (`ReleaseKeyboardKey`). Sounds:
cancel 6, OK and random 7, backspace 20, page 21, cell 22.

OK rules (`UpdateKeyboardOkButton`): in the full layout a blank text is
refused (restored or randomised, then `onChange`) unless `allowBlank`; the
OK button is enabled when `allowBlank` is set, the text is not blank
(`IsKeyboardTextBlank`), the starting text is not empty
(`IsKeyboardOriginalBlank`) or the random button is shown. In the numbers
layout it is enabled only when every cell is filled (`IsKeyboardTextFull`).
On accept, the full layout strips leading and trailing blank cells from
`result`.

## The shelf (`CShelf`)

The shelf of saved creations of one kind (`Shelf`, 0x99E4 bytes). The shop
embeds one per booth and ov005 uses it too: they call `ConstructShelf`,
`LoadShelf` (`0x0203D88C`) and `SetUpShelf` (`0x0203F134`, which copies the
save record and stores the source and the selection).

- Layout (`LayoutShelf`): pages of 3 x 6 slots on a strip 216 px per page.
  Slot s of page p is at (p * 216 + 48 + (s % 6) * 32, 81 + (s / 6) * 34)
  (`GetShelfSlotX`, `GetShelfSlotY`).
- The extra slot: slot `pageCount * 18` at (32, 34), off the strip;
  `GetShelfSlotEntry` reads it as entry 90. `SaveShelf` hides its item
  and resets the work buffer, so it is *probably* the item "on the hand"
  that the shop asks about.
- Dragging an item onto another slot swaps the two (`SwapGroupSlots`) in
  `record` (0x99E0), a heap copy of the save record; `WriteShelfRecord`
  copies it back and sets `SaveManager.dirty`.
- Pressing an item (`PressShelfItem`) selects it and loads the creation into
  `workBuffers[0]` (`StartShelfLoad`: `StartCreationLoadFrom(kind,
  source, selected, record)`; `WaitShelfLoad`).
- Page keys: the strip's step (`UpdateShelfStrip`) reads `gKeyInput` word 8
  (*probably* the keys with repeat): Right or A turn to the next page, Left
  or Y to the previous one.

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x0000` | `list` | `list.sound` plays select 14, hover 0xEA, drop 0xEB |
| `0x00D8`-`0x00E0` | `palette`, `characters`, `firstTile` | `LoadShelf` |
| `0x00E8` | `media[91]` | `ShelfMedia`; id = slot |
| `0x8524` / `0x8694` | `slotCursor`, `originMark` | animations 141, 142 |
| `0x8804` | `strip` | the items' list, scrolled to -page * 216 |
| `0x88DC` / `0x89B4` | `buttonList`, `buttons[8]` | 0-4 page tabs, 5 tab marker, 6 previous, 7 next (enum `ShelfButton`; layouts `gShelfButtonLayouts`) |
| `0x9534` | `sprite9534` | animation 147, order 255; `SwingShelfExtraSlot`, `MoveShelfSprite9534ToTouch` |
| `0x96A4` | `extraSlotButton` | at (32, 34) |
| `0x9984` | `kind` | |
| `0x9988` | `source` | 1 = built-in rows |
| `0x998C` / `0x9990` | `page`, `selected` | selected -1 at construction |
| `0x9994` | `hoverSlot` | `FindShelfSlotAt` while dragging |
| `0x9998` | `pageCount` | |
| `0x999E` / `0x999F` | `extraSlotEnabled`, `dragEnabled` | |
| `0x99A8` / `0x99AC` / `0x99B0` | `dragFrames`, `hoverTimer`, `hoverButton` | the page turns after 30 frames over a page button |
| `0x99B4` | `showSlotMark` | |
| `0x99B8` | `sound` | a sound handle: 0xE9 on grab |
| `0x99C0`-`0x99D8` | `onLoadStart`, `onPageChange`, `onLoaded`, `onDrop` | called on `list.receiver` |
| `0x99E0` | `record` | heap copy of the `SaveRecord` |

`ShelfMedia` (`CShelf::CMedia`, 0x174) is a `MenuSprite` with `color` 0x170
and `accentColor` 0x171 (header bytes `0xA8` colour and `0xA9` logo colour,
0-7), bit 4 of 0x172 `special` (shape >= 8) and bit 5
`unplayed` (cell 0x11A: a game in the shop not played yet). The marks drawn
over the package are bit 0 `owned`, bits 1-2 `lock` (`enum ShelfLock`, from
the import setting) and bit 3 `isNew`; `SetUpShelf` sets them. `SetShelfMediaLook` sets the cell to 9 + (logo style + shape *
8) * 2 + (color == accentColor) + kind * 128, or 0x119 for a special shape;
comics always use shape 0.

Handlers (`gShelfHandlers`, `0x020C1BF4`, enum `ShelfHandler`):

| Index | Handler |
| --- | --- |
| 0 | `UpdateShelfStrip` |
| 2, 4, 6, 13, 16 | `PressShelfPageTab` |
| 3 | `SwingShelfExtraSlot` |
| 5, 7, 15, 19 | `WaitShelfLoad` |
| 8 | `StartShelfLoad` |
| 9, 12 | `FollowShelfExtraSlot` (the step of the item in the extra slot) |
| 10, 18 / 25 | `ShowPreviousShelfPage` / `ShowNextShelfPage` |
| 11 | `WaitShelfLoadQuietly` |
| 14, 17, 27 | `RequestShelfLoad` (*probably* starts the load) |
| 20, 22 / 21, 23 | `SettleShelfItem` / `SettleShelfItemInExtraSlot` |
| 24 | `DragShelfItem` |
| 26 / 28, 29 / 30 | `PressShelfItem` / `HoldShelfItem` / `DropShelfItem` |

## The case (`CCase`)

The large view of a creation's package (game cartridge, record sleeve,
comic cover), drawn on one BG layer from its `CreationHeader`
(`CreationCase`). The shop's item panel and stage plate and the ship
screen's package are cases. Its size is unknown; the known fields reach
0x2BC.

- Constructors `ConstructCase` and `ConstructCaseBase` (identical code);
  destructors `DestructCase` (slot 0), `DestructCaseDeleting` (slot 1),
  `DestructCaseBase`. Virtual slot 19 is `LoadCase`, slot 20 `ReleaseCase`.
- `SetUpCase` sets the kind, the layer and the clip window, loads and
  places the case (`PlaceCase`, per-kind positions). `DrawCaseHeader` reads
  the colours, shape and logo style from the header and draws the case;
  `DrawRecordCase` draws a record's title and length.
- Two layouts (`view`): 0 the package (`LayoutCaseFront`), 1 a bar chart
  (`LayoutCaseBack`, `DrawBarChart`: 12 bars, values clamped to 150, 80 px
  tall: the sales of each week since the game was added, from
  `SaveRecord.weeklySales` or the header's `weeklySales` at `0xB0`).
- The date: with `dateSource` == 1 (`CASE_DATE_OBTAINED`) the day the item
  was obtained (`GetItemObtainedDay`: `SaveRecord.obtainedDay[kind][slot]`);
  otherwise the header's u16 at `0xAC` (`GetCaseDay`).
- `SlideCaseIn` / `SlideCaseOut` move the case: x from 255 to 0 or from its
  offset to 255 in 8 frames; the step `ScrollCase` keeps the BG layer on
  the control, done calls `onScroll` (`ScrollCaseAndNotify`). Nothing
  fades.

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x0D8` | `layer` | a `GRAPHICS_*` target; bit 5 (sub engine) enables `ScrollCase` |
| `0x0DC` | `palette` | |
| `0x0E8`-`0x160` | four canvas surfaces | `0x0E8` the title image (`DrawCaseTitleImage`) |
| `0x188` / `0x19C` | `tilemap`, `tilemap19C` | per kind (`LoadCaseTilemap`) |
| `0x1B0`-`0x1C0` | `clipWindow` and rectangle | 0 none, 1 window 0, 2 window 1 |
| `0x1C4` | `loaded` | |
| `0x1C6` | `view` | 0 package, 1 chart |
| `0x1C8` | `kind` | |
| `0x1CC` | `dateSource` | 2 at construction; 1 = date obtained |
| `0x1D0`-`0x1D3` | `color`, `accentColor`, `design`, `sticker` | header `0xA8` % 8, `0xA9` % 8, `0xA6` % 9, `0xA7` % 8; shape 8 sets all four to 8 |
| `0x1D4` | `text[0x4C]` | `DrawCaseText` |
| `0x220`-`0x2AC` | sprite pointers | title label `0x224` (`PlaceCaseAuthorLabel`), date sprites (`PlaceCaseDateSprite`), a record's length digits `0x288`, `sprites234[15]` (`PlacePackageNumberCharacter`) |
| `0x2B0` / `0x2B4` | `receiver`, `onScroll` | |

Callbacks: `gCaseCallbacks` (`0x020C1FF8`). `DrawOutlinedText` draws a
sprite label (NNS flags 0x412, optional one-pixel outline).

## The tutorial balloon (`CTutorialBalloon`)

`SceneBase.panel` (`0xEDC`, 0x1404 bytes, `TUTORIAL_BALLOON_OF(scene)`): two
speakers (`Teacher.NCGR`) and a speech balloon (`MBaseBalloon.NSCR`), driven
by the tutorial scripts. Control tree: list -> panel (0x1A8) -> left speaker
(0x280), right speaker (0x3F0), balloon list (0x560) -> body (0x638),
`nextIcon` (0x7A8), `sprite918`, pointer list (0xA88) -> two pointer sprites;
list -> group (0xE40) -> three sprites (`InitTutorialBalloonCanvases`).

- The body is drawn from `image` (0x100, 24 x 4 tiles), made from
  `blankImage` (0x0D8, the empty balloon) at the current width
  (`DrawBalloonAtWidth`: end tiles copied, or mirrored for the right
  speaker). The text is drawn directly on the body's tiles.
- Width: opening grows the balloon 2 tiles a frame to (text width + 51) / 8
  tiles, at most 24.
- Typing (`UpdateTutorialBalloon`): after `delay` and `wait`, one character
  every `speed` frames in the speaker's colour; a touch or A shows the rest
  of the line or ends a pause (sound 0x19). While a character waits the
  speaker's mouth moves with its blip sound.
- Speaker commands (`RunLeftSpeakerCommand`, `RunRightSpeakerCommand`): 0
  hide, 1 show, 2 slide in (x 96 or 160 to 128 in 8 frames), 3 slide out, 4
  and 5 frame pairs, 6 hop, 7 keyframes. Balloon commands:
  `RunBalloonCommand`. Moves: `MoveBalloonPanel`, `MoveBalloonControl`
  (the balloon list's y follows the panel's), ended by
  `EndBalloonControlMove` (every entry of `gBalloonCallbacks`).
- Flags (0x1400): 0 stopped, 1 open, 2 done, 3 scrolling (*probably*), 4
  paused, 5 skip. `entry` / `nextEntry`: tag 18 selects entry + 1.

## The mask (`CMask`)

A display-window shape (`MenuMask`): per scanline `(left << 8) | right` in
two buffers of 192 rows (0xD8, 0x258), flipped every frame of a transition.

- Shapes (0xCA, enum `MaskShape`): 0 rounded rectangle
  (`DrawMaskRoundedRect`, corners from `FX_Sqrt`), 1 circle, 2
  `DrawMaskDiamond` (unknown shape), 3 rectangle, 4 none.
- Mode (0xC9, enum `MaskMode`): 1 opening (from `scale` times the size to
  1), 2 closing (1 to `scale` times, then hidden).
- `StartMaskTransition` (`0x020463C0`): mode, duration, scale (-1: enough
  to cover the screen, max(128 / halfWidth, 96 / halfHeight) + 1, clamped
  1-8). `UpdateMask` runs it.
- During a transition `SetMaskBrightness` writes the effect words (2,
  0x3D, 0x3D) and a brightness from 0 to -8 to the mask's screen and clears
  its window's layer byte (*probably* darkens outside the window).
  `RestoreMaskDisplay` writes back the words saved at 0x3D8-0x3ED.
- Bits (0xC8): 0 main screen, 1 window 0 (else 1), 2 shape drawn.
  `GetScanlineWindowBounds` writes the shape's box into the screen's window
  rectangle and, with `rowTarget`, sets up a per-scanline transfer of the
  rows (*probably* HDMA into the window register); `SetMaskRowPair` writes
  two rows of the current buffer.

The speech windows of the studio, the company and the shop are masks (see
[Classes](#classes)).

## The event processor (`CEventProc`)

Runs tutorial scripts (`.TP` files; "Tut04Put.TP" is stored after its RTTI
name). `EventProc` is a widget list of about 0x30C bytes that screens embed
as their "script panel" (the main menu, the shop, the maker homes, the job
editor, the ship screen). `SetUpEventProcSprite` gives it its sprite;
`ResumeTutorialScript` starts it.

`UpdateScriptInterpreter` runs commands through `ExecuteScriptCommand`
(operations 1-0x4B, handlers `0x020474E0`-`0x0204CAC4`) until one sets
`waiting` (0xD5). Commands set `waiting` when they start a timed action and
clear it when it ends; a command returning 0 also ends the frame unless it
is operation 2. `delayFrames` (0xDA) delays the next command. The
interpreter state is `gTutorialScript` (`0x021CC990`; the current command at
`0x021CC998`: an operation, then 8 operands of 8 bytes). `EndTutorialScript`
unlocks the controls, frees the heap block and calls `done`.

Objects: `animation` 0x118 (a sprite), `balloon` 0x11C (`TutorialBalloon`),
`control120` 0x120 (a sprite the script moves), `mask` 0x124 (`MenuMask`),
`slots[5]` 0x128 (controls the script locked), a prompt sprite 0x150 at
(128, 108), four callbacks 0x2E0-0x2F8, sound 0x300, heap block 0x308.
The base list's members end at 0xD5, so the processor's own bytes 0xD5 and
0xD6 sit in the base's tail padding (`EventProc` uses a union).

Commands of this range: 1 play the animation (`ScriptCmdFade`), 2
wait for touch or A, release, the animation or frames (`ScriptCmdWait`), 4
move the balloon panel (`ScriptCmdMoveBalloonPanel`), 6 show balloon parts
or point at `control120` (`ScriptCmdShowBalloonParts`), 8 move `control120`
(`ScriptCmdMoveHand`), 9 open or close the mask and tell the scene
(`ScriptCmdMask`: ov018's `LoadUpperScoreBackground` /
`OpenScriptTextWindow`, or a byte at `0x22458` of another scene class).

The tutorial files and `StartTutorial` are described in
[microgame_engine.md](microgame_engine.md#tutorials).

## Display globals

`gScreens` (scene.h) holds the display settings of both screens. The mask
and several screens write fields that `ScreenSettings` does not name yet;
`MenuDisplayWindows` (`gMenuDisplayWindows`) is a flat 0x268-byte view of
them:

| Offset (main / sub) | Field | Evidence |
| --- | --- | --- |
| `0x0D4` / `0x1FC` | window 0 and 1 rectangles {left, top, right, bottom} | the mask; the ship screen's page window; the case's clip |
| `0x0F8`, `0x100` / `0x220`, `0x228` | window 0 and 1 layer bytes | cleared by `SetMaskBrightness` |
| `0x110` / `0x238` | effect on | |
| `0x114` / `0x23C` | window enable (bit 0 window 0, bit 1 window 1) | |
| `0x118`-`0x120` / `0x240` | effect words (2, 0x3D, 0x3D while a mask darkens) | ov000 and ov011 write the mode and two layer masks here |
| `0x124`, `0x128` | blend weights 0-16 adding up to 16 | ov011, the music editor |
| `0x12C` / `0x254` | brightness (0 to -8) | `SetBothScreensBrightness` (ov000) |
| `0x258`-`0x264` | a row transfer each frame (source, target, mode 2) | *probably* HDMA |

The brightness words lie 4 bytes into the next 0x128-byte record, so the
records of `ScreenSettings` *probably* do not start at `gScreens` (open
question). Other words seen: `0x64` / `0x6C` BG priorities (ov011),
`0x94`-`0xA0` a BG affine matrix and `0xA4` / `0xA8` its centre (the shop
zoom, the ship zoom), `0x34` set to 1 by the shelf's layout code.

## Other functions of this range

- `DrawPatternThumbnail` (`0x02039A64`): a 16 x 16 thumbnail of a song
  pattern: one column per 4 steps, a mark per melodic track in the
  colours of `DrawPatternThumbnail_data_020b7ef8`, drums in row 13. Used by ov008, ov013 and the
  music editor's arrangement bars.
- `DrawRemappedSpriteText` (`0x02039BD8`): centred text into a sprite's 32 x
  4 OBJ characters, with an optional colour remap through `DrawRemappedSpriteText_data_020b7f0c`.
- `IncrementCounter` (`0x02039D4C`): counts a frame of editing in
  `IncrementCounter_bss_021a59d4[kind]` = `SaveRecord.editTime[kind]` (`SAVE_KIND_*`), but not
  while `gEditLock` is set or the screen was not touched for three minutes.

## Matching notes

Shapes the matched sources keep because the plain form compiles to
different code:

- **Arrays of sprites.** `keyboard->cells[i].image` folds the 0xC8 into the
  array base; some functions need the array addressed from the object start
  (`ClearKeyboardCells`, `UpdateKeyboardPageTabs`). The same holds in many
  overlays: `MenuSprite *s = scene->homeSprites; s[i].motion` matches where
  `scene->homeSprites[i].motion` does not, and some sources compute
  `(u8 *)&array[i] + 0xC8`.
- **Bit fields.** The visible and held bits must be tested through
  `MENU_CONTROL_BITS` / `MENU_HELD_BITS` where the retail code does; a mask
  test compiles differently, and so does a local pointer to the bits.
- **Base conversions.** A `static_cast` from a scene to its control base
  compiles a null check; `&scene->control` does not. Each source uses the
  form the retail code has.
- **Callback copies.** Copying a table entry by byte offset or as a
  `MemberCallbackRecord` with the adjustment lowered by
  `SCENE_CALLBACK_ADJUST` both match; a `static_cast` between member
  pointers of a class with the control as its second base does too.
- **gScreens.** Some sources compile differently when `gScreens` has the
  `ScreenSettings` type (or is reached through a cast); those keep their
  own declaration (`ScriptCmdMask`, the shop's `StartBoothSlide`).
- **Byte operands.** The script commands take operands as `command + 4 + 8
  * i` from the command's address in a register; `&command->operands[i]`
  compiles differently. `GetScanlineWindowBounds` reads rows through a byte
  offset from the mask.
- **Signed bytes.** `MusicPattern.extra` is signed; reading `extra[1]` needs
  an unsigned load. A test of a `(u8)` cast of a song byte still compiles
  to a signed load; the sources read such bytes through an unsigned
  pointer.
- **Run-time division.** Digit code keeps `_s32_div_f` and reads the
  remainder from the 64-bit result; `%` is inlined.
- **Prototypes.** Several scene constructors need the constructors they
  pass to `__cxa_vec_ctor` declared without prototypes (or
  returning int); with prototypes the address loads are scheduled
  differently.
- **Link names.** Classes named after addresses (`Object_0200ea20`, ...) are
  part of mangled link names and stay.

## Open questions

- The prompt sprite's 23 states (`UpdateSavingWindow`).
- `sprites68A0[10]` of the keyboard (no user in matched code; the
  unmatched key press handler `PressKeyboardKey` may use them); which
  characters the keyboard pages (messages 26-31) hold.
- `data_021a2b3c` byte 5 bit 2.
- The shelf's extra slot; the `MenuSprite` callbacks 0x8C, 0x94, 0x9C;
  `RequestShelfLoad`.
- The case's chart layout, its sprites, and the size of `CCase`.
- The balloon's group (0xE40) and `sprite918`.
- Mask shape 2, the exact meaning of the effect words, and byte 0x40 bit 0
  of the mask (gates its update).
- `EventProc` fields 0xD6, 0xD8, 0xDC, 0xE0, 0x110, 0x114, the slots'
  bytes, and the four callbacks at 0x2E0.
- The scene classes with typeinfo `020C2810`, `020C27C8` and `020C2840`.
- Whether `MenuSprite` `0x10` / `0x12` are a grab point or the screen
  position; the motion object is *probably* 0x28 bytes (its keyframes are at
  `motion + 0x20` and their count at `+0x24`).
