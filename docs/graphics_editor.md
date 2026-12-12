# Graphics editor objects (ov017)

ov017 holds two scene objects:

- **Paint screen** (`GraphicsEditor`, at least 0x23E60 bytes): built by
  `ConstructSceneWidgetArrays` (021de4e0), destroyed by
  `DestructGraphicsEditorScene_021df070`. It edits one picture: the canvas,
  the tools (pencil and shapes, stamps, text), colours, zoom and scrolling,
  undo, the frame picker, and the frames of an object animation.
- **Object screen** (`GraphicsObjectMenu`, at least 0x1B234 bytes): built by
  `ConstructGraphicsEditorScene_021f669c`, destroyed by
  `DestructGraphicsEditorPanel_021f6b84`. Pick an object and one of its four
  animations, set the object size and the frame count, copy animations,
  rename, see the tile cost. `EnterGraphicsSceneMode` opens the paint screen
  (scene 0xB) from here.

Functions 021de4e0-021f662c take the paint screen, 021f669c-021ff8b8 the
object screen. Some take a member object instead: press handlers get the
touched widget as their second argument, and `DrawObjectFrameTilePreview`
takes a widget and a surface.

The types are in
[include/wwdiy/graphics_editor.h](../include/wwdiy/graphics_editor.h). The
canvas surface itself (`CanvasSurface`) and the ITCM canvas routines are in
[include/wwdiy/microgame_engine.h](../include/wwdiy/microgame_engine.h);
`GraphicsSurface` is a copy of its layout, because that header brings
u8/u16 typedefs that clash with the generated sources.

## Where the layouts come from

Both scene destructors free every member in reverse order: widget lists
(0xD8 bytes) each followed by an array of 0x170-byte widgets, button groups
(0xE8) each followed by 0x174-byte buttons, 0x28-byte surfaces, 0x14-byte
images, 0x80-byte canvases, 8-byte sound handles and heap blocks. The
arrays tile the object without gaps, so the header lists every member;
the offset checks prove the sizes add up. Members whose use is not known
keep their offset in the name (`widgetsF358`, `group5124`).

Both scenes share a base: vtables at 0 and 0x38 (the scene's own control,
whose flags byte is 0x58), the scene manager at 0x10, a control at 0xC84,
heap blocks at 0x24C8/0x24CC and sprite parameters at 0x24D0. The paint
screen has a third vtable at 0x23E5C, the object screen at 0x1B230.

## Shared types

| Type | Size | Fields and evidence |
| --- | --- | --- |
| `GraphicsWidget` | 0x170 | +0x14/+0x16 x, y; +0x20 bit 3 visible (`SetControlVisibility`), bit 7 (`SetGraphicsEditorControlsFlag`); +0x21 bit 6 held (press handlers return when clear), bits 4-6 cleared when hidden; +0x24 motion (`UpdateAnimationTimer`, `DestroyMemberAt20`); +0x2C bit 0 `active` (`SetAnimationActive`, probably enables the control); +0xA4 callback (set on a pressed button by `SwitchGraphicsSelectionSlot`, cleared by the callbacks it runs); +0xB4 callback (animation end); +0xBC id (frame or animation number of a picker button; animation buttons are id 0x14 + animation); +0xC0 sound handle; +0xC8 sprite image (`GetSpriteTileNumber`, `SetSpriteAnimationIndex`) |
| `GraphicsWidgetList` | 0xD8 | +0x14/+0x16 x, y: moving it moves the array behind it; +0x2C bit 0 active |
| `GraphicsButton` / `GraphicsButtonGroup` | 0x174 / 0xE8 | A button is a widget plus 4 bytes. The group keeps the chosen index at +0xD6 (`SelectNodeEntry`); the current tool is `toolGroup.selected`. |
| `GraphicsSurface` | 0x28 | `CanvasSurface`: +4 pixels, +8 size in bytes (`UploadSpriteTilesToVram`) |
| `GraphicsCanvas` | 0x80 | Starts with a `GraphicsSurface`; `SetupGraphicsCanvasView` runs `InitCanvasSurface` on it and sets the clip rectangle. |
| `GraphicsSound` | 8 | Sound handle. `PlaySoundEffect` plays an effect; `ApplySpriteOnce` (02005bbc, really "play once") starts a sound unless one plays; `StopSoundHandle_02005be0` stops it. |
| `GraphicsCallback` | 8 | Pointer to member function, copied whole. `target_020bfc00` is the empty one. |

