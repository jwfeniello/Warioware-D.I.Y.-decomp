# Microgame editor scene (ov019)

ov019 is the microgame editor: objects and their art, animation frames,
rules (conditions and actions), win conditions, the preview player and the
lessons. All of it is one scene object, about 0x5FEE0 bytes, built by
`ConstructMicrogameEditorScene` (`021de4e0`). That constructor
gives the whole layout: it constructs every panel, control array and sprite
in order, and the two destructors (`021df03c`, `021df938`) destroy them in
reverse.

- [include/wwdiy/microgame_editor.h](../include/wwdiy/microgame_editor.h):
  the scene struct `MicrogameEditor`, its control types, the state enum and
  the editor constants. Every named field has a compile-time offset check
  (`MICROGAME_EDITOR_FIELD`); the gaps are pads named after their start
  offset. Plain C, for C and C++ sources.
- [include/wwdiy/rule_editor.h](../include/wwdiy/rule_editor.h): byte-offset
  accessors for the two C++ sources that address the scene through a byte
  pointer (`MoveEditorRuleEarlier`/`Later`), with the state names.
- [include/wwdiy/microgame.h](../include/wwdiy/microgame.h): the saved game
  data the editor edits in place (`SavedRule`, `SavedRules`, `GAME_RULES`,
  `GAME_LOCKED`, ...) and the engine (`MicrogameRuntime`) the preview runs.
- [include/wwdiy/microgame_play.h](../include/wwdiy/microgame_play.h): the
  display globals (`gScreens` = `data_020c94f4`, `gBgLayers`).

Members the constructor builds whose role is not known yet keep a name made
from their offset (`panelF370`, `controls2AC8`). Rename them in the header
and in every source that uses them once the code shows what they are.

## Control types

The scene is made of four kinds of object. They share a prefix, so the same
offsets mean the same thing in all of them.

- `EditorPanel` (0xD8 bytes, `ConstructDisplayContainerB`): heads a group of
  controls. Each panel in the scene is followed by its control array.
- `EditorControl` (0x170 bytes, `ConstructWidgetList_02011758`): buttons,
  labels and cursors, with a sprite image from `+0xC8`.
- `EditorWidget` (0xC8 bytes): the three widgets the scene base constructor
  (`ConstructSceneBaseControls`) builds at 0xC84, 0xD4C and 0xE14. Only
  `inputFlags` is used.
- `EditorSprite` (0x118 bytes, `ConstructDisplaySprite`): object and art previews.

| Offset | Field | Evidence |
| --- | --- | --- |
| `+0x0C` | `time` (panels and sprites; 20.12) | The panel steps wait for it (see `panelF370`); the scene control's integer time sets the dash phase of `DrawEditorRegionPreviewBox`; a motion preview restarts after 60 ticks |
| `+0x14` / `+0x16` | `x`, `y` (s16), relative to the parent | `GetDisplayObjectX` returns x + originX |
| `+0x1A` / `+0x1C` | `halfWidth`, `halfHeight` (s16), probably half the control's size | `ResetEditorStageControls` sets areaControl's to (128, 96), half the screen; graphics_editor.h has the same fields |
| `+0x1E` | `touchIndex` (u8): the touch-history entry of the touch on the control | `GetTouchHistoryEntry(&gTouchInput, touchIndex)` (`SetEditorPlaybackSpeed`, `DragEditorTimelineCursor`) |
| `+0x20` | `flags`: bit 3 `CONTROL_VISIBLE` (`SetControlVisibility`), bit 7 `CONTROL_BUSY` | On the scene control `CONTROL_BUSY` marks a running panel transition; on a button it marks one that cannot be used |
| `+0x21` | `touchState`: bit 6 `CONTROL_HELD`, probably held by the stylus | Release and scroll handlers return early when it is clear; `SetControlVisibility` clears bits 4-6 when hiding |
| `+0x24` | `animation`, the motion record (8 bytes) | `UpdateAnimationTimer` and `StartWidgetMotion(Default)` take its address; the key frames of the previewPanel slides go here |
| `+0x2C` | `inputFlags`: bit 0 `CONTROL_ENABLED`, probably "accepts touches" | `SetAnimationActive` writes it; set for every list control by `InvalidateEditorListItems` |
| `+0x38` / `+0x3A` | `originX`, `originY`: the parent's absolute position | `GetDisplayObjectX/Y`, the scroll functions |
| `+0x40` | `flags40` (panels), bit 0 of unknown meaning | Cleared on panel22F28 when a panel closes (`BeginEditorPanelCloseTransition`), set when state 2 is restored (`RestoreEditorModeControls`) |
| `+0x50`-`+0x56` | `left50`, `top52`, `left54`, `top56` (controls, s16), probably the touch area | `left50 + left54` is where a slider's track starts (`DragEditorTimelineCursor`), `top52 + top56` the top of a scroll bar |
| `+0x58` | `receiver` (sprites): the object the callbacks run on | `InitStageDisplaySprites` sets the scene's control at 0x38 on the `stageDisplay` sprites |
| `+0x5C` | `onUpdate`, a callback probably run every frame while set | The panel steps reset `time` and store the next step here; cleared with `gNoCallback` when a panel closes; graphics_editor.h calls it `updateCallback` |
| `+0x6C` | `onPress` (sprites), probably the press handler | Callback 172 on every `stageDisplay` sprite |
| `+0x74` | `callback74`, another callback slot | `PositionEditorControl` sets callback 79; `LoadEditorObjectPosition` clears positionSprite's |
| `+0xB4` | `onFinish`, probably run when the motion ends | Set before every slide (`PositionEditorPanel_*`, `AnimateEditorPanel`) |
| `+0xBC` | `id` (u8): the number of a list or option button | The touch handlers copy it into `item`, `pickedOption`, `pickedValue`, `angle`, `chosenSpeed` |
| `+0xC8` | `image`, the control's sprite (to 0x164) | `GetSpriteTileNumber(&image) << 7` is the VRAM byte offset of its tiles |
| `+0xDE` | `drawOrder` (u8), probably the draw order | `RefreshEditorObjectOrder` sets each object's place in `objectOrder` + 1 |
| `+0xF4` | `imageF4` (int) | 1 on `controls6488[3]` while the preview plays; set on `control118C8`/`control11B10` when the rule text is shown |
| `+0x164` | `attr164` (u16), probably OAM attribute 2: bits 12-15 the palette, 10-11 the priority | `UpdateObjectSelectorButtons`: palette 0 can be picked, 1 selected, 2 the others. `PositionObjectSpriteOverlays`: priority 0 or 2 |
| `+0x16C` | `vramTarget` (s16), probably the VRAM target of the tiles (`GRAPHICS_*`) | `DrawObjectLabelText` passes it to `QueueCanvasToVram` |

