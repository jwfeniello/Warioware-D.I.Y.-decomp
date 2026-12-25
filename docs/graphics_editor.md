# Graphics editor (ov017)

ov017 holds the two scene objects of the graphics editor:

- **Paint screen** (`GraphicsEditor`, at least 0x23E60 bytes): built by
  `ConstructGraphicsEditorPaintScene` (021de4e0), destroyed by
  `DestructGraphicsEditorScene_021df070`; functions 021de4e0-021f662c. It
  edits one picture: a background, an object animation frame, a record
  slot or a part of one of them (`enum GraphicsEditTarget`), with the tools
  (pencil and shapes, stamps, text, selection, eraser), colours, zoom and
  scrolling, undo, the frame picker and the frames of an object animation.
- **Object screen** (`GraphicsObjectMenu`, at least 0x1B234 bytes): built by
  `ConstructGraphicsEditorScene_021f669c`, destroyed by
  `DestructGraphicsEditorPanel_021f6b84`; functions 021f669c-021ff8b8. It
  creates an object (name, size), lists the four animations of an object
  and creates, copies, deletes, renames and plays them; `EnterGraphicsSceneMode`
  opens the paint screen (scene 0xB) on the chosen animation.

Most functions take the scene object. Press handlers get the touched widget
as their second argument; per-frame and animation callbacks get the
control whose timer counts frames.

The types are in
[include/wwdiy/graphics_editor.h](../include/wwdiy/graphics_editor.h). The
canvas surface (`CanvasSurface`, formats, VRAM target bits) is in
[include/wwdiy/canvas.h](../include/wwdiy/canvas.h), which the header
includes; `GraphicsSurface` is a typedef of it. The ITCM canvas routines are
described in [include/wwdiy/microgame_engine.h](../include/wwdiy/microgame_engine.h).

Uncertain points are marked *probably* or listed under "Open questions".
Proposed function and global names are in the renames file of the
readability pass; the sources and this document use the names of the
symbol files.

## Where the layouts come from

Both scene destructors free every member in reverse order: widget lists
(0xD8 bytes), each followed by an array of 0x170-byte widgets, button
groups (0xE8), each followed by 0x174-byte buttons, 0x28-byte surfaces,
0x14-byte tilemap holders, 0x80-byte canvases, 8-byte sound handles and
heap blocks. The arrays tile the object without gaps, so the header lists
every member; `GRAPHICS_EDITOR_FIELD` and `GRAPHICS_EDITOR_SIZE` check the
offsets and sizes at compile time. Members whose use is not shown by any
ov017 function keep their offset in the name (`widgets18458`,
`listC3B8`).

Both scenes share a base: vtables at 0 and 0x38 (the scene's own control,
whose flags byte is 0x58, timer 0x44, per-frame callback 0x94 and
animation end callback 0xEC), the scene manager at 0x10 (`RequestSceneMode`,
`SetSceneDirtyFlag`, which leaves the scene), a control at 0xC84 of unknown
size, heap blocks at 0x24C8/0x24CC and sprite parameters at 0x24D0. The
paint screen has a third vtable at 0x23E5C, the object screen at 0x1B230.
`GRAPHICS_SCENE_BUSY` (bit 7 of the flags byte) is set when a panel
animation starts and cleared by its end callback; it probably blocks input.

## Shared types

| Type | Size | Fields and evidence |
| --- | --- | --- |
| `GraphicsWidget` | 0x170 | +0x04 `info` (its +0x14 is the press sound, `SelectGraphicsTextColor`); +0x0C `timer`, probably frames in 4.12 fixed point; +0x14/+0x16 x, y; +0x1A/+0x1C `halfWidth`/`halfHeight`, probably half the touch area; +0x1E `touchIndex` into the touch history; +0x20 bit 3 `visible` (`SetControlVisibility`), bit 7 `touchDisabled` (`FindHitWidget`, 0200fdd8, skips the widget; `SetGraphicsEditorControlsFlag` writes it); +0x21 bit 6 `held` (press handlers return when clear), bits 4-6 cleared when hidden; +0x24 `motion` (`UpdateAnimationTimer`, `DestructMotion`); +0x2C bit 0 `active` (`SetAnimationActive`, probably enables the control); +0x38/+0x3A `originX`/`originY`, added to x, y for the screen position; +0x40 bit 0 (cleared before the hint text restarts); +0x54/+0x56 `touchX`/`touchY`; +0x58 `receiver` of the callbacks; +0x5C `updateCallback`, probably called every frame; +0x6C `pressCallback`; +0xA4 a callback set by `SwapCanvasUndoBuffer`; +0xB4 `callback` (animation end); +0xBC `id` (button number); +0xC0 sound handle; +0xC8 the sprite (`image`, `GetSpriteTileNumber`, `SetSpriteAnimationIndex`) to the end, with +0xFC `imageFrameTime`, +0x140 `imageAnimation`, +0x164 `imageTile`:12 / `imagePalette`:4 (probably OAM attribute 2; palette 2 greys a button out) and +0x16C `imageEngine` (VRAM engine bits; `| GRAPHICS_OBJ` is the sprite tile target, `RefreshObjectSlotIcons`) |
| `GraphicsWidgetList` | 0xD8 | The list in front of a widget array; moving it moves the array. +0x0C `timer`, +0x14/+0x16 x, y, +0x20 bit 7, +0x2C bit 0 `active`, +0x5C `updateCallback`, as in a widget |
| `GraphicsButton` / `GraphicsButtonGroup` | 0x174 / 0xE8 | A button is a widget plus 4 bytes. The group keeps the chosen index at +0xD6 (`SelectNodeEntry`) |
| `GraphicsSurface` | 0x28 | `CanvasSurface`: pixels, size, tile counts, format, clip rectangle |
| `GraphicsCanvas` | 0x80 | Starts with a `GraphicsSurface`; `SetupGraphicsCanvasView` runs `InitCanvasSurface` on it and sets the clip rectangle |
| `GraphicsCanvasControl` | 0x4B8 | The touch control over the canvas (`GraphicsEditor.canvasControl`; destructor inlined): +0x10/+0x12 `touchLeft`/`touchTop`, +0x14/+0x16 centre, +0x1A/+0x1C half size, +0x1E `touchIndex` (touch history 020c97d8), +0x20 bit 7 (no undo snapshot while set), +0x54/+0x56 probably the touch position, +0x58 receiver, +0x6C six callbacks from the table at 02202600, +0xC0 sound, +0xC8 a scene object |
| `GraphicsTileLayer` | 0xC | Shows a canvas on screen (`InitWidgetArray`, `InitPreviewDescriptor`, `QueueTileLayerUpload`, `DrawTileGraphicToLayers`) |
| `GraphicsImageC` | 0x14 | Tilemap resource holder (`DestructImageBufferC`, `CopyTilemap`, `DrawTiledWindow`) |
| `GraphicsFont` | 8 | NNS font (`NNS_G2dFontInitAuto`) |
| `GraphicsSound` | 8 | Sound handle. `PlaySoundEffect` plays an effect; `PlaySoundOnce` (02005bbc, really "play once") starts a sound unless one plays; `StopSoundPlayer` stops it |
| `GraphicsCallback` | 8 | A CodeWarrior pointer to member function, copied whole. `target_020bfc00` is the empty one. Entries taken from a scene's callback table get their this adjustment lowered by 0x70 |
| `GraphicsTextEditor` | 0xB64C | The text input editor of the object screen's name screens: +0x0C `timer`, +0x5C `updateCallback`, +0xB4 `callback` (animation end; `RestartControlAnimation(editor, 8)` closes it), +0xAC30 `buttons[2]`, +0xB62A `buttonIcon` (`SetScrollValueBottom_021fb984`), +0xB630 `confirmCallback` and +0xB638 `cancelCallback` |
| `GraphicsAppState` | - | The app state `021cad24`: +0xB08 `saveNeeded`, +0xB2C `game`, the microgame being edited (`021cb850`) |