`GRAPHICS_SET_ACTIVE` writes the `active` bit with masks. A bitfield store
compiles the same for constants and byte fields, but in
`ShowGraphicsMainModeControls` the bitfield stores compile in another order;
there the masked form, and for one store a plain byte offset, are kept.

## Globals

| Address | Meaning | Evidence |
| --- | --- | --- |
| `021a2c94` | edit target, `enum GraphicsEditTarget` | `GetGraphicsEditTargetData`: 0/3 background (`GetOffset100`), 1/4 an object animation frame, 2/5 `GetRecordSlotData(game, 021a2c88)`. `ResetGraphicsCanvasForAssetType`: 0 and 2 give a 192x128 canvas, 1 a 64x64 surface with a 16-64 px object, 3-5 a size from `021a2c84` x `021a2bc0` tiles. 3 and 4 copy that region out of a background or object frame (`SetupGraphicsCanvasView`); 5 is named by analogy. |
| `021a2bcc` | object being edited | first index of `GetObjectNameString`, `GetObjectAnimationByte16` |
| `021a2c8c` | animation being edited | second index of the same |
| `021a2c88` | frame being edited | `UpdateFrameIndicator`; indexes `canvas[frame]`. For target 2/5, the record slot index. |
| `021a2c64` / `021a2ba0` | object / animation chosen on the object screen | `EnterGraphicsSceneMode` copies them to `021a2bcc` / `021a2c8c` and sets frame 0 and target 1 |
| `021a2c68` | object screen mode, 0 or 1 | `RefreshSelectedObjectAnimationInfo` stores the object size only in mode 1. *Meaning not known.* |
| `021a2b78` (s16) | probably the colour | selected in the colour group; `IsCanvasPixelDifferentFromColor` compares it with pixel - 1 |
| `021a2bb4` | when set, `IsCanvasPixelDifferentFromColor` always returns 1 | *meaning not known* |
| `020c0b5c` (s16) | tool to start with | `SaveSelectionAndExitScene` stores the tool into it |
| `021a2c24` | edit lock: 0 none, 1 everything, else per item | `IsRecordSlotAvailable` reads the object's lock byte at game + 0xB8FC + object; ov018 uses it for patterns |
| `021cad24` | app state; +0xB2C points at the microgame being edited (021cb850) | `GraphicsAppState` |

Microgame data used here: 15 object records of 0x88 bytes at game + 0xB104;
byte 0 is the size index n ((n + 1) * 16 px square, `GetObjectAnimationByte`),
the animation names (18 bytes) start at +0x1B with a stride of 28;
`GetObjectFrameTileCount` = (n + 1)^2 cells of 16x16 per frame; per-object
lock bytes follow at 0xB8FC.

## Paint screen (`GraphicsEditor`)

### Tools