`EditorSprite` adds the animation record that `HasObjectAnimationPlayedOnce`
(`02033198`) reads, at `+0xC8`-`+0xF8`: `game`, `object` (`+0xE0`), `art`
(`+0xE4`), `frame` (`+0xE8`), `started` (`+0xEC`, probably "playing"),
`playback` (`+0xF0`, probably the art's playback mode, from `option`),
`speedOverride` (`+0xF4`, -1 for the art's own speed) and `elapsed`
(`+0xF8`, 20.12). It reports whether the art has played once: elapsed >=
frame count x frame time of the speed. Further: `layer` (`+0xD4`, s16,
probably the draw layer: 3 or 2 by `IsObjectInFrontOf`), `wordDC` (1 on the
stage sprites), `switchOn` (`+0x101`, probably the switch state shown with
the object), `switchMarker` (`+0x104`) and `centreMarker` (`+0x108`), two
controls `PositionObjectSpriteOverlays` places at the object's top-right
corner and centre, and `size` (`+0x114`), the object's size n ((n + 1) x 16
pixels). `GetObjectSize` (`02030fec`) is that size, not an icon
animation.

## The scene layout

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x10` | `sceneManager` | `RequestSceneMode(sceneManager, 6)`, `SetSceneDirtyFlag` |
| `0x38` | `control`, the scene's own control (second vtable `0220c164`) | `control.flags` gets `CONTROL_BUSY` while a panel transition runs and loses it when the view is restored (`RestoreEditorModeControls`). `control.onFinish` (0xEC) is the next step. |
| `0xC84`, `0xD4C`, `0xE14` | `sceneControlC84`, `sceneWidgetD4C`, `sceneWidgetE14` (`EditorWidget`) | Built by the scene base constructor. `sceneControlC84` is passed to `SetAnimationActive` in many places; `UpdateRegionPopupButtons` tests its bit 0 |
| `0x24C0` | `idleTimer` | `ResetEditorIdleTimer`. The scene base ends at 0x24C8. |
| `0x24C8` | `words24C8[8]`, cleared by the constructor | The destructor frees `[0]`-`[3]` (`FreeHeapLocked`) when set |
| `0x24E8` | `palettes[2]` | `ConstructPalette`; destroyed by `ConstructResource` (proposed `DestructPalette`) |
| `0x2500` | `images[6]`: `CanvasSurface` objects kept as bytes (`EDITOR_IMAGE(editor, i)`) | `[2]` an icon sheet (`EDITOR_ICON_BYTES` = 0x280 per icon); `[4]`/`[5]` filled from rows of `[3]` and sent to VRAM (`LoadEditorPanelTiles_Surface25A0/25C8`); `[5]` is cleared when the example page opens |
| `0x25F0` | `objectImages[15]` | One label canvas per object (`DrawObjectLabelText`) |
| `0x2848` | `images2848[4]` | `[0]`, `[1]` released every frame; messages are drawn on `[0]`, the example caption on `[1]`; `[2]` is copied into objectInfoControls[10]'s tiles (`RefreshEditorFrameButtons`); `[3]` holds 16 frames shown on `artButtons[16]` while paused |
| `0x28E8` | `tilemaps[12]`, 0x14 bytes each | `[2]` copied to the sub screen, `[4]` and `[8]` loaded on the main screen, prompts on `[9]`-`[11]`, `[6]`/`[7]` the tiles under option and row buttons |
| `0x29D8` | `soundEffects` | `PlaySoundEffect(soundEffects, 0xD9)` for a press, `0xDA` a release, `0xDF` when a panel closes |
| `0x29E0`, `0x29E8` | `sound29E0`, `sound29E8` (sound handles) | `sound29E0` is stopped whenever a panel closes or a prompt opens and plays the scroll and drag sounds; `sound29E8` is probably the editor music (volume `musicVolume`) |
| `0x2AC8` | `controls2AC8[30]`, probably the toolbar | See [the toolbar](#the-toolbar) |
| `0x56C0` | `controls56C0[9]` | `[1]` the play button, `[4]`-`[6]` the speed marks, `[7]` the speed slider's knob, `[8]` shown while playing |
| `0x6488` | `controls6488[7]` | `[6]` the result marker (animation = `lost`); `[3]` the time marker (originX = ticks played x 12/15, x 6/15 in a long game), `[3].imageF4` 1 while playing |
| `0x6E98` | `topBar`, `topBarButtons[6]` | Slides to y 0 / y -32 (`SlideEditorTopBarIn` / `SlideEditorTopBarOut`) |
| `0x7BC8` | `firstTabPanel` | Visible only while `tab` is 0 |
| `0x7CA0` | `widget7CA0` (0xC8 bytes) | Byte `+0x20` bit 7 set while the preview plays; destroyed through `+0x24` and a sound handle at `+0xC0` |
| `0x7D68` | `control7D68` | Moved onto `chosenObject`'s stage sprite with its icon (`UpdateChosenObjectMarker`) |
| `0x7ED8`, `0x9468` | `controls7ED8[15]`, `controls9468[15]`, one per object | Each stage sprite's `centreMarker` and `switchMarker`; `controls9468[i]` shown while `switchGuide` is on, `controls7ED8[i]` while paused or `controls9468[i]` is shown |
| `0xA9F8` | `objectPanel`, `objectButtons[32]` | `[1 + object]` the objects (id object + 1), `[16]` the cursor, `[17 + object]` shown while the object's rule 0 is used |
| `0xD8D0` | `objectInfoPanel`, `objectInfoControls[12]` | `[2]` the art name, `[4]` the name of `chosenObject`, `[5 + art]` the arts with their icons, `[9]` the art marker, `[10]` the fade bar of the art cycle. Slid to (256, toolbar offset) when an object choice closes |
| `0xEAE8` | `artPreview` | `SetDisplaySpriteFrame` |
| `0xEC00` | `previewPanel` (was `panelEC00`) | See [the preview panel](#the-preview-panel) |
| `0xECD8` | `panelECD8` | Slid from y -192 to 0 when a panel closes (`AnimateEditorControl`), hidden when the view is restored |
| `0xEDB0` | `controlsEDB0[4]` | `[1]` the kind icon of the item being edited, `[0]` a move action's mode icon; placed from `data_02208d3c` |
| `0xF370` | `panelF370`, `controlF448`, `spriteF5B8`, `spriteF6D0` | The rule preview page; `spriteF5B8` is the motion preview sprite at `previewX/Y` |
| `0xF7E8` | `panelF7E8`, `controlsF8C0[3]`, `spriteFD10` | The switch preview page: `[0]` the object's icon, `[2]` the switch (animation 0 on, 1 off); `spriteFD10` shows the object |
| `0xFE28` | `panelFE28`, `controlsFF00[11]`, `sprite10ED0` | The frame page: `[5]` a marker, `[6]`-`[9]` the frame buttons (animation 8 for frames the art lacks), `[10]` shows `artSpeed`; `sprite10ED0.frame` is the highlighted frame |
| `0x10FE8` | `examplePanel`, `exampleControls[5]` | The example page (`example`): its steps type the caption and hide the controls at the end tick |
| `0x117F0` | `panel117F0`, `control118C8`, `panel11A38`, `control11B10` | The rule text page: both panels' `originY` follow the row shown (`ShowRuleTextPage`). `ShowDescriptionBalloon` places the two controls (the second 192 pixels higher, probably on the other screen) |
| `0x11C80`, `0x12768` | `listPanelA`/`listControlsA[7]`, `listPanelB`/`listControlsB[22]` | The scrolling list: `listControlsB[9]`/`[15]` the scroll arrows (animation 0 while it can scroll, 2 when not), `[20]` lit while it moves |
| `0x147E0` | `rulePanel`, `ruleButtons[8]` | `[rule - 1]` per rule, `[6]` the cursor; also the win-condition groups |
| `0x15438` | `ruleItemPanel`, `ruleItemButtons[13]` | `[item]` the 12 items, `[12]` the cursor |
| `0x167C0` | `optionPanel`, `optionButtons[11]` | `[0]`-`[9]` options, `[10]` the cursor; the id touched becomes `pickedOption` |
| `0x17868` | `rowPanel`, `rowButtons[5]` | `[0]`-`[3]` rows, `[4]` the cursor; the id touched becomes `pickedValue` |
| `0x18070` | `artPanel`, `artSlotPreviews[4]`, `artButtons[33]` | `[art * 4 + frame]` frames, `[20 + art]` the art buttons, `[24 + art]` empty marks, `[28 + art]` the names, `[32]` the cursor |
| `0x1B518` | `artPlaybackPanel`, `artPlaybackButtons[10]` (was `panel1B518`, `controls1B5F0`) | `[0]`-`[2]` choose `option`, `[3 + speed]` `artSpeed` 0-4, `[8]`/`[9]` the cursors; with option 0 the speed buttons are busy and `[9]` is hidden |
| `0x1C450` | `timePanel`, `timeControls[5]`, `timeCounter`, `timeCounterControls[5]` (was `panel1C450`...) | Probably one time: `timeControls[4]` is the cursor at `areaLeft` |
| `0x1D460` | `timeRangePanel`, `timeRangeControls[6]`, `rangeStartCounter`, `rangeEndCounter` and their controls | Probably a time range: `[4]`/`[5]` the cursors at `areaLeft`/`areaRight`; `rangeEndCounter` takes touches only while the range is at least 7 (14 long) |
| `0x1EDE8` | `positionPanel`, `positionControls[3]` (was `panel1EDE8`, `controls1EEC0`) | `[0]` busy when the item is locked, `[1]` the reference object's size, `[2]` the object's size |
| `0x1F310` | `positionSprite` (was `sprite1F310`) | The selected object with `previewArt` at the area position + 32; its old x/y decide the drag sound 0x2F |
| `0x1F428` | `referenceSprite` (was `sprite1F428`, `dragCursor`) | The reference object of a relative position; layer 2 or 1 by `IsObjectInFrontOf`. Its visibility, inverted, is the `drawGraphic` argument of `ResetEditorStageControls` and `LoadEditorRegionTilemap_021f81ac` |
| `0x1F540` | `areaPanel`, `areaControl` (was `panel1F540`, `control1F618`) | `areaControl` covers the screen and is busy when the item is locked |
| `0x1F788` | `directionPanel`, `sprite1F860`, `directionButtons[11]` | Probably: the id touched becomes `angle`, `[10]` the cursor |
| `0x20948` | `speedPanel`, `speedButtons[6]` | Probably: the id touched becomes `chosenSpeed`, `[5]` the cursor; labels 0x1400cd-d1 |
| `0x212C0` | `confirmRowMarkers[2]`, `confirmPanel` (was `controls212C0`, `panel215A0`) | The set-up confirmation; the markers are placed by `originY` at the edited item's rows |
| `0x21678`, `0x22F28` | `panel21678`, `panel21750`, `controls21828[15]`, `control22DB8`, `panel22F28`, `controls23000[2]` and three arrays of 15 | Probably the object order view (state 2): `controls23000[1]` its cursor (`PositionObjectSelectionCursor`) |
| `0x27390` | `confettiPanel`, `confetti[40]` | Unknown |
| `0x2ADE8` | `textWidget`, `listControl`, `control2B2B4`, `promptSprite` | `ConstructSceneTextWidget`, `ConstructListControl`, `InitPromptSprite` |
| `0x2B730` | `state` (`EditorStateMachine`) | See [states](#the-state-machine) |
| `0x2B744` | `tab`, 0 or 1 | `SelectEditorStageTab`, `SelectEditorObjectsTab` |
| `0x2B748` | `playbackSpeed`, 0-2, starts at 1 | Index into `022089c4` |
| `0x2B74C` | `switchGuide`, probably "show the switch markers" | `ToggleSwitchGuide`, `RebuildEditorObjectDrawList` |
| `0x2B74D` | `objectOrder[15]` | Written into the game's object order (`ApplyEditorObjectOrder`) |
| `0x2B75C` | `example`, -1 for none | Set from the picked option in states 31, 37, 49 by `StartEditorExample`, which also scripts the animation; caption message 0x150032 + example |
| `0x2B760` | `musicVolume`, 0-0x7F in steps of 4 | Faded to 0, 63 (states 60, 61) or 127 by `UpdateMicrogameEditorFrame` |
| `0x2B764` | `pad2B764`: `runtime.won`, stored when a preview ends | |
| `0x2B765` | `cursorShown` | `InitLessonCursorShown` sets it from the lesson table `data_02208a1c`; when 0 `stageDisplay.cursorX/Y` are -1 |
| `0x2B768` / `0x2B76C` | `object` (-1 for none) / `rule` (or the win-condition group) | |
| `0x2B770` | `editingRule` (`SavedRule`) | The copy being edited; `StoreEditingRule` writes it back |
| `0x2B7E8` / `0x2B7EC` | `conditionIndex` / `actionIndex` | `conditionIndex` also indexes `editingWinGroup` |
| `0x2B7F0`-`0x2B7F3` | `newRule`, `newItem`, `actionChanged`, `editingCondition` (u8) | Set by `OpenEditorModePanel`; read with `ldrb` |
| `0x2B7F4` | `previewArt`, starts at 4 | The art the motion preview draws the object with |
| `0x2B7F8` | `option`, starts at 2 | Rule 0 action 0 bits 20-27, probably the art's playback mode; 0 probably an art that does not animate |
| `0x2B7FC` | `artSpeed`, starts at 2 | Byte 0x15 of the art entry, the frame-time index; rule 0 action 0 bits 28-35 |
| `0x2B800` | `savedArea[4]`, starts as (96, 64, 96, 64) | Probably left, top, right, bottom; restored by the confirmation |
| `0x2B808` | `item` (0-5 conditions, 6-11 actions) | |
| `0x2B80C` / `0x2B810` | `pickedOption` / `pickedValue` | The ids of the option and row buttons |
| `0x2B814` / `0x2B818` | `chosenObject` (-1 for none) / `chosenArt` | The object and art picked for an argument, or the object picked on the stage |
| `0x2B81C` | `angle` | A direction 0-7 in state 39, a 16-bit angle in states 40 and 55 |
| `0x2B820` | `chosenSpeed` (probably) | Written to action bits 32, 55 and 62; state 52 copies it into the previewed `MicrogameObject.speed` |
| `0x2B828` | `pad2B828` | Counted to 120 by `NudgeEditorObjectPositionWithDpad` |
| `0x2B82C` | `motionPreview` (u8) | A motion preview is placed |
| `0x2B82E` | `areaLeft`, `areaTop`, `areaRight`, `areaBottom` (s16) | The area of a motion preview; also the position moved with the keys or dragged, the time on the timeline and the two ends of a time range |
| `0x2B836` | `areaMoveStart[4]` | The area when a move of it began |
| `0x2B83E` | `areaMoving` (u8) | Set while the area is being moved |
| `0x2B840` / `0x2B844` | `previewX` / `previewY`, 20.12 | Position of `spriteF5B8` |
| `0x2B848` | `editingWinGroup` (`SavedWinConditionGroup`) | |
| `0x2B850`-`0x2B874` | the list scroll | See below |
| `0x2B878`, `0x2B8F8` | `canvas2B878`, `canvas2B8F8` | `DrawEditorRegionPreviewBox` copies the first into the second and draws the area on it |
| `0x2B978` | `tileGraphics[3]` | `DrawTileGraphicToLayers`; `[0]` drawn while `referenceSprite` is hidden |
| `0x2B99C` | `runtime` (`MicrogameRuntime`) | The preview; the lesson checks run it to its end |
| `0x5DB80` / `0x5ED08` | `stageDisplay` / `ruleDisplay` (`EditorDisplay`) | `runtime.display` points at one or the other; 15 sprites at +0x18, a cursor at +0x1180 |
| `0x5FE90` | `textBuffer` | `InitTextStringBuffer` |

### The list scroll

All in tile rows of 8 pixels. `GetEditorMaxScroll` returns the largest
scroll, `listRows - (listRowOffset + listVisibleRows)`.

| Offset | Field | Meaning |
| --- | --- | --- |
| `0x2B850` | `savedListScroll` | Set from `listScroll` when a rule-item list closes; copied back into `listScrollTarget` |
| `0x2B854` | `pad2B854` | Flipped by every slide of previewPanel (`AnimateEditorPanel`, `ResetEditorPanel`, `SlidePreviewPanelToMiddle/Long`); nonzero makes a panel's close button use the return transition |
| `0x2B858` | `listScroll` | Row shown |
| `0x2B85C` | `listScrollTarget` | Row asked for |
| `0x2B860` | `listRows` | Total rows |
| `0x2B864` / `0x2B868` | `listRowOffset` / `listVisibleRows` | Tiles are loaded from `listScroll + listRowOffset` |
| `0x2B86C` / `0x2B870` | `scrollDragStart` / `scrollTrackLength` | Dragging the bar sets target = start + maxScroll x (touch y - bar top) / length |
| `0x2B874` | `scrollLightTimer` | Frames `listControlsB[20]` stays lit |

### The preview panel

`previewPanel` (0xEC00) is a window that shows one page at a time during a
set-up, probably on the top screen. The `ActivateEditorPanel` functions
hide the objects of `ruleDisplay`, show one page and give `previewPanel`
that page's `onUpdate` step:

| Function | Page | onUpdate |
| --- | --- | --- |
| `ShowRulePreviewPage` | `panelF370`, the rule preview (`LoadEditorComparisonPreview`) | callback 86 |
| `ShowSwitchPreviewPage` | `panelF7E8`, the switch preview (`StartEditorSwitchPreview`; states 24, 56, 67) | 83 |
| `ShowFramePreviewPage` | `panelFE28`, the frame buttons | 33 |
| `ShowExamplePage` | `examplePanel`, the example of the picked option | 32 |
| `ShowRuleTextPage` / `ShowWinGroupTextPage` | `panel117F0`, the rule or win-condition text, scrolled so the edited item is in view (three rows an item) | 92 / 171 |
| `ShowSetupStagePreview` | no page: the stage objects; in the area set-ups (9, 45, 51, 52) the motion preview | 90 or 88 |
| `ShowEditorItemList` | none; `021f2d64` probably draws the object's rule text first (y 56) | 94 |

The four `PositionEditorPanel` functions slide it to y 0, 56, 147 or 192
(off the bottom edge) and set its `onFinish`; `AnimateEditorPanel`,
`ResetEditorPanel` and `SlidePreviewPanelToMiddle/Long` set their own
key frames (all at x -12). `panelF370` and `panelF7E8` are also timers: their
`onUpdate` steps (`AdvanceEditorRotationPreview`, `ToggleEditorObjectPreview`
and the functions around them) wait for `time` to reach a number of ticks,
reset it and set the next step.

## The toolbar

`controls2AC8[30]` is probably the toolbar. Indexes seen:

| Index | Use |
| --- | --- |
| `[0]`, `[1]`, `[4]`, `[5]`, `[13]`, `[23]`-`[25]` | The object view (state 0). `[4]` needs one object and `[5]` two (`ToggleTrialPlay`) |
| `[2]` | Enabled in the rule list and the win-condition groups |
| `[3]` | Reset to x 0x20, animation 0 when a view is restored; changes with the view (`HandleEditorInputModeButton`) |
| `[6]` / `[7]` | Active when the rule or item may be edited / when it is locked |
| `[8]` | On an empty slot, probably add |
| `[9]`-`[14]` | The popup arrows (`UpdatePopupSideArrows`) and the motion-preview area buttons (`UpdateRegionPopupButtons`); `[9]` and `[11]` take touches in the set-ups, `[9]` only once a motion preview is placed in an area set-up |
| `[15]`-`[18]` | The set-up confirmation; `[15]`-`[17]` raised by 21 pixels for a new rule or item; `[17]` reset when a set-up is cancelled |
| `[19]` | Probably remove (active when the picked object's rule may be edited) |
| `[20]` / `[21]` | Move the selected item or win condition earlier / later |
| `[22]` | When a used rule 1-4 is followed by an unused one: probably duplicate (`DuplicateSelectedRule`) |
| `[26]` / `[27]` | The two tab buttons |
| `[28]` / `[29]` | Take touches in state 2 |

`BeginEditorPanelCloseTransition` deactivates every one of them while a
panel closes; `RestoreEditorModeControls` turns on the ones of the view.

## The state machine

`state` is an `EditorStateMachine` (`ClearFiveWords`,
`AdvanceStepSequence` at `02001c50`): current, next (-1 for none),
frames, time and previous time. Code sets `state.next` and calls
`AdvanceStepSequence(&editor->state, 0)`, which switches at once.
`GetEditorModePanel` maps every state to its panel, `ActivateEditorPanelForMode`
lays each one out, and `RestoreEditorModeControls` (`022051d8`) shows it
again after a panel has closed.

The views:

| Value | Name | Evidence |
| --- | --- | --- |
| 0 | `EDITOR_TOP` | Probably the object view: `artPanel`, toolbar `[0]`, `[1]`, `[4]`-`[7]`, `[13]`, `[19]`, `[23]`-`[25]` |
| 1 | `EDITOR_OBJECT_RULE` | The rules of the selected object (`rulePanel`, `DrawObjectRuleList`) |
| 2 | (unnamed) | Probably the object order: `panel21678`, toolbar `[28]`/`[29]`, `panel22F28` |
| 13 | `EDITOR_RULE_ITEM` | The conditions and actions of a rule |
| 64 | `EDITOR_WIN_GROUP` | The win-condition groups (`rulePanel`, `DrawWinConditionGroupList`) |
| 65 | `EDITOR_WIN_CONDITION` | The conditions of one group |

`OpenEditorModePanel` (`021ec05c`) opens a set-up from states 0, 1, 13, 64
and 65. `AdvanceEditorRuleWizardState` (`021ecc10`) holds the set-up flow,
one step per confirm: states 3-12 are the start settings of rule 0 and
return to `EDITOR_OBJECT_RULE`; `EDITOR_PICK_CONDITION` (14) branches on the
condition kind to states 15-27, which end in `EDITOR_EDIT_CONDITION` (28);
a new rule then asks whether to add an action (29) and goes to
`EDITOR_PICK_ACTION` (30), whose kinds lead through states 31-62 to
`EDITOR_EDIT_ACTION` (63); win conditions go 66 (`EDITOR_PICK_WIN_CONDITION`,
an object choice), 67 (its kind, 1 or 2), 68 (`EDITOR_EDIT_WIN_CONDITION`)
and back to 64. Cancelling a set-up returns to the grid of kinds
(`CancelEditorChoiceStep`); backing out of a confirmation goes to state 1
(64 for a win condition), and out of an unused new rule (state 12) to 0.

### Set-up states

Each set-up state opens one panel. The table is the state switch of
`RestoreEditorModeControls`, with the function that fills the panel. The
values are read from the item being edited unless the rule is new or the
action changed (then defaults), except when the panel is reopened.

| Panel | Opened by | States | Value |
| --- | --- | --- | --- |
| option grid (`optionPanel`) | `LoadEditorChoiceGrid` | 14, 27, 30, 31, 49, 60, 61, 62 | `pickedOption` |
| row choice (`rowPanel`, 2-4 rows) | `OpenEditorRowChoice` | 5, 6, 7, 15, 16, 18, 19, 20, 24, 25, 32, 33, 37, 41, 42, 43, 50, 56, 57, 67 | `pickedValue` |
| object choice (`objectPanel`) | `OpenEditorObjectChoice` | 10, 21, 23, 35, 46, 48, 53, 66 | `chosenObject` |
| art choice (`artPanel`) | `OpenEditorArtChoice` | 3, 26, 58 | `chosenArt` |
| art playback (`artPlaybackPanel`) | `OpenEditorArtPlaybackChoice` | 4, 59 | `option`, `artSpeed` |
| time (`timePanel` / `timeRangePanel` by condition bits 4-11) | `OpenEditorTimeCondition` | 17 | `areaLeft`/`areaRight` from condition bits 12-27 |
| position (`positionPanel`) | `LoadEditorObjectPosition` | 8, 11, 34, 36, 38, 44, 47, 54 | `areaLeft`/`areaTop` |
| area (`areaPanel`) | `LoadEditorRegionBounds` | 9, 22, 45, 51 | the area |
| direction (`directionPanel`) | `OpenEditorDirectionChoice` | 39 | `angle` from action bits 58-61 |
| speed (`speedPanel`) | `OpenEditorSpeedChoice` | 40, 52, 55 | `chosenSpeed` from action bits 62, 55, 32 |
| confirmation (`confirmPanel`) | `OpenEditorSetupConfirmation` | 12, 28, 63, 68 | |

Notes on single states, all probable:

- 5, 33, 41 (row 1) and 19, 20 (row 0): the row gets `CONTROL_BUSY` when no
  other object is active, so it names another object.
- 9, 45, 51: the movement actions; `StartEditorObjectMotionPreview` reads a
  3-bit field at action bits 10, 15 and 12. 52 is a speed choice that also
  reads an area and starts the motion preview with motion 3.
- 11, 36, 47, 54: the position is relative to another object (action bits
  13-16, 12-15, 18-21, 8-11), shown by `referenceSprite`; (96, 64) in the
  area is that object's position.
- 24, 56, 67: the switch settings: a four-row choice of condition bits
  16-23, a two-row choice of action bits 4-11, a two-row choice of the win
  condition's kind; `StartEditorSwitchPreview` draws `switchOn` from
  `pickedValue`.
- 39, 40, 55: 39 the direction, 40 its speed, 55 the speed of a move toward
  the object of action bits 8-11 (`LoadEditorComparisonPreview` shows that
  object next to the selected one).
- 12: probably the start of a new rule.

## Globals and constants

| Name | Meaning |
| --- | --- |
| `gEditLock` | Edit permission, shared with the music editor: `EDIT_SESSION_FREE` (0), `EDIT_SESSION_READ_ONLY` (1), `EDIT_SESSION_LESSON` (4). In a lesson the lesson's rule bits decide what is locked |
| `gSaveManagerHigh + 0xB2C` | The game being edited (the same word as `CurrentGame`, `021cb850`). Sources that address it from `021cad24` keep doing so (relocation), through a local `EDITED_GAME` macro |
| `gSaveManagerHigh + 0xB54` | The lesson number, 0-based (`LESSON_NUMBER`) |
| `gWorkCreation` / `data_021c5d24` | The edited game data / a pointer to another copy, probably the one the editor was opened with (`RestoreEditedRule`, `RestoreEditedRuleAction` restore from it) |
| `data_021a2b70` | Probably set when the editor opens for a lesson |
| `gNoCallback` | The empty member callback |
| `data_0220b5e0` | The editor's member callbacks, 8 bytes each (filled by the static initialiser `0220a75c`). They are scene member functions; before one goes into a control, its `this` adjustment is reduced by 112 = 2 x 0x38 (stored doubled), making it a member of the scene control at 0x38 |
| `data_0220d0f0`, `data_0220c2f0`, `data_0220ce70`, `data_0220c6f0` | Button layout tables (`EditorButtonLayout`, 0x40 bytes an entry, the touch handler at +0x18) of `optionButtons`, `rowButtons`, `artPlaybackButtons`, `speedButtons` |
| `data_02208d3c` | Layout table of `controlsEDB0` (probably) |
| `data_0220dcb0`, `data_0220ddb0` | Layout entries of toolbar `[15]`-`[17]` |
| `data_02208a1c` | One byte per lesson: the stage cursor is shown (`InitLessonCursorShown`) |
| `data_022089b8` | Two words by the game length (`GetEditorTimelineScale`), probably the timeline length; times are capped at 32, or 64 in a long game |
| `data_022089c4` | Preview speeds, indexed by `playbackSpeed` |
| `data_022089d0` | Description balloon widths 20, 36, 180 |
| `data_022089dc` | Motion preview step per `chosenSpeed` (20.12) |
| `data_022089f0` / `data_02208a0c` | Per example: end tick (u16) / caption start tick (u8) |
| `data_0220f360` | The string " " |
| `data_0220f170` | The `Menu/GTC` background archive; `GTCE0`/`GTCE1.NSCR` (by tab), `GTCE2.NSCR`, `GTCESel4`/`GTCESel5.NSCR` and the tilemaps `0220f2xx`-`0220f4xx` |
| `data_020c94f4` | `gScreens`: the settings of both screens. The editor sets the BG0/BG3 scroll of each (`bgScroll[0]`, `[3]`), `unknown14`, `unknown60`, `unknown64` and the words at 0x4C and 0x70 (values 1-3 with each tilemap) |
| `data_021a0ad0`, `data_021a0b0c`, `data_021a0b20`, `gSubBg3` | BG layer records (`gBgLayers`, `gSubBg0`): main BG0 and BG3, sub BG0 and BG3, probably |
| `data_020ba9c0` | Sine/cosine table, (sin, cos) pairs in 4.12 by a 16-bit angle >> 4 (probably `FX_SinCosTable_`) |
| `gKeyInput` | Key input: +0 held, +8 repeating, +0x78 nonzero while keys are read |
| `gTouchInput` | Touch input (`GetTouchPosition`, `GetTouchHistoryEntry`) |
| `gRandom` | Probably the random generator |
| game byte `0xE605` | `GAME_LENGTH_SETTING`: 1 long |
| game byte `0xE615` | `GAME_LOCKED`: nonzero locks every rule part |
| game byte `0xE619` | `GAME_LESSON_WIN_EDIT`: allows win-condition edits in a lesson |
| game words at `0xEA6C` | frames spent in the graphics (`[0]`), music (`[1]`) and microgame editor (`[2]`), up to 648000, 216000 and 648000; the halfword at +0xE counts preview plays, up to 800 |
| `SavedObject` bytes `0x85`/`0x86` | Read signed as the object's default start offset (state 8). Proposed for microgame.h |
| messages `0x14xxxx`, `0x15xxxx` | The editor's message groups: set-up titles and row labels (0x14005B-0x1401BB), captions and help texts (0x15003F-0x1500D6) |

The lock tests (`IsNewRuleLocked*`, `022063dc`-`022065a0`) return 1
when a part may **not** be edited, despite their names.
`IsWinConditionsLocked` is the lock test of the win conditions.

## Lessons

A lesson starts from a template game. `PrepareLessonTemplateRules`
(`0220672c`) disables the condition or action the lesson asks for (its
2-bit field at bits 52-53 or 68-69 set to 1); the win-condition lessons (8,
16, 24, 32) clear every win condition and set `GAME_LESSON_WIN_EDIT`.
`CheckEditorLessonObjectives` (`02206ca4`) runs the edited game to its end
without input and checks the lesson's goal: mostly that the disabled item
is enabled again and set to the asked kind and values; lessons 9 and 31
read the objects after the run, and lessons 8, 16, 24 and 32 the win
conditions (`CheckLessonWinAllThreeOn`, `CheckLessonWinOneEachOn`,
`CheckLessonWinFirstOffSecondOn`, `CheckLessonWinTwoPatterns`).

## Matching notes

- Loops over control arrays keep the generated shape: an element pointer,
  then the counter step between the load and the store. A plain `for` loop
  allocates registers differently (`ClearEditorControlsDirtyFlag`).
- `_s32_div_f(a, b)` stays a call where the source uses it: the names block
  maps it to its retail address.
- `rule_editor.h` keeps byte-offset accessors: going through
  `MicrogameEditor` changes the register allocation of `MoveEditorRuleEarlier`.
- `CommitEditorActionChanges` and `OpenEditorModePanel` read the editing
  fields through a view at `editor + 0x2B000`; going through
  `MicrogameEditor` allocates registers differently. Other functions
  (`LoadEditorComparisonPreview`, `RefreshEditorRecordButtons`,
  `OpenEditorSetupConfirmation`, `RestoreEditorModeControls`) did not need it.
- Signed char fields that the retail code reads unsigned (`cursorShown`,
  `pad2B854`, `switchGuide`) need a `(u8)` cast; `newRule`, `newItem`,
  `actionChanged` and `areaMoving` are `unsigned char` because a cast does
  not give `ldrb` in a truth test.
- Bit tests on control flags often stay in the shift form
  `(u32)(flags << 28) >> 31`; `flags & CONTROL_VISIBLE` compiles to another
  instruction. Several set-up functions write flag bits through one-bit
  bit-field views (`EnabledBit`, `ByteFlags`, `EditorFlags`); the mask forms
  compile differently (tested in `RefreshArtSpeedButtons`,
  `RefreshWinGroupToolbar`).
- The editor destructors keep the non-void return types of their callees'
  prototypes: declaring them `void` reorders the literal loads.
- `images`, `images2848`, `canvas2B878`/`canvas2B8F8`, `widget7CA0` and
  `listControl` stay byte arrays because the constructor's source passes
  them as arrays.
- Sources that include `generated/ov019_editor_panel.h` cannot
  include the header: that file declares its own `EditorControl` class.
  Sources that needed it only for `MemberCallbackRecord` and the callback
  table include `member_callback.h` and the header instead.
- `AdvanceEditorRuleWizardState` declares its globals as words: as byte
  arrays the stores are scheduled differently.
- `ClearOptionButtonTiles/86e0` and `CopyRowButtonTiles` read
  the layout tables through one symbol per field, as the retail relocations
  name them.
- Several functions keep `&CurrentGame` in a local; naming the global each
  time loads its address twice. `LoadEditingRule` reads it through
  an integer cast of its address.
- `InitStageDisplaySprites` gets the scene's control with a
  derived-to-base conversion, which keeps the null check.
- `DrawObjectLabelText` addresses `objectImages[object]` as
  `editor + object * 40` plus the member offset.
- `RefreshObjectSlotEditButtons` tests the rule ranges through flags.
- `RefreshWinGroupToolbar` calls `SetControlVisibility` as the member
  `Object_0200ea20::method_0200ea20`: the relocation names the mangled
  member.
- `LoadEditorRecordControls` keeps the `storeClampedValue` template for
  `artSpeed`.
- `RedrawSetupTextAndLowerPreview` keeps its negated state test
  (`!(state != 64 && ...)`); the plain `==` form compiles differently.
- `RestoreEditorModeControls` keeps states 52 and 55 apart from state 40:
  merged into one case, the code compiles differently.
- `MI_CpuCopy8` (`020956d8`) is (source, destination, size), like the SDK's
  `MI_CpuCopy8`. So `StoreEditingRule` and
  `StoreObjectRule` write the editor's copies into the game.
- The static initialiser (`0220a75c`, two identical sources) keeps the
  generated `method_`/`callback_` names: the mangled member names are the
  relocation names.

### Native build (port/build.py)

The port compiles these sources natively and falls back to the interpreter
when one fails. Shapes that matter there:

- Declarations of arity aliases (`target_XXXXXXXX_aN`) written one per line
  with `extern "C"` are dropped by the port up to their first parenthesis.
  `021df03c` and `021f8a94` declare them inside one `extern "C" { }` block
  that starts with a data declaration.
- A function defined inside an `extern "C" { }` block loses the block's
  closing brace (the port takes the function body alone): `021f668c`,
  `021fb9cc`, `021fcaf0` close the block before the definition and define
  the function `extern "C"`.
- `__cxa_vec_cleanup` takes the element destructor through `...` in `021df03c`;
  the destructors have different types.
- The port widens `unsigned short` parameters of declarations, so
  `DrawObjectRuleList`/`021f7188` pass their tag callback with a
  `(TagCallback)` cast.
- The port counts call arguments in the source text: a call whose bit and
  width come from one `bit, width` macro looks like a call with too few
  arguments and sends the function to the interpreter. Seven sources read
  such fields through `READ_FIELD` / `READ_SIGNED_FIELD`.
- Still interpreted: callers of `PlaceDisplayObject` (`0200ef44`)
  and `RestartControlAnimation` (`0200f274`), whose decompiled definitions in
  main take four parameters; callers of `021f7b18`, `021e9ab0` and
  `02201c10`, whose addresses other overlays use too (the port's parameter
  counts are keyed by address only); generated m2c sources that call with
  no arguments; functions using pointers to members.

## Open questions

- What `option` 0-2 mean exactly (probably the art's playback mode: 0 no
  animation), and what `switchGuide`, `pad2B828` and `pad2B854` are.
- `previewPanel` is probably on the top screen and `panelECD8` its
  counterpart; the screen is not shown by the code read so far.
- State 2 (probably the object order) and the members from 0x21678 to
  0x2ADE8 (`panel21678`, `panel22F28`, `confettiPanel` and their arrays).
- `flags40` of panel22F28, `widget7CA0`, the two `sceneWidget`s.
- The meaning of `ScreenSettings` words 0x4C and 0x70 (proposed for
  microgame_play.h).
- Whether `controls2AC8` [9]-[14] are the same buttons in the popup and
  area roles.
