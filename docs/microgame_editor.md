# Microgame editor scene (ov019)

ov019 is the microgame editor: objects and their art, animation frames,
rules (conditions and actions), win conditions, the preview player and the
lessons. All of it is one scene object, about 0x5FEE0 bytes, built by
`ConstructMicrogameEditorScene` (`021de4e0`). That constructor gives the
whole layout: it constructs every panel, control array and sprite in order.

The struct is `MicrogameEditor` in
[include/wwdiy/microgame_editor.h](../include/wwdiy/microgame_editor.h).
Saved game data (`SavedRule`, `SavedRules`, `GAME_RULES`) and the engine
(`MicrogameRuntime`) are in [include/wwdiy/microgame.h](../include/wwdiy/microgame.h).
[include/wwdiy/rule_editor.h](../include/wwdiy/rule_editor.h) holds byte-offset
accessors for two C++ sources (`MoveEditorRuleEarlier`/`Later`); it includes
the new header and uses its state names.

Members the constructor builds but whose purpose is not yet known are named
after their offset (`panel1B518`, `controls16898`). Rename them in the header
and in every source that uses them when their purpose is found.

## Controls

The scene is made of three kinds of control. They share a prefix, so the
same offsets mean the same thing in all of them.

| Offset | Field | Evidence |
| --- | --- | --- |
| `+0x14` / `+0x16` | `x`, `y` (s16), relative to the parent | `GetAbsoluteX` returns x + originX |
| `+0x20` | `flags`. Bit 3 (`CONTROL_VISIBLE`) is written by `SetControlVisibility`. Bit 7 (`CONTROL_BUSY`) is used on the scene's own control. | `SetControlVisibility`, `ToggleEditorFlagBit` |
| `+0x21` | `touchState`. Bit 6 (`CONTROL_HELD`) is probably "held by the stylus". `SetControlVisibility` clears bits 4-6 when hiding. | Release and scroll handlers return early when it is clear |
| `+0x24` | animation timer (`UpdateAnimationTimer`) | `ResetEditorControlCallbacks` |
| `+0x2C` | `inputFlags`. Bit 0 (`CONTROL_ENABLED`) probably means "accepts touches". | Set for every list control by `InvalidateEditorListItems`, cleared on the action highlight controls |
| `+0x38` / `+0x3A` | `originX`, `originY`: the parent's absolute position | `GetAbsoluteX/Y`, the scroll functions |
| `+0x5C` | `onTouch` callback (8-byte member pointer) | Cleared with `data_020bfc00` when a panel closes |
| `+0xB4` | `onFinish` callback, probably run when the control's animation ends | `MoveEditorRuleEarlier` sets the scene's one before `RestartControlAnimation` |

- **EditorPanel** (0xD8 bytes, `ConstructMenuControlBaseB`): heads a group of
  controls. Each panel in the scene is followed by its control array.
- **EditorControl** (0x170 bytes, `ConstructWidgetList_02011758`): buttons,
  labels and cursors. `+0x52` and `+0x56` (s16) are added together as the top
  of a scroll bar (`SetEditorListScrollFromTouchA`).