`toolGroup.selected` (0x2C62) is the tool. 6 is the stamp tool and 7 the
text tool: `ApplyGraphicsEditorToolMode` loads the stamp sheet for 6 and
renders the font glyphs for 7, and prompts, page counters and sub-panels
differ for both (`ShowGraphicsEditorModePrompt`, `DecrementCurrentEditorCounter`,
`OpenEditorSubPanelForMode`). Tool 5 has the shape options (`shapeGroup` at
0x3AFC); tools 0-2 and 9 draw lines while dragging (from the function notes;
not checked in this pass). `previousTool` (0x1CD98) is restored by
`CancelGraphicsSubTool`; `toolStep` (0x1CD94) is nonzero while a tool step
runs and the `ApplyCanvas*Step` functions clear it when the step reports done.

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x2B64` | `soundEffects` | `PlaySoundEffect` |
| `0x2B6C` | `toolSound` | tool sounds (0x2F, 0x32, 0x9E, 0xA1, 0xB6); `StopSoundHandle_021f51c8` |
| `0x2B74` | `strokeSound` | 0xA0 or 0xB0 + mode while dragging |
| `0x2B7C` / `0x2B84` | `canvasScrollSound` / `arrowScrollSound` | 0xA7 started by the scroll buttons and arrows; `ResetButtonAndStopSound` stops the arrow one |
| `0x48F8` | `stampCategoryGroup` | `selected` (0x49CE) is the stamp category |
| `0x654C` | `colorGroup`, 14 buttons | `SelectNodeEntry(colorGroup, 021a2b78)` |
| `0x1DDF4` / `0x1DE10` / `0x1DE28` | `optionPage` / `stampPage` / `textPage` | page buttons change the one of the current tool; `RenderTextStampGlyphs` reads `textPage` |
| `0x1DE38` | `textCharSet` | 0-2, cycled by `CycleGraphicsSubModeButton`, which rebuilds the text panel (021f0d50). *Probably the character set.* |
| `0x1CDB4` / `0x1CDB8` | `subPanelToggle` / `subPanelValue` | copied into the toggle of the tool's sub-panel (0x1DDFC/0x1DE00, 0x1DE18/0x1DE1C, 0x1DE2C/0x1DE30). `CommitGraphicsFrameAndShowPrompt` also writes the toggle as an animation byte (`SetObjectAnimationByte`). *Meaning not known.* |
| `0x2574` | `glyphSurface` | the text tool glyph: `InitCanvasTextCursor` fills it from sprite VRAM, `DrawEditorGlyphWithSprite` copies it back |
| `0x1DDEC` / `0x1DDF0` | `glyphReady` / `glyphVramTarget` | set to 1 and 0x28 (`GRAPHICS_SPRITE_VRAM`, sub engine OBJ) by `InitCanvasTextCursor` |
| `0x1DE50` / `0x1DE52` | `selectionWidth` / `selectionHeight` (s16) | 16x16 for a text glyph |
| `0x1DE54` | `selectionPixels`, 192 x 128 bytes | `FlipSelectionBufferHorizontally` |

### Canvas, undo and frames

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x1CE40` | `canvas[4][2]`, 0x80 each | `[frame][canvasBuffer]` is drawn on. `SaveCanvasUndoSnapshot` (once per action, `undoSaved` 0x1CDA2) copies the current surface of each frame over the other one and switches `canvasBuffer` (0x1DD40), so the other keeps the state before the action. |
| `0x1DB40` | `frameBackups[4]` | `SaveFrameBuffersToBackup` / `RestoreFrameBuffersFromBackup` |
| `0x1CDD4` / `0x1CE04` | tile layers per frame (0xC each) | show `canvas1D240[frame]` / `canvas1D440[frame]` (`ResetGraphicsCanvasForAssetType`); refreshed with `GetSpriteTileOffsetForEngine` |
| `0x1CD90` | `objectSize` | 0-3: canvas 16, 32, 48, 64 px in a 64x64 surface |
| `0x1CD9C` / `0x1CD9D` | `subEdit` / `subEditLarge` | a 16x16 (zoom 8) or 64x64 (zoom 2) piece edited on its own canvas; `ExitGraphicsZoomedEditMode` leaves it. *Names are a guess from the canvas sizes.* |
| `0x1CD9E` | `canvasChanged` | set by the flip buttons, frame steps and selection buttons; probably "needs saving" |
| `0x1DD54`-`0x1DD68` | canvas width/height, image width/height, scroll x/y | `SetupGraphicsCanvasView`; the image is centred in the surface; scroll is the canvas pixel at the view centre |
| `0x1DD44` / `0x1DD48` | `viewX` / `viewY` | canvas centre on screen relative to (128, 96) |
| `0x1DD84` | `zoom` | screen pixels per canvas pixel; `DivideRowOffsetX` = (scrollX * zoom + x) / zoom |
| `0x1DD98` | `zoomScale` | zoom << 12 |
| `0x1DD90` / `0x1DD94` | zoom limits | compared with `zoom` to pick the zoom button animations. *Which is min and which max is not checked; left as padding.* |
| `0x1DDDC` / `0x1DDE0` | `viewMaxWidth` / `viewMaxHeight` | 0xC0 / 0x80 or 0x80 / 0x80 |
| `0x1DD74` / `0x1DD78` | `scrollDirX` / `scrollDirY` | set by `StartCanvasScroll*`, cleared by the callbacks that follow them |
| `0x1DDE4` / `0x1DDE8` | `arrowDirX` / `arrowDirY` | -1/+1 from `StartScrollArrow*`, cleared by `ResetButtonAndStopSound` |