`GRAPHICS_SET_ACTIVE` writes the `active` bit with masks, for the places
where a bitfield store compiles in another order.

## Globals

| Address | Meaning | Evidence |
| --- | --- | --- |
| `021a2c94` | edit target, `enum GraphicsEditTarget` | `GetGraphicsEditTargetData`: 0/3 background (`GetGameBackground`), 1/4 an object animation frame, 2/5 `GetRecordSlotData(game, 021a2c88)`. `ResetGraphicsCanvasForAssetType`: 0 and 2 give a 192x128 canvas, 1 a 64x64 surface with a 16-64 px object, 3-5 a part of `021a2c84` x `021a2bc0` tiles. 5 is named by analogy |
| `021a2bcc` / `021a2c8c` / `021a2c88` | object, animation and frame the paint screen edits | `GetObjectArtName`, `GetObjectArtFrameCount`; the frame indexes `canvas[frame]` (`UpdateFrameIndicator`); for target 2/5 `021a2c88` is the record slot |
| `021a2c64` / `021a2ba0` | object and animation chosen on the object screen | `EnterGraphicsSceneMode` copies them to `021a2bcc` / `021a2c8c` and sets frame 0 and target 1; in the copy functions they are the destination |
| `021a2ba4` | object shown in the animation selector | `PopulateObjectAnimationSelector` stores it; on the object screen it is `021a2c64`, in the copy flow the object copied from |
| `021a2c68` | 1 when the object screen edits an object that existed, 0 for one created on entry | `ChooseCreationMenuDestination` (ov012) sets it after `IsObjectSlotUsed` / `CreateMicrogameObject`. Mode 0 opens the object name editor first, cancelling the first animation's name goes back to the size picker; `RefreshSelectedObjectAnimationInfo` takes the object size only in mode 1 |
| `021a2c24` | edit lock: 0 none, 1 everything, 2 per item, 3 also other pattern and stamp save blocks, 4 not known | the lock checks (`IsObjectEditLocked`, `IsObjectAnimationEditLocked`, `IsGraphicsEditLocked`) read the lock bytes at game + 0x3100 (background), + 0xB8FC + object, + 0xB90B + object * 4 + animation, + 0x3104 + record slot; `IsEditLock2Or4` hides the copy button under 2 and 4 |
| `021a2b78` (s16) | probably the drawing colour | selected in the colour group; `IsCanvasPixelDifferentFromColor` compares it with pixel - 1 |
| `021a2bb4` | colour page | `SelectGraphicsColor` stores `optionPage` into it; `ExitGraphicsZoomedEditMode` sets it from an edited pattern. When set, `IsCanvasPixelDifferentFromColor` always returns 1 |
| `021a2c84` / `021a2bc0` | part width / height in tiles | targets 3-5: canvas size and size of the copied region |
| `021a2bc4` / `021a2b8c` | part source x / y in tiles | `SetupGraphicsCanvasView` copies the region from there; skipped while `021a2b63` is set |
| `020c0b5c` (s16) | tool to start with | `SaveSelectionAndExitScene` stores the tool into it |
| `020c94f4` | screen settings (`ScreenSettings` in wwdiy/microgame_play.h), 0x128 bytes per screen | +0x10 the visible layers: `ShowGraphicsEditorMainControls` sets 0x1B (main) and 0x1F (sub), `OpenEditorObjectGridPanel_021ebf90` 0x16 and 0x10; `UpdateCanvasZoom` writes the BG3 matrix words 0x94-0xA0 and 0xAC/0xB0 (*probably the affine transform* of the canvas); +0x0C is the busy word that picks the fade mode; +0x114 and the sub screen's +0x70 are written with unknown meaning |
| `021cad24` | app state | `GraphicsAppState`; `021cb850` is its `game`, and `021a2d24` + 0x28B2C the same address (`RefreshObjectSlotIcons`) |
| `02202600` / `02205524` | the callback tables of the paint and object screens | see "Callback tables" |

Microgame data used here: 15 object records of 0x88 bytes at game +
0xB104; byte 0 is the size index n ((n + 1) * 16 px square,
`GetObjectSize`, written by `SetObjectSize`), the name at
+2 (`GetObjectName`), the animation names (18 characters) at +0x1B
with a stride of 0x1C (`GetObjectArtName`). A frame of an object of size
n takes (n + 1)^2 cells of 16x16 (`GetObjectFrameTileCount`,
`GetArtBlocksPerFrame`); `GetFreeObjectTileCount` is what is left of the
microgame's object tiles. `GetObjectArtFrameCount` is an animation's
frame count and `GetObjectArtRate` its speed.

## Paint screen (`GraphicsEditor`)

### Layout