- **EditorSprite** (0x118 bytes, `InitSceneSprite`): object and art previews.
  `+0xE4` is probably the art shown (the art preview's is read as 0xEBCC).

Bit tests on these flags often have to stay in the shift form
`(u32)(flags << 28) >> 31`, because `flags & CONTROL_VISIBLE` compiles to a
different instruction. Sets and clears can use the masks.

## Scene fields

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x10` | `sceneManager` | `RequestSceneMode(sceneManager, 6)`, `SetSceneDirtyFlag` |
| `0x38` | `control`, the scene's own control (second vtable `0220c164`) | `control.flags` at 0x58 gets `CONTROL_BUSY` while a panel transition runs (`HandleEditorSubpanelCloseButton`, `BeginEditorPanelReturnTransition`) and loses it when the panel is redrawn (`RefreshEditorModePanelA`, `DrawMenuRowsForCurrentMode`). `control.onFinish` (0xEC) is the next step. |
| `0x24C0` | `idleTimer` | `ResetEditorIdleTimer` |
| `0x24C8` | `words24C8[8]`, cleared by the constructor | The destructor frees `[0]` |
| `0x28E8` | `tilemaps[12]`, 0x14 bytes each | `[2]` is copied to the sub screen, `[4]` and `[8]` loaded onto the main screen |
| `0x29D8` | `soundEffects` (sound-effect player) | `PlaySoundEffect(editor->soundEffects, 0xD9)` for a button press, `0xDA` for a release |
| `0x29E0`, `0x29E8` | `sound29E0`, `sound29E8` (sound handles) | `0x29E0` is stopped whenever a set-up panel closes |
| `0x2AC8` | `controls2AC8[30]`, probably the toolbar | See the header for the indexes seen. `[20]`/`[21]` move the selected win condition earlier/later. |
| `0x6E98` | `topBar` and `topBarButtons[6]` | Slides to y 0 / y -32 (`FadeInScreen_021e0738` / `FadeOutScreen_021e0710`) |
| `0x7BC8` | `firstTabPanel` | Visible only while `tab` is 0 |
| `0xAAD0` | `objectButtons[32]`; `[1 + slot]` shows object slot `slot` | `DrawAllObjectSlotPreviews` |
| `0xD8D0` | `objectInfoPanel`, `objectInfoControls[12]` | `[2]` shows the art name (`DrawObjectAnimationName`) |
| `0xEAE8` | `artPreview` sprite | `SetObjectAnimationPreviewParams` |
| `0x11C80`, `0x12768` | `listPanelA` / `listPanelB` and their controls [7] / [22] | Placed at the list scroll anchor (`SetEditorScrollToControlPosition`) |
| `0x148B8` | `ruleButtons[8]`; `[rule - 1]` per rule, `[6]` the cursor | `MoveEditorRuleEarlier` |
| `0x15438` | `ruleItemPanel`, `ruleItemButtons[13]`; `[12]` is the cursor | `RefreshEditorListEntryButtons` |
| `0x18070` | `artPanel`, `artSlotPreviews[4]`, `artButtons[33]` | `GetEditorModePanel` returns it in state 0 |
| `0x1F428` | `dragCursor` sprite | `ToggleEditorFlagBit` toggles its visibility |
| `0x2B730` | `state` (`EditorStateMachine`, see below) | |
| `0x2B744` | `tab`, 0 or 1 | `SelectFirstEditorTab`, `SelectSecondEditorTab` |
| `0x2B748` | `playbackSpeed`, 0-2, starts at 1 | Index into `022089c4` |
| `0x2B74D` | `objectOrder[15]` | |
| `0x2B765` | `cursorShown` | `SetEditorFlagAndResetCursor` also puts `stageDisplay.cursorX/Y` at -1 |
| `0x2B768` | `object`, the selected object (-1 for none) | |
| `0x2B76C` | `rule`, the selected rule, or the win-condition group | |
| `0x2B770` | `editingRule` (`SavedRule`): copy of the rule being edited | `CopyCurrentEditorCellData` writes it back into the game; `StartEditorObjectMotionPreview` reads its actions |
| `0x2B7E8` / `0x2B7EC` | `conditionIndex` / `actionIndex` | `HandleEditorSubpanelCloseButton` steps them; `conditionIndex` also indexes `editingWinGroup` |
| `0x2B7F0` / `0x2B7F2` | `conditionChanged` (probably) / `actionChanged` | `actionChanged` is set when an action argument changes (`CommitEditorActionChanges`) |
| `0x2B7F4` | `previewSpeed`, starts at 4 | `SubmitMicrogameObjectPosition` |
| `0x2B7F8` | `option`, starts at 2 | Picks the option tilemap (`LoadEditorOptionTilemap`) |
| `0x2B800` | `savedArea[4]`, probably left, top, right, bottom; starts as (96, 64, 96, 64) | |
| `0x2B808` | `item`, the selected rule item (0-5 conditions, 6-11 actions) | rule_editor.h `selectedItem` |
| `0x2B814` / `0x2B818` | `chosenObject` (-1 for none) / `chosenArt` | Object and art picked for an argument; `DrawObjectAnimationName` |
| `0x2B81C` | `angle`, the direction `previewX/Y` move in | |
| `0x2B82C` | `motionPreview` (u8): a motion preview is placed | |
| `0x2B82E` | `areaLeft`, `areaTop`, `areaRight`, `areaBottom` (s16) | `PlaceMicrogameObjectAndUpdate` |
| `0x2B840` / `0x2B844` | `previewX` / `previewY`, 20.12 | Position of sprite `0xF5B8` |
| `0x2B848` | `editingWinGroup` (`SavedWinConditionGroup`) | `CopyCurrentEditorCellData` writes it back into the game |
| `0x2B850`-`0x2B870` | the scrolling list (see below) | |
| `0x2B978` | `tileGraphics[3]`, 12 bytes each | `DrawTileGraphicToLayers` |
| `0x2B99C` | `runtime` (`MicrogameRuntime`) | The preview. `0x53138` = `runtime.random`. |
| `0x5DB80` / `0x5ED08` | `stageDisplay` / `ruleDisplay` (`EditorDisplay`, 0x1188 bytes) | `runtime.display` points at one or the other. Each has `sprites[15]` at +0x18 and a cursor at +0x1180. |
| `0x5FE90` | `textBuffer` | `InitTextStringBuffer` |

### The list scroll

All in tile rows of 8 pixels.

| Offset | Field | Meaning |
| --- | --- | --- |
| `0x2B850` | `savedListScroll` | Copied back into `listScrollTarget` by other sources |
| `0x2B858` | `listScroll` | Row shown. `RefreshEditorModePanelA` keeps it across a redraw. |
| `0x2B85C` | `listScrollTarget` | Row asked for |
| `0x2B860` | `listRows` | Total rows |
| `0x2B864` / `0x2B868` | `listRowOffset` / `listVisibleRows` | Tiles are loaded from `listScroll + listRowOffset`, `listVisibleRows` rows |
| `0x2B86C` / `0x2B870` | `scrollDragStart` / `scrollTrackLength` | Dragging the bar sets target = start + maxScroll x (touch y - bar top) / length |

`GetEditorRemainingSpace` returns the largest scroll:
`listRows - (listRowOffset + listVisibleRows)`.

## States

`state` is an `EditorStateMachine` (`ClearFiveWords`, `AdvanceSequenceCounter`
at `02001c50`): current, next (-1 for none), frames, time, previous time. Code
sets `state.next` and calls `AdvanceSequenceCounter(&editor->state, 0)`,
which switches at once.

`GetEditorModePanel` maps every state to its panel, and
`ActivateEditorPanelForMode` lays each one out. Named states:

| Value | Name | Evidence |
| --- | --- | --- |
| 0 | `EDITOR_TOP` | Probably the object view: `GetEditorModePanel` gives `artPanel`. Backing out of an unused new rule (state 12) leads here. |
| 1 | `EDITOR_OBJECT_RULE` | The rules of the selected object |
| 13 | `EDITOR_RULE_ITEM` | The conditions and actions of a rule |
| 14 / 30 / 66 | `EDITOR_PICK_CONDITION` / `_ACTION` / `_WIN_CONDITION` | Probably the grid of kinds. Cancelling a set-up returns here (`CancelEditorChoiceStep`). |
| 28 / 63 / 68 | `EDITOR_EDIT_CONDITION` / `_ACTION` / `_WIN_CONDITION` | The set-up panel. Closing it steps `conditionIndex` or `actionIndex`. Backing out goes to state 1 (or 64 for a win condition). |
| 64 | `EDITOR_WIN_GROUP` | The win-condition groups (`EnterEditorState40AndLoadGraphics`) |
| 65 | `EDITOR_WIN_CONDITION` | The conditions of one group |

States 9, 45 and 51 read a 3-bit field of the action being edited at bits
10, 15 and 12 (`StartEditorObjectMotionPreview`). They are probably the
movement actions. State 12 is probably the start of a new rule.

## Globals and constants

| Name | Meaning |
| --- | --- |
| `data_021a2c24` | Edit permission, shared with the music editor: 0 everything can be edited, 1 nothing, `EDIT_SESSION_LESSON` (4) a lesson. In a lesson the lesson's rule bits decide what is locked. |
| `data_021cad24 + 0xB2C` | Pointer to the game being edited (the same word as `CurrentGame`, `021cb850`). Sources that address it from `021cad24` must keep doing so (relocation), so they use a local `EDITED_GAME` macro. |
| `data_021b5d24` / `data_021c5d24` | The edited game data / a pointer to another copy, probably the one the editor was opened with. `LoadMicrogameArchiveEntry_021e0270` and `CopyObjectRuleActionToSave` copy a rule or action from that copy back. |
| `data_020bfc00` | The empty member callback |
| `data_020c94f4` | Background layer settings. Main-screen scroll at 0xB4/0xB8 and 0xCC/0xD0, sub-screen at 0x1DC/0x1E0 and 0x1F4/0x1F8. |
| game byte `0xE615` (`GAME_LOCKED`, local name) | Nonzero locks every rule part (the lock tests near `022064a0`). Proposed for microgame.h. |

The lock tests (`IsEditorFeatureUnlocked*`, `022063dc`-`022065a0`) return 1
when a part may **not** be edited, despite their names.

## Matching notes

- Loops over control arrays keep the generated shape: an element pointer,
  then the counter step between the load and the store. A plain `for` loop
  allocates registers differently (`ClearEditorControlsDirtyFlag`).
- Division by name: `_s32_div_f(a, b)` must stay a call, because the names
  block maps it to its retail address and `/` would use the compiler's own
  symbol.
- `rule_editor.h` keeps byte-offset accessors: going through
  `MicrogameEditor` changes the register allocation of `MoveEditorRuleEarlier`.
- `MemCopyAsm` (`020956d8`) is (source, destination, size), like the SDK's
  `MI_CpuCopy8`: it reads bytes through r0 and stores halfwords through r1,
  merging the odd byte at either end. So `CopyCurrentEditorCellData` and
  `CountUsedEditorObjectSlots` write the editor's copies into the game; they
  do not load them.