### Widgets

| Offset | Member | Evidence |
| --- | --- | --- |
| `0x8F28` | `buttons[32]` | main controls; the mode functions set their active bits. [25] goes to `HandleGraphicsToolOptionButton`. |
| `0xBD28` / `0xBE00` | `frameList`, `frameWidgets[18]` | [1] animation name, [2] current frame, [3] marker at x 0xB2 + frame * 12, [4] frame count - 1, [12]/[13] frame step buttons (shown with 2+ frames) |
| `0xE5A8` | `slidePanel` | `FadeOutScreen_021e46d4` / `FadeInScreen_021e46fc` slide it to y -32 and back |
| `0x14A18` / `0x14AF0` | `pickerList`, `pickerWidgets[37]` | frame picker: [32] cursor, [33] mark (animation 2 on the frame being edited), [35]/[36] name widgets |
| `0x1A6C0` | `pickerFrames[4]` | one per frame; `SelectFramePickerFrame` ignores hidden ones |
| `0x1CDBC` / `0x1CDC0` | `pickerAnimation` / `pickerFrame` | picked in the frame picker; -1 clears the animation |
| `0xD8B8` | `widgetsD8B8[9]` | [3] sprite tiles of the text glyph, [4] cleared by `CancelGraphicsSubTool`, [7] shows `subEditLarge` |
| `0x1BE28` | `gridControl`, callback at 0x1BEDC | shown by `OpenEditorObjectGridPanel_021ebf90` |
| `0x58` bit 7 | `GRAPHICS_SCENE_BUSY` | set when a panel animation starts, cleared in its end callback (`ResetAnimationAndClearSceneFlag_021eec68`). Probably blocks input. |

## Object screen (`GraphicsObjectMenu`)

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x2668` | `soundEffects` | `PlaySoundEffect24` |
| `0x2670` | `sound2670` | stopped by `StopAndPlaySoundIfFlagged` |
| `0x8F50` | `slidePanel` | `FadeOutScreen_021f7604` / `FadeInScreen_021f762c` |
| `0x9EC8` | `framePanel` | `SetFrameEditorPanelCallback` places it at (0x48, y) |
| `0xA9F0` | `digits[4]` | [1] ones, [2] tens, [3] hundreds; `SetObjectCapacitySprite_021ff348` (animations 0xA9 + digit) and `SetFrameCopySprite_021ff414` (0xB3 + digit) hide leading zeros |
| `0xF108` | `sizeIcon` | animation = `objectSize` |
| `0xF88C` | `promptCallback` | callback of the control at 0xF7D8 |
| `0xFBC0` | `objectSize` (s8) | `GetObjectAnimationByte(game, object)`, 0 in screen mode 0 |
| `0xFBCC` | `frameCost` | `GetObjectFrameTileCount`; `RefreshGraphicsView` shows free tiles minus it |
| `0xFBD0` | `animation` | chosen animation, -1 for none; `RefreshObjectFramePreview` shows free tiles plus its `GetObjectAnimationCapacity` |

`DrawObjectTileCostSummary(menu, spend, n)` draws the free object tiles, n
and the result: free - n when `spend` is set, free + n otherwise.

## Odd shapes kept for matching

- Digits and the text button animation use explicit `_s32_div_f` calls and
  read the remainder through `target_020b3f68_pair`: `/` and `%` by a
  constant compile to multiplications.
- `CancelGraphicsSubTool` keeps an empty `if` branch: `tool == 6 || tool
  == 7` compiles to a range check.
- Loops over two picker widgets stay `do`-`while`: a `for` loop compiles
  differently.

## Renames proposed

In the renames file of this pass: `DivideRowOffsetX/Y` to
`ViewToCanvasX/Y`, `GetClampedRowOffsetX/Y` to `GetClampedCanvasX/Y`,
`GetGraphicsToolPaletteOffset` to `GetCanvasClearColor`,
`IsRecordSlotAvailable` to `IsObjectEditLocked` (it returns 1 when locked),
the four `FadeOut/InScreen_*` (they slide a list, no fade), `ApplySpriteOnce`
to `PlaySoundOnce`, `GetObjectAnimationByte` to `GetObjectSize`, and names
for the globals above.