| Offset | Member | Role |
| --- | --- | --- |
| `0x2B8C` | `toolGroup`, `toolButtons[10]` | the tool; `toolGroup.selected` (0x2C62) is `enum GraphicsTool` |
| `0x3AFC` | `shapeGroup` | options of tool 5 (shapes) |
| `0x48F8` | `stampCategoryGroup` | stamp category (`selected` 0x49CE) |
| `0x5124` | `textOptionGroup` | options of the text tool (read by the text image builder 021f0d50) |
| `0x5950` | `selectionOptionGroup` | the two options of tool 8 (selection); option 1 cuts |
| `0x5D20` | `tool9OptionGroup` | tool 9: 0-2 brush sizes, 3 a looping step, 4 a flood fill, all with the blank colour: *probably the eraser* |
| `0x654C` | `colorGroup`, 14 buttons | `SelectNodeEntry(colorGroup, 021a2b78)` |
| `0x7A8C` / `0x8CE0` | `colorMark` / `pageItemMark` | shown only while the page of the chosen colour (stamp, glyph) is shown (`ApplyGraphicsListSelection`) |
| `0x7BFC` | `pageItemGroup`, 11 buttons | stamps or glyphs of the shown page (tools 6 and 7) |
| `0x8F28` | `buttons[32]` | main controls, `BUTTON_*` |
| `0xBD28` / `0xBE00` | `frameList`, `frameWidgets[18]` | the frame panel, `FRAME_*` |
| `0xD7E0` / `0xD8B8` | `toolPanelList`, `toolPanel[9]` | the tool panel; [3] the tool icon and the text glyph sprite, [4] cleared by `CancelGraphicsSubTool`, [6] shown for stamps 3+ tiles wide, [7] shows `subEditLarge` |
| `0xE5A8` | `slidePanel` | slid to y -32 and back (`SlideOutListE5A8` / `SlideInListE5A8`) |
| `0xEF20` / `0xEFF8` | `playerList`, `playerFrames[4]` | the animation player of a whole object on the top screen (as the object screen's `previewList`); `UpdateGraphicsMenuObjects` shows the four cels side by side, one in the middle while it plays, or one in its place on the background |
| `0xFED8` / `0x10498` | `frameBorders[4]`, `frameNumbers[4]` | the border (*probably*) and the number of each cel |
| `0x10A58` / `0x11018` | `playerNumbers[4]`, `playerWidgets[4]` | the row of cel numbers while it plays; speed, playing sign, mark and cursor (`PLAYER_*`) |
| `0xF918` | `objectFrameSprites[4]` | their sprite tiles show the object frames on the sub engine |
| `0x115D8` / `0x116B0` | `subPanelList`, `subPanelWidgets[3]` | the tool's sub-panel prompt (`ShowGraphicsModePrompt`) |
| `0x11B00` / `0x11BD8` | `textColorList`, `textColorWidgets[15]` | text colour prompt (message 0xE0012): 14 colours and `TEXT_COLOR_CURSOR` |
| `0x13168` / `0x13240` | `fontList`, `fontWidgets[9]` | font set prompt (0xE0007): [0]-[5], `FONT_CURSOR`, `FONT_HINT_ICON`, `FONT_HINT_TEXT` |
| `0x13F30` / `0x14008` | `speedList`, `speedWidgets[7]` | animation speed prompt (0xE0013): [0]-[4], `SPEED_CURSOR`, `SPEED_ICON` |
| `0x14A18` / `0x14AF0` | `pickerList`, `pickerWidgets[37]` | the frame picker, `PICKER_*` |
| `0x18020`, `0x19CC8` | `pickerAnimationPanel`, `pickerFramePanel` | the picker's two stages; `pickerFrameSlots[4]` (0x19DA0) hold the cursor positions of the frames, `framePreviewSprites[4]` (0x18A18) and `pickerFrames[4]` (0x1A6C0) the frame previews |
| `0x1B970` | `canvasControl` | `GraphicsCanvasControl` |
| `0x1BE28` | `fadeControl`, callback 0x1BEDC | the screen fade (`SceneFade`); no input while `fadeMode` (0x1BEF4) is set |
| `0x1C380` | `toolCursors[5]` | [2] moved to the chosen tool, [3] `TOOL_HIGHLIGHT` on the chosen colour, stamp or glyph, [4] slid in by `ExitGraphicsZoomedEditMode` |
| `0x1CAB0` | `sweepWidgets[2]` | the animated canvas clear (see "Canvas clear effects") |
| `0x2A4C` | `tilemaps[14]` | [0] `CopyWholeTilemap`, [5]/[6] window frames, [9]/[10] prompt windows, [12]/[13] the tile cost panel (`DrawObjectSizeChange_021eda54`) |
| `0x2524` | `images2524[2]` | [0] the colour icons, one 16 px row a page, with the button frame in column 15; [1] the stamp category's icons, 11 a row, one row a page |
| `0x25C4` | `promptImage` | the frame picker's prompt |
| `0x25EC` | `objectBackdrop` | the moving pattern behind an object's transparent pixels, shown by `backdropSprites` (0xF358) |
| `0x2664` / `0x2894` | `colorIcons[14]` / `pageItemIcons[11]` | the icons sent to the colour and page item buttons |

Main buttons: [1] `BUTTON_PANEL` (hidden while `editorPanelOpen`), [1]-[3]
panel buttons, [4] zoom icon, [5] probably the next colour page, [8]-[10]
selection buttons, [12]-[15] reset by `FinishGraphicsToolStep_021f4ea4`,
[16]-[18] text panel, [19]/[20] probably the page arrows, [21] page icon
(0xF1 stamps, 0xF2 text), [24] 16x16 piece panel, [25] `BUTTON_UNDO`,
[26]/[27] zoom in/out (icons 0xCE / 0xD2 at the limit), [28]-[31]
`BUTTON_SCROLL_*`, placed around the view and shown only while the image is
larger than the view on that axis and not scrolled to that edge.

Frame widgets: [1] animation name, [2] current frame, [3] marker at x 0xB2
+ frame * 12, [4] frame count - 1, [5] `FRAME_ADD_BUTTON` and [6]
`FRAME_DELETE_BUTTON` (*probably*; animation 1 when their handlers would
refuse), [9] the play button icon (`target_021ff914[state][speed]`), [10]
background, [11] onion skin, [12]/[13] frame steps (2+ frames), [14]-[17]
shown while `backgroundShown` and the image fits in 64 px.

### Tools

| Tool | Evidence |
| --- | --- |
| 0-2 | brushes; draw lines while dragging (step 1), sizes from `brushMask` |
| 3 | its own step (3), looping sound 0xB6 |
| 5 | shapes, options in `shapeGroup` (steps 8-16) |
| 6 `GRAPHICS_TOOL_STAMP` | `ApplyGraphicsEditorToolMode` loads the stamp sheet |
| 7 `GRAPHICS_TOOL_TEXT` | renders the font glyphs; prompts and pages differ |
| 8 | selection (steps 4-7, `enum GraphicsToolStep`) |
| 9 | *probably the eraser* (steps 0x12, 0x13) |

`toolStep` (0x1CD94), from `OnGraphicsCanvasTouchDown`: 1 brush line, 2
stamp drag, 3 tool 3, 4-7 selection, 8-16 shape option 0-8, 0x11 text,
0x12 tool 9 drawing, 0x13 tool 9 option 3. The `ApplyCanvas*Step`
functions run one ITCM step per frame on `canvas[frame][canvasBuffer]` and
clear `toolStep` when it reports done. `previousTool` (0x1CD98) is
restored by `CancelGraphicsSubTool`. `brushMask` (0x1DE48) is *probably the
brush shape*: the 0x100-byte tables 021ffa28/b28/c28 for sizes 0-2,
021ffd28 for steps 3 and 0x13. `rectX0`-`rectY1` (0x1DDA0) are the corners
of a dragged rectangle; stamps, text and tool 3 put the touch point in
`rectX1`/`rectY1`. `SnapSelectionRect` snaps the points to 8 px while L or
R is held.

Sounds: `soundEffects` (0x2B64), `toolSound` (0x2B6C; 0x2F, 0x32, 0x9E,
0xA1, 0xB6), `strokeSound` (0x2B74; 0xA0 or 0xB0 + mode while dragging),
`canvasScrollSound` / `arrowScrollSound` (0xA7).

### Tool options, pages and prompts

Each tool page has a sub-panel toggle and value: `optionToggle`/`optionValue`
(0x1DDFC, tools other than 6 and 7), `stampFlip`/`stampRotation` (0x1DE18),
`textToggle`/`textValue` (0x1DE2C). The tool icon (`toolPanel[3]`) shows
value * 4 + 0x47, plus 1 when the toggle is set. `subPanelToggle` (0x1CDB4)
is the value pending in an open prompt: the prompts store the tool toggle,
`textColor`, `fontSet` or the animation speed in it before they open, and
`CancelAnimationSpeed` writes it as the animation speed
(`SetObjectArtRate`).

Pages: `optionPage` (0x1DDF4, colour pages of 14), `stampPage` (0x1DE10,
11 stamps a page) and `textPage` (0x1DE28). `stampItem`/`stampItemPage`
and `textItem`/`textItemPage` are the chosen stamp and glyph and their
pages; `BuildRotatedStampImage` loads stamp page * 11 + item, flips and
rotates it into `stampImage` and `selectionPixels`.

Text: `fontSet` (0x1DE34) picks `target_0220313c[fontSet][0..2]` for
`fontFiles`/`fonts`; `textSize` (0x1DE38, 0-2) is the size of the
letters, 16, 24 or 32 pixels, each with its own font; `textColor` (0x1DE3C, 1-14) is written as the glyph
pixels. `SelectGraphicsFontSet` (really the font set button) picks hint
message 0xE0008 + random 0-9 and `DrawGraphicsEditorHintText` draws it
character by character (`hintText`, `hintTextX`).

Own patterns and stamps: `patternData` / `stampData` (0x251C / 0x2520) are
64 KB heap blocks; from +4 the own 16x16 patterns (0x80 bytes, 14 a page)
and 64x64 stamps (0x800 bytes, 11 a page). They come from save blocks 0-3
and 4-7 of `021a2d24` (+1 for a record slot, +2 under edit lock 3), and
`SaveOwnPatternsAndStamps` writes them back when
`patternsChanged` / `stampsChanged` are set, then sets
`GraphicsAppState.saveNeeded`.

### Piece edits

`subEdit` (0x1CD9C) edits a piece on its own canvas: a 16x16 pattern of the
colour buttons (zoom 8) or, with `subEditLarge`, a 64x64 stamp (zoom 2).
`subEditItem` (0x1DE04) is page * 14 + colour or page * 11 + stamp.
`patternTiled` repeats a 16x16 piece over the screen (021f311c).
`ExitGraphicsZoomedEditMode` writes the canvas back, reselects the colour or
the last stamp category, and restores `savedZoom`, `savedTargetScrollX/Y`,
`savedOptionPage`, `savedStampPage` and `savedTool`.

### Canvas, undo, frames and the view

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x1CE40` | `canvas[4][2]` | `[frame][canvasBuffer]` is drawn on. `SaveCanvasUndoSnapshot` (once per action, `undoSaved`) copies each frame's surface over the other and switches `canvasBuffer`, so the other keeps the state before the action |
| `0x1CD9F` / `0x1CDA4` | `undoAvailable` / `undoDone` | `BUTTON_UNDO` refuses while `undoAvailable` is 0, toggles `undoDone` and swaps the buffers (`SwapCanvasUndoBuffer`) |
| `0x1CDD4` / `0x1CE04` | `mainLayers` / `subLayers` | per frame, show `mainCanvas[frame]` on main BG3 (target 0x17) and `subCanvas[frame]` on sub BG3 (0x27), for objects through the sprite tiles of `objectFrameSprites[frame]` (0x28) |
| `0x1DB40` | `frameBackups[4]` | `SaveFrameBuffersToBackup` / `RestoreFrameBuffersFromBackup` |
| `0x1CE34` / `0x1D640` | `backgroundLayer` / `backgroundCanvas` | the microgame background behind an edited object (`LoadBackgroundBehindObject`) |
| `0x1D8C0` | `backgroundUnderObject` | the 64x64 part of the background under the object, as high nibbles (`CopyBackgroundUnderObject`, record bytes 0x85/0x86 as the position) |
| `0x259C` | `onionSkin` | the previous frame (`RenderPreviousFrameOnionSkin`); `onionSkinShown` toggled by `ToggleFrameOverlayButton`, `backgroundShown` probably by `ToggleBackgroundLayerButton` |
| `0x1CD90` | `objectSize` | 0-3: 16-64 px in a 64x64 surface |
| `0x1CD9E` | `canvasChanged` | set by edits; probably "needs saving" |
| `0x1CDA8` | `animationPlaying` | toggled by `ToggleAnimationPlayback` (refused for one frame); the play icon shows it; the speed prompt opens only while it is set |
| `0x1DD54`-`0x1DD68` | canvas and image size, `scrollX/Y` | the image is centred in the surface; scroll is the canvas pixel at the view centre |
| `0x1DD44` | `viewX` / `viewY` | canvas centre on screen relative to (128, 96) |
| `0x1DD84`-`0x1DD9C` | `zoom`, `savedZoom`, `fitZoom`, `zoomMax`, `zoomMin`, `zoomScale`, `zoomStep` | zoom is 1-16 screen pixels per canvas pixel; `zoomScale` moves towards zoom << 12 in 8 steps of `zoomStep`; `fitZoom` is *probably the zoom that fits the image* |
| `0x1CDCE` | `zoomChanged` | at a limit the zoom buttons pass one more press on and clear it |
| `0x1DD4C` | `targetScrollX/Y` | *probably where the view scrolls to*; clamped by the scroll handlers |
| `0x1DD74` / `0x1DD7C` / `0x1DDE4` | `scrollDir*`, `edgeScroll*`, `arrowDir*` | -1, 0, 1 from the scroll buttons, a drag past the shown area (021e69cc) and the scroll arrows |
| `0x1DDDC` | `viewMaxWidth/Height` | 0xC0 / 0x80 or 0x80 / 0x80 |

### Selection

Tool 8: step 4 drags the rectangle, 5 the selection is made, 6 it is
grabbed (`grabX`/`grabY`), 7 done. `framesWithoutSelection[4]` (0x1D6C0)
are *probably the frames without the lifted selection*: `RestoreGraphicsSelectionLayers`,
`ClearGraphicsSelection`, `SwapGraphicsEditorBuffers` and
`CommitGraphicsEditorLayer` (step 5) copy them back. `selectionLifted`
(0x1CDAB) is set once by `CommitCanvasRectFill` (with option 1 it fills the
source rectangle with the blank colour: a cut) and cleared when a
rectangle starts; `ApplyGraphicsSelection` draws the selection back at the
corner plus `selectionMoveX/Y` only while it is set. `selectionPixels`
(0x1DE54, 192 x 128 bytes) holds the lifted image, a stamp or a glyph
(`selectionWidth`/`selectionHeight`, `selectionData`). `ClearGraphicsSelection`
(*probably the delete selection button*) fills the rectangle with the blank
colour through callback entry 108.

### Frame picker

Two stages, moved between by sliding `pickerAnimationPanel` and
`pickerFramePanel`:

1. Pick an animation (`OpenEditorGridPanel`, from 021ebf90 and 021ec020):
   picker widgets [0]-[32] shown; [33] (`PICKER_OK_BUTTON`) goes on
   (`ShowFramePickerFrames`), [34] (`PICKER_BACK_BUTTON`) closes the
   picker (`CloseFramePicker`, then
   `ShowGraphicsEditorMainControls`).
2. Pick a frame (`RenderGraphicsSelectionFrames` draws the previews,
   `ShowFramePickerPrompt`): [33] pastes the picked frame onto the frame
   being edited (`PasteSelectedGraphicsFrame`, refused for that frame
   itself, so [33] shows animation 2 then); [34] goes back
   (`ReturnToFramePickerAnimations`).

`pickerAnimation` / `pickerFrame` (0x1CDBC / 0x1CDC0) are the picks;
`ConfigureSelectionPrompt_021eae30` (message 0xE0002) probably opens the
picker as the copy frame button.

### The loaded record and the guide picture

Five loaders read a 64 KB microgame record from a file into `loadedRecord`
(0x23E58) and unpack its background, an animation's frames, one frame or a
part region into `loadedFrames[4]` (0x1D940). Two things use them:

- `guideShown` (0x23E55) / `subEditGuideShown` (0x23E56): while set
  (outside / inside a piece edit) `UpdateGraphicsEditorFrame` puts
  `loadedFrames[0]` into the high nibbles of the shown image, the place
  where it otherwise puts the onion skin or `backgroundUnderObject`. So it
  is a picture shown under the drawing as a guide, not a grid.
  `ToggleGuideButton` toggles `guideShown` (1 after `InitScene`).
- `SetUseLoadedGraphicsRecord(editor, use)` copies `loadedFrames` to the
  sub engine (`subCanvas`, the top screen), makes `loadedRecord` the
  current game (`GraphicsAppState.game`; `021b5d24` otherwise) and sets
  `animationPlaying` and `animationPlayingCopy` to `use`, so the loaded
  animation plays on the top screen.

Both are driven by the scene script command `ScriptCmdShowGuide` (main
0204b69c), which sets `guideShown`, `subEditGuideShown` or calls
`SetUseLoadedGraphicsRecord` with a script value. The scripts are
*probably the lessons*, which show an example picture and animation.

### Canvas clear effects

`ClearGraphicsCanvas` (021e9b2c) fills the frame with the blank colour
at once. 021e9c0c-021e9f88 (`ActivateGraphicsTool_*`) animate it: each
saves an undo snapshot, loads a sound (6-10 through `IsIdle`, probably a
sound group load) and sets the scene's per-frame callback: 021e9c0c the
sweep (`sweepWidgets[1]` moves up one line per frame with
`MoveCanvasSweepWidgets`, `ClearCanvasSweepRow` fills the row
at its y), 021e9d64 `ApplyCanvasToolStep_ResizeBuffer`, 021e9e80
`ApplyCanvasToolStep_FreeBuffer`, 021e9f88 `ApplyCanvasToolStep_BurstParticle`.
`effectRunning` (0x1CDA1) is set while one runs; `FinishGraphicsToolStep_021f4ea4`
ends it.

### The blank colour

`GetCanvasClearColor` (021f5de8) returns 0 for object frames and
piece edits and 14 for backgrounds and record slots: the value of an empty
pixel. The clears and tool 9 use it; tools 0-2 pass it while dragging to
`DrawCanvasBrushLine`, which writes it only when the brush has no pattern.

## Object screen (`GraphicsObjectMenu`)

### Layout

| Offset | Member | Role |
| --- | --- | --- |
| `0x2678` / `0x2750` | `menuList`, `menuButtons[10]` | `MENU_BUTTON_*`: [0] exit, [1] edit, [2] create, [3] copy, [4] delete, [5] rename, [6] copy from another object (press handlers from the table 02205da4); [7]-[9] OK, cancel, back on the copy screens |
| `0x35B0` / `0x3688` | `animationList`, `animationWidgets[34]` | [0]-[15] frame tiles (animation * 4 + i), [20]-[23] the animation buttons, [24]-[27] their icons, [28]-[31] their names, [32] `ANIMATION_MARK`, [33] `ANIMATION_CURSOR` |
| `0x6768` / `0x6840` | `objectList`, `objectWidgets[16]` | the source selector: 15 object buttons and `OBJECT_CURSOR` |
| `0x7F40` / `0x8018` | `sizePickerList`, `sizePickerWidgets[7]` | the object size picker: [0]-[3] sizes, `SIZE_PICKER_CURSOR`, `SIZE_PICKER_OK`, `SIZE_PICKER_BACK` |
| `0x8A28` / `0x8B00` | `resizePanel`, `resizeWidgets[3]` | the frame resize screen: `RESIZE_FRAME`, `RESIZE_CURSOR` (its origin is the copy offset) |
| `0x8F50` | `slidePanel`, `slideWidgets[6]` | slid to y -32 and back; [1] and [2] the object name labels (`SlideObjectNameLabel` writes their active bits) |
| `0x98C8` / `0x99A0` | `modeIconList`, `modeIcon` | icon 0x9E for a new object, 0x9F for an existing one; slid in by `ShowEditorOverlayControl` (`overlayShown`) |
| `0x9B10` / `0x9BE8` | `sourceNameList`, `sourceNameWidgets[2]` | the name of the object copied from |
| `0x9EC8` / `0x9FA0` | `framePanel`, `framePanelWidgets[2]` | [1] the chosen animation's name |
| `0xA280` / `0xA358` | `costList`, `costWidgets[4]` | frame count and tile cost of the chosen animation (`UpdateAnimationCostDisplay`, `COST_*`) |
| `0xA918` / `0xA9F0` | `digitList`, `digits[4]` | the free tile counter: [1] ones, [2] tens, [3] hundreds |
| `0xAFB0`-`0xC248` | `previewList`, `previewFrames[4]`, `previewFrameSprites[4]`, `previewSizeIcon`, `widgetBB18`, `previewFrameNumbers[4]`, `previewSpeedIcon` | the animation player (see below) |
| `0xD370` | `animationPreviewSprites[4]` | frame 0 of each animation (`RefreshObjectAnimationPreviews`) |
| `0xD930` | `frameMarks[16]` | four per animation: 0x86 + i a frame, 0x8E + i none, 0x8A + frame the shown one |
| `0xF030` / `0xF108` | `sizeIconList`, `sizeIcon` | animation = `objectSize` |
| `0xF7D8` / `0xF88C` | `fadeControl`, `fadeCallback` | *probably the screen fade*: `ShowControlWithParams(fadeControl, 2, 16, 1, 1)` before leaving a screen, `fadeCallback` runs at its end |
| `0xFBD8` | `nameEditor` | `GraphicsTextEditor` |
| `0x1B224` | `backgroundLayer` | shows `images25A0[1]`, the microgame background, on sub BG3 |
| `0x2500` | `animationPreviews[4]` | frame pictures (`UpdateAnimationFrameHighlight`, `RenderResizedAnimationFrames`) |
| `0x25A0` | `images25A0[2]` | [0] 16 frames of 1 KB shown by `widgetBB18`; [1] the 192x128 background |
| `0x25F0` | `tilemaps[6]` | [1]/[2] prompt windows, [3]/[4] the cost summary (spend / refund), [5] the background's window frame |
| `0x22E4` / `0x24D8` | `helpText` / `promptImage` | help messages 0x110000-0x110007, prompts 0x100003-0x100012 |

Fields: `objectSize` (0xFBC0, u8: every reader zero-extends), `copySourceAnimation`
(0xFBC4, the animation copied inside the object, -1 otherwise),
`previewAnimates` (0xFBC8, the player runs only with 2+ frames),
`frameCost` (0xFBCC, cells per frame, or a copy's cost), `animation`
(0xFBD0, -1 for none), `selectorObject` (0xFBD4), `controlTimer` (0x44,
the cost animations count one tile per 0x1000), `dragSound` (0x2670,
sound 47 while the resize cursor moves).

### Flows

**Entering.** The setup 021f76dc loads the screen. For an object created
on entry (`021a2c68` = 0) it opens the name editor on the object's name
with `CommitObjectName` / `CancelObjectName` as confirm /
cancel; cancelling deletes the object (`DeleteObjectArt`) and leaves.

**New object.** After the name, `ClearFlagAndRefresh_021fc49c` opens the
size picker (`OpenObjectSizePicker`): `SelectObjectSize` chooses a
size, greying OK when a frame of it does not fit; back
(`PressObjectSizeBack`) returns to the object name; OK
(`PressObjectSizeOk`) sets the size (`SetObjectSize`),
creates animation 0 and counts its cost (`AnimateObjectSizeCost`).

**New animation.** `OpenNewAnimationNameEditor` opens the name editor on the new
animation's name. Confirm (`CommitNewAnimationName`) refuses a taken name,
else fades to the paint screen (`FadeToPaintScreen`,
`EnterGraphicsSceneMode`). Cancel (`CancelNewAnimationName`) deletes the
animation and returns to the size picker (new object) or the object screen.
The create button (`BeginObjectFrameCreation`) starts the same steps for an
existing object.

**Object screen.** `PopulateObjectAnimationSelector` fills the four
animations; `UpdateObjectMenuButtons` sets the buttons: edit, copy
and rename need frames, create an empty animation, delete two or more
animations and no rule reference (`ObjectRulesUseArt`), copy fewer
than four animations and not edit lock 2 or 4, copy from another object an
empty animation or the object's only one. Exit (`PressObjectMenuExitButton` ->
`LeaveGraphicsObjectMenu`) fades out to `LeaveGraphicsObjectMenuScene`,
which leaves the scene.

**Copy from another object.** `PressCopyFromObjectButton` fades to the
source selector (`RefreshSourceObjectButtons`: unused objects and the
edited one cannot be touched; `RefreshObjectSlotIcons` draws their icons);
OK goes to the frame copy grid (`ConfigureObjectFrameGrid`); its OK
(`PressFrameCopyGridOk`) checks the cost (`DrawAnimationCopyCost`,
`UpdateFrameCopyOkButton`: the free tiles plus the destination animation
when it is the object's only one) and goes to the copy prompt (same size)
or the resize screen, where the smaller picture is placed against the
larger (`RenderResizedFramePreview_021fde64`, `LoadFrameResizeScreen`). The
prompt's yes runs `CopyAnimationBetweenObjects` (0202f5e8 with the cursor
offset).

**Copy inside the object.** `PressCopyAnimationButton` sets
`copySourceAnimation`; the user picks an empty destination
(`SelectObjectAnimation`); `CompleteObjectAnimationCopy` copies after the
cost animation.

**Delete.** `PressDeleteAnimationButton` asks (prompt 0x100004); the action
`AnimateAnimationDeletion` counts the tiles back and deletes the
animation.

**Animation player.** `SetUpAnimationPlayer` sets it up: hidden
without frames, `previewAnimates` for 2+ frames, timer -0x8000, speed icon
(`target_022010ac[speed]`), size icon and frame numbers (0x7A + i a frame,
0x7E + i the shown one, 0x82 + i none). `UpdateAnimationPlayer`, the
list's animation callback, waits for the timer to pass 0, wraps it into one
loop (frames x `target_022010b8[speed]`) and shows the frame it reaches.

### Callback tables

The scenes copy pointers to member functions from their tables, lowering
the this adjustment by 0x70. Paint screen (02202600), entries seen: 5
`ApplyCanvasToolStep_BurstParticle`, 7 `MoveCanvasSweepWidgets`, 14
`ClearCanvasSweepRow`, 15 `ApplyCanvasToolStep_FreeBuffer`, 22
`ConfirmOrientation`, 30 `CancelAddCelPrompt`, 34
`ShowGraphicsEditorMainControls`, 35 `ShowFramePickerPrompt`, 36
`RenderGraphicsSelectionFrames`, 37 `ReturnToFramePickerAnimations`, 38
`PasteSelectedGraphicsFrame`, 39 `CloseFramePicker`, 41
`StopGraphicsToolSound`, 42 `CancelAnimationSpeed`, 43
`FinishAnimationSpeedPrompt`, 44 `CallRefreshGraphicsEditorState`, 45
`InitEditorControlAnimAndPosition`, 46 021ede5c, 47 `SetEnabledFalse`, 48
`CancelDeleteCelPrompt`, 49 `FinishDeleteCelPrompt`, 50 `AnimateGraphicsFrameCreation`,
57 `FinishFontStylePrompt`, 59 `ApplyCanvasToolStep_ResizeBuffer`, 60
`StartFontStylePrompt`, 64 `RefreshGraphicsEditorState`, 66
`FinishFontColorPrompt`, 70 `OpenCelImportPicker`, 73
`FinishCelImport`, 86 `ShowFramePickerFrames`, 108
`ApplyCanvasToolStep_LineFill`, 110 `SwapCanvasUndoBuffer`, 111 and
113 `SetEnabledTrue`, 115 `ScaleInFontHintIcon`, 117
`OpenEditorObjectGridPanel_021ebf90`, 120 `CancelFontStylePrompt`,
124 `ResetAnimationAndClearSceneFlag_021eec68`, 127
`DrawGraphicsEditorHintText`, 132 `FinishAddCelPrompt`, 136
`CancelFontColorPrompt`, 139 `OpenGraphicsEditorModeSubPanel`.

Object screen (02205524, listed in
[ov017_graphics_editor/static_tables.cpp](../src/usa/ov017_graphics_editor/static_tables.cpp)): entries 106-111 are vtable addresses.

| Entry | Function | Use |
| --- | --- | --- |
| 0, 2-6, 8, 9, 11, 12, 14, 20, 21, 46, 97 | `SelectSourceObject` | the 15 object buttons of the source selector |
| 1 | `OpenAnimationSourceSelector` | |
| 7 | `PressFrameCopyGridOk` | OK of the frame copy grid |
| 13, 16, 24, 30, 52, 98 | `SelectObjectAnimation` | animation buttons |
| 15 | `EnterGraphicsSceneMode` | fade end: the paint screen |
| 19 | `PressCopyAnimationButton` | copy button |
| 23 | `PressRenameAnimationButton` | rename button |
| 25 / 26 | `ShowAnimationCost` / `ResetGraphicsAnimCallback` | animation callbacks of the cost display / frame panel |
| 27 | `OpenFrameCopyOrResize` | back of the copy prompt |
| 28 | `OpenNewAnimationNameEditor` | end of the size cost count |
| 29 | `ReturnToObjectNameEditor` | back to the object name |
| 31 | `RefreshGraphicsView` | cost summary of the size prompt |
| 32 | `OpenFrameResizeScreen` | |
| 33 / 34, 39 | `OpenObjectFrameEditor` / `ClearFlagAndRefresh_021fc49c` | back to the object screen / on to the size picker |
| 35 / 36 / 37 | `FadeToPaintScreen` / `CancelNewAnimationName` / `CommitNewAnimationName` | the new animation's name |
| 38, 59 | `LeaveGraphicsObjectMenuScene` | fade end: leaves the scene |
| 40 / 41 | `CancelObjectName` / `CommitObjectName` | cancel / confirm of the object name |
| 44 / 94 | `CancelAnimationName` / `CommitAnimationName` | cancel / confirm of the animation name |
| 48 | `PressCopyFromObjectButton` | copy from another object |
| 50 | `PressDeleteAnimationButton` | delete button |
| 51 / 70 | `PressSourceSelectorCancel` / `PressSourceSelectorOk` | cancel / OK of the source selector |
| 53 | `CopyAnimationBetweenObjects` | yes of the copy prompt |
| 54, 67 | `OpenFrameCopyGrid` | |
| 55, 60 | `OpenObjectFrameCopyPrompt` | |
| 56 / 57 | `PressResizeBack` / `PressResizeOk` | back / OK of the resize screen |
| 58 | `MoveFrameResizeCursorWithButtons` | per frame on the resize screen |
| 61, 102 | `DrawAnimationCopyCost` | |
| 64 | `PressFrameCopyGridBack` | back of the frame copy grid |
| 65 | `AnimateObjectSizeCost` | per frame after the size OK |
| 66 | `ResetObjectFrameEditor` | fade end: the object screen |
| 69 / 45 | `PressObjectSizeOk` / `PressObjectSizeBack` | OK / back of the size picker |
| 71 | `OpenAnimationNameEditor` | opens the animation name editor |
| 72 / 73 / 74 | `AnimateAnimationDeletion` / `RefreshObjectFramePreview` / `PlaySoundEffect24` | the delete prompt |
| 75 | `SelectAnimationCopyDestination` | |
| 76 / 77 | `PressCopyCancel` / `PressCopyOk` | cancel / OK of a copy inside the object |
| 79 / 80 | `OpenAnimationSourceSelectorAndRefresh` / `StartAnimationSourceSelector` | |
| 82 | `EnterGraphicsSceneMode` | |
| 85 | `AnimateFrameCreationCost` | |
| 89 | `LeaveGraphicsObjectMenu` | leaves the object screen; the setup 021f76dc also gives it to `promptSprite` |
| 90 | `UpdateAnimationPlayer` | the animation player |
| 91, 92 | `DragFrameResizeCursor` | |
| 95 | `BeginObjectFrameCreation` | create button |
| 100 | `SelectFrameCopySource` | animation buttons of the frame copy grid |
| 101 | `CompleteObjectAnimationCopy` | |
| 103 | `UpdateAnimationFrameHighlight` | |
| 104 | `AnimateAnimationCopyCost` | |
| 105 | `PressEditAnimationButton` | edit button |

## Matching notes

Shapes kept because the plain form compiles differently (each was tested):

- Callbacks copied into C++ members go through `MemberCallbackRecord` or
  two-word locals: copying a `GraphicsCallback` makes the C++ compiler emit
  an assignment operator.
- Some arrays are reached from the byte address of the scene object:
  `framePreviewSprites` (`RenderGraphicsSelectionFrames`),
  `previewFrameSprites` (`RenderResizedAnimationFrames`),
  `previewFrameNumbers` (`SetUpAnimationPlayer`, through a `u8 *`
  local; `UpdateAnimationPlayer` as an integer plus 0xC8),
  `objectFrameSprites` (`ResetGraphicsCanvasForAssetType`), `canvas[i]` and
  `colorButtons[i]` (`SwapGraphicsEditorBuffers`, `CheckGraphicsSelectionBytes`,
  `RenderColorButtonIcons`): the member forms fold the offsets differently.
- `UpdateAnimationCostDisplay` stores the digits' `originX` through a pointer to
  the widget's `motion` member (`WidgetMotion`) and reads the game pointer
  through a volatile pointer.
- Active bits: `GRAPHICS_SET_ACTIVE` where a bitfield store compiles in
  another order (selection buttons, `ShowGraphicsStampModeControls`);
  `GRAPHICS_WIDGET_ACTIVE_BYTE` in `RefreshGraphicsCanvasControls`; a byte
  offset for `buttons[24]` in `ShowGraphicsTextModeControls`.
- A `bool` set from a conditional (`BeginObjectFrameCreation`,
  `OpenObjectSizePicker`); repeated tests (`TogglePatternTilingButton`,
  `ShowFramePickerPrompt`, `PopulateObjectAnimationSelector`); a volatile
  re-read of `animation` (`PressCopyAnimationButton`); `x = 0` before the
  row pointer (`FlipSelectionBufferHorizontally`); repeated loops and
  equal branches (`RenderTextStampGlyphs`, `LoadStampSheetAndRenderIcons`,
  `CopyBackgroundUnderObject`); an empty `if` branch
  (`CancelGraphicsSubTool`); `do`-`while` loops over picker widgets and
  `i <= PICKER_CURSOR` (`OpenEditorGridPanel`).
- Digits and the text button use explicit `_s32_div_f` calls and read the
  remainder through `target_020b3f68_pair` where `/` and `%` compile to
  multiplications.
- `ConstructGraphicsEditorScene_021f669c` declares the member constructors
  without parameters, returning int.
- `SetupGraphicsCanvasView` copies callbacks as two-word arrays and indexes
  `canvas[frame][i]` in every statement of its loop.
- Unsigned compares kept as casts (`stampImage.widthTiles`, `toolStep`).
  `UpdateFrameAnimationControls` stores a null C++ pointer to member.
- Globals read through plain addresses where the retail code has no
  relocation (`SetCanvasFrameSprites`, the brush masks, the message bank of
  `ShowObjectNameScreen`); the screen settings `020c94f4` are
  written through byte offsets; the game pointer is read as `021a2d24` +
  0x28B2C in `RefreshObjectSlotIcons` and as `021cb850` or
  `021cad24.game` elsewhere, as each function does.
- Sources that include `ov017_graphics_tool.h` call its helpers with
  `(u8 *)` casts; a second `extern "C"` declaration with `GraphicsEditor *`
  would be an illegal overload.

## Native port notes

The port build (port/build.py) drops the declarations of alias names
(`target_XXXXXXXX_aN`) and renames the calls to the plain name. Sources
that declared a function only under its alias then fail to compile as
C++. The four scene destructors (021df070, 021df994, 021f6b84, 021f6fd0)
and `LoadFrameResizeScreen` (021fe324, whose last call becomes a tail
return) now also declare those functions under their plain names; the
plain `__cxa_vec_cleanup` is variadic because the destructors passed to it have
different types. `UpdateCanvasZoom` and `ClampCanvasScrollAndUpdateArrows`
had lost their `/* NAMES END */` line, which hid their definitions from the
port; it is back. With these, every ov017 function compiles natively
except 61 that the port runs in the interpreter on purpose ("call drops
arguments": a call passes fewer arguments than the callee's definition
has, mostly `RestartControlAnimation` and `PlaceDisplayObject`)
and 4 with pointers to members.

## Open questions

- `021a2c24` = 4 (edit lock): what it locks.
- `isMarioPaint` (picks the sounds of `CancelGraphicsSubTool` and the fades of
  021e6d18 / 021e80e4) and `flag1CDCF` (animates `buttons[1]`, saves an undo
  snapshot on touch, passed to `ShowButtonStateAndPlaySound`): meaning not
  known; both may belong to the lessons.
- `GraphicsEditor.controlC84` / `GraphicsObjectMenu.controlC84`: a control
  of unknown size and role.
- `SetAnimationCallback`'s second argument (0 almost everywhere,
  `UpdateAnimationCostDisplay` passes its own argument).
- The scene scripts that call `ScriptCmdShowGuide` are assumed to be the
  lessons.
