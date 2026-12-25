# Music editor (ov018)

## Overview

ov018 is the music editor. It holds two large scene objects and two
helper objects that both scenes (or one of them) embed:

- **Note editor** (`NoteEditor`, 0x3054C bytes): edits one pattern on the
  score grid, with the keyboard, the rhythm view, track settings,
  copy/paste, undo, the microphone tool and the song generator. Functions
  below `021ec4d4` mostly take it.
- **Arrangement scene** (`ArrangementScene`, 0x22460 bytes): built by
  `ConstructSongArrangementScene` (`021ec4d4`). It edits the song: the
  order of the 24 patterns, the song length, tempo, playback with a
  scrolling beat strip, undo, and the instrument, volume and pan pickers
  that apply one track's setting to every pattern. Functions from
  `021ec4d4` to about `021f7a00` mostly take it.
- **Instrument picker** (`MusicInstrumentPicker`, 0x828C bytes): the
  instrument / drum kit page, embedded in both scenes (functions
  `021de4fc`-`021e01e4`).
- **Song generator** (`SongGeneratorPanel`, 0x3590 bytes): the note
  editor's member at 0x2CFB4 (functions `021f7b48`-`021fb000`): three
  option prompts and the composer that fills a pattern.

The types are in [include/wwdiy/music_editor.h](../include/wwdiy/music_editor.h).
Song data types are in [include/wwdiy/music.h](../include/wwdiy/music.h),
and the byte layout is in [diy_music_format.md](diy_music_format.md).
Names with an offset in them (`widgets314C`, `listA834`) are members whose
use is not known yet; pads are named after their start offset, and
`MUSIC_EDITOR_FIELD` checks each named field's offset at compile time.

## Where the layouts come from

The member objects of both scenes come from their destructors
(`DestructSoundEditorScene` 021e0aec, `DestructSongArrangementScene`
021ec908) and the arrangement constructor (`ConstructSongArrangementScene`
021ec4d4). Each destructor frees, in reverse order: widget lists (0xD8
bytes) each followed by an array of 0x170-byte widgets, 0x14-byte images,
8-byte sound handles, the instrument picker and a few panels. The two
scenes share a base class up to about 0x24D8 (vtables at 0 and 0x38, scene
manager at 0x10, flags at 0x58, resource handles at 0x24C8). The song
generator's layout comes from its constructor `InitializeSongGenerator`
and `SetUpSongGeneratorControls`.

## Shared types

| Type | Size | Fields and evidence |
| --- | --- | --- |
| `MusicWidget` | 0x170 | +0x04 `layout`, the `ArrangementLayout` record it was attached with (`SetUpSongGeneratorControls` reads its animation); +0x0C time (20.12 fixed point, `AnimateTilemapRevealStep`); +0x10 touch left (the grid and keyboard touch handlers subtract it from the touch x); +0x12 touch top (`GetTouchYInMusicWidget`); +0x14/+0x16 x, y; +0x1E touch id; +0x20 flags, bit 7 probably hidden; +0x21 bit 4 busy, bit 6 held (touch handlers act only while set); +0x24 motion object (`MusicMotion`, to 0x40); +0x2C motionFlags (bit 0 enables buttons and marks the sound sub panel open, bit 2 set next to animation resets); +0x38/+0x3A motionX/motionY (the motion's own x, y); +0x40 drawFlags bit 0 (set by `SetAllNoteControlsDirtyFlag`, cleared by `RedrawScoreGridAndHideNotes`, probably "drawn"; the picker clears it on the chosen group's tab); callbacks at +0x5C, +0x64, +0x6C (play buttons), +0x74, +0x7C, +0x84, +0xA4, +0xB4; +0xBC value of a selector widget (picker group, instrument item, volume/pan option, keyboard note, generator option cursor); +0xC8 sprite image object (words +0xF4 and +0xFC used; +0xDE `priority`, *probably a draw priority* 0-3: the arrangement drags set 3 on the other bars, 0 on the dragged one, 1-2 on buttons, cursor, playhead and markers, and a drop sets 0 again; +0x140 `animation`, the image's animation index); +0x164 tile:12 / palette:4 (`DragArrangementPattern` also clears bits 10-11 of this halfword on the dragged bar); +0x16E `animationOffset`, added to animation numbers (probably a colour variant) |
| `MusicMotion` | 0x1C | View of the motion object at widget +0x24: +0 time (handlers wait for <= 0), +0x14/+0x16 x, y. Used where code takes the motion's address and writes through it. |
| `MusicWidgetList` | 0xD8 | +0x0C time (the picker sets `list380.time` to -0x1E000); +0x14/+0x16 x, y (moves the whole array: the score scroll is the x of the note sprite list); +0x20 flags; +0x58 owner (the generator sets its lists' owner to the panel); callbacks at +0x5C and +0xB4 as in widgets |
| `ArrangementLayout` | 0x40 | Widget layout record (`AttachSpriteWidgetToVector` attaches each widget of an array to one record of a table): halfwords +0 (16), +2 x, +4 y, +8 animation. Tables: `0220B5DC` (arrangement `widgets`), `0220AD1C` (`songSettings`), `0220B29C` / `0220B39C` / `0220AE9C` / `0220B09C` (picker panel), `0220C634` etc. (generator). |
| `MusicButton` / `MusicButtonGroup` | 0x174 / 0xE8 | Buttons start like a widget. The group has flags at +0x20 and motionFlags at +0x2C as in widgets and keeps the chosen index at +0xD6: the note editor's tool is `toolGroup.selected`. |
| `MusicMenuControl` | 0xD8 | The picker's base (`ConstructDisplayContainer`): +0 vtable, +0x20 flags, +0x58 owner (receiver of the picker callbacks), +0xC0 sound effect player |
| `MusicImage` | 0x14 | +4 data, +8 u16 size (`CopyGraphicsDataToVram`) |
| `MusicListControl` | 0xC0 | The list controls built by `ConstructListControl` (note editor 0x21C0C, 0x21CD4, 0x22B34; arrangement 0x1BC84): +0x20 flags (bit 7 set and cleared with the panel flags), +0xB4 callback (set before `ShowControlWithParams`). The note editor keeps them as byte arrays, so code casts them. 0x21C0C is passed to the grid drag handler `021e8754` where the grid touch handlers take the touched control, so it is probably the score grid's touch control. |
| `MusicParticle` | 0x18C | A widget that flies by itself (`AdvanceWidgetMotion`): x, y, speed, acceleration, angle, angular speed and angular acceleration at +0x170 to +0x188, 20.12 fixed point. The note editor's six at 0x221EC fly out when microphone recording starts, three on each screen, the second three a screen height lower, so they seem to fly from one screen into the other (`UpdateNoteEditorFrame`); `HideOffscreenParticles` hides those with y <= -32 px. |
| `MusicSound` | 8 | Sound handle (`DestructSoundPlayer`) |
| `MusicCallback` | 8 | Member-function pointer, copied whole from tables such as the empty callback at `020bfc00`: word[0] function, word[1] encoded `this` adjustment (`MemberCallbackRecord`). Handlers from the tables at `02207820` (note editor) and `0220A244` (arrangement) get 112 subtracted from word[1]; the C++ sources produce the same with `static_cast` to a member pointer of the base at 0x38, so the tables probably hold scene member functions. The generator calls its callbacks on its parent as `(parent->*callback)(panel)`. |
| `MusicTiming` | 0x1C | +4 option, +8 BPM, +0xC step (negative during the mic count-in), +0x14 position (0x7800 per step), +0x18 step reached |

## Note editor

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x10` | `sceneManager` | `RequestSceneMode`, `SetSceneDirtyFlag` |
| `0x58` | `flags58` bit 7 | Cleared when a widget animation ends |
| `0x94`, `0xEC` | callbacks | Cleared by `OpenSongGenerator`, `RestoreScoreScreenGraphics` |
| `0xC84` | `object0C84` | Base class; its animation is turned on and off |
| `0x24C4` | `flag24C4` | Cleared by `ResetSoundPanelVisibility`, which then shows widgets314C[1] |
| `0x24C8`-`0x24D4` | palette/texture handles and files | `LoadAndRegister*File`, `FreeHeapLocked`; the texture file is also the animation table |
| `0x24D8` | `handles24D8[2]` | Two more heap blocks freed by `ReleaseSoundEditorResources_021e47a4` |
| `0x24E8` | `images[13]` | `ConstructSceneControlBase`; [0]/[1] prompt frames, [3]/[6] melodic score backgrounds, [4]/[7] rhythm ones, [9]/[10] grid tilemaps, [11] reveal animation tiles (also redrawn for the microphone tool) |
| `0x25EC` / `0x26D4` | `toolGroup` / 4 tool buttons | `toolGroup.selected` at 0x26C2: 0 draw, 1 erase, 2 select, 3 microphone (`enum NoteTool`). Bit 0 of the buttons' motionFlags enables them. |
| `0x314C` | `widgets314C[13]` | [1] active only while `flag2B779` is 0, animation = `flag2B778` (`SetSoundPanelButtonState`); [3]-[5] the track settings sprites (instrument icon [3], volume [4], pan [5]); [8] the score page button (`UpdateScorePageButton`: animation 0 and handler 28 on the first page, 1 and 107 on the last); [9] the undo button (animation 0xAF once undo is available, 0xB0 after an undo); [10]-[12] the selection panel buttons (placed at y = 32 when a selection is made; bit 0 of motionFlags enables them) |
| `0x44D4` | `widgets44D4[4]` | [1] probably the play button (the stop handler resets it); [3] hidden while a prompt is open |
| `0x4B6C` | `panelWidgets[5]` | Bit 0 of motionFlags of [0]-[2]: sub panel open (`ToggleSoundSubPanel`); [3].busy blocks the toggle; [0].held (bit 6 of 0x4B8D) blocks score touches; [2] moves to y = (track + shift) * 13 - 12; [3].image the panel icon; [4].image is the track icon (animation 0x114 + 3 * track) |
| `0x529C` | `list529C` | Slid to y = -32 and back to 0 |
| `0x613C` / `0x6214` | `overviewList` / `overview[54]` | The pattern overview: [1] the track selector (slides to y = track * 24), [2] the overview playhead (frame 0/3/6 when stopped, +1 when playing; bit 2 of motionFlags while stopped or paused), [44]-[48] hidden on stop and on a track change, [49] the track indicator (`UpdateTrackIndicatorSprite`: animation 0xAB at y = 58 + 24 * track, or 0x99 at y = 0x72), [51] the selection highlight (animation 154 + width in steps, half scale), [52] the selected tool's icon (`HideControlAndSetEntryAnimation_021e96cc`, from the 64-byte records at `021FB3A0`); [52]/[53] hidden while the pattern is locked |
| `0xAFB4` / `0xB08C` | note sprite list / `noteSprites[128]` | List x is the score scroll (120 - first visible step * 12). Index step + row * 32. |
| `0x16964`, `0x1BB3C`, `0x1D034` | beat widgets [8], drum icons [14], keys [25] | Each after its list |
| `0x1A3BC`-`0x1BA64` | microphone tool controls | list1A3BC shown while stopped; list1A774, widgets1A84C and widgets1AC04[0] while recording; widgets1A84C[1].imageFC the tempo ratio |
| `0x1CF5C` / `0x1F424` | keyboard list / `flyingNotesList` + `flyingNotes[10]` | `StartAnimatedSoundNotes` hides the keyboard and shows the ten flying notes, which appear at random points and then fly to x 12, y from the table at `021FB10A` (150, 138, ... 18) |
| `0x2035C` / `0x20FB4` | `volumePicker` / `panPicker` (each after its list) | Options at [2 + index], cursor at [7]. The volume picker's [0] shows animation `02208398[4]` + volume and [1] (hidden at volume 0) `02208398[36]` + volume - 1 (`RefreshTrackVolumeSprite`); the pan picker's [1] takes the chosen option's x. `AnimateTrackSliderTowardValue` walks a pan figure 2 px per call toward `panPicker[2 + pan]`: animations 0x7A/0x7B idle, 0x7C/0x7D idle while playing, 0x7E/0x7F walking, 0x80/0x81 walking while playing (even facing left, odd right) |
| `0x21C0C`, `0x22B34` | list controls (`MusicListControl`) | 0x21C0C probably the grid's touch control (see `MusicListControl`); 0x22B34 is shown with table callback 135 (`StopPlaybackAndShowControl`, after sound 0xAE) or 65 (`ShowSoundEditorControl_021e77e4`), both of which stop sequence players 11-15 |
| `0x21D9C` | `noteLabel` | Note label shown over the sprite being drawn: animation 0x124 + (note + 7) % 12; hidden when the touch ends or the note scrolls out |
| `0x221EC` | `particles[2][3]` (`MusicParticle`) | Started by the frame update when microphone recording starts |
| `0x2347C` / `0x23484` / `0x2348C` | sound effects / `sound23484` / track sounds [5] | `PlaySoundEffect`; the destructor frees track sounds [0]-[3] as an array |
| `0x234B4` | `picker` | `MusicInstrumentPicker`; `picker.track` at 0x2B724 |
| `0x2B740` | `playState` | 0 after `StopSongPlayback`, 1 after composing; `OpenSongGenerator` tests for 1 or 2. The playback buttons set 0 (stop), 1 (play, resume) and 2 (probably pause). |
| `0x2B744` | `selectState` | 1 stretching, 2 selected, 3 moving, 4 cleared (`enum NoteSelectState`) |
| `0x2B748` | `savedTool` (short) | `SelectSoundPanelEntry_021e50c4` selects this tool again; probably the tool used before |
| `0x2B74C` | `firstVisibleStep` | 16 steps visible, 12 px each |
| `0x2B750` | `value2B750` | Only cleared by the constructor so far |
| `0x2B754` / `0x2B758` | `drawStep` / `drawSprite` | -1 for none |
| `0x2B75C` | `lastTouchedNote` | |
| `0x2B760` / `0x2B761` | `undoAvailable` / `undone` | Undo for the note editor. `SaveUndoPattern` saves backups[0] before each edit; `MarkNoteEditorEdited` runs after it, sets `undoAvailable` (and lights the undo button widgets314C[9]) and clears `undone`. The undo button (`AnimateUndoButton`, then `HandleNoteEditorUndoButton`) flips `undone`: when set, the pattern goes to backups[1] and backups[0] is restored (undo, sound 15); when clear, backups[1] is restored (redo, sound 16). While `undoAvailable` is 0 the button only plays its press animation. |
| `0x2B762` | `editPending` | Set by `ShowTrackSelectionControls`; `RevertPendingScoreEdit` then copies backups[3] over backups[0]. Read unsigned. |
| `0x2B764` | `blinkTime` | `UpdateNoteEditorFrame` adds the frame time, wraps at 0x1E000 (30 frames) and shows `drawSprite` while it is <= 0xA000; drawing a drum resets it |
| `0x2B768` / `0x2B769` | `blendLevel` / `blendStep` | *Probably a blend weight* 0-12 that the frame update moves by `blendStep` and writes, with 16 minus it, to `gScreens` +0x124/+0x128. `UpdateScoreBlendStep` sets the step to 1 while a selection is made, moved or shown or a note is drawn, else -1. Together with the window that `ConfigureScoreWindow` sets over the selection this probably dims the rest of the score. |
| `0x2B76C` | `pickerValue` | Instrument, volume or pan chosen |
| `0x2B770` | `eraseBackedUp` | Set once `SaveUndoPattern` (undo point) ran during an erase stroke; the touch release then calls `MarkNoteEditorEdited` and clears it. Read unsigned. |
| `0x2B771` | `gridTouched` | Set by the grid touch handler, which ignores repeats until the release (`HandleScoreTouchRelease`) clears it. Read unsigned. |
| `0x2B774` | `trackListShift` | Track = touched row - shift; panel list y = 70 - 13 * shift; set to 1 when a selection is made, reset to 0 when a panel closes or the selection is dropped |
| `0x2B778` | `flag2B778` | `ShowSoundEditorPromptWindow` opens its prompt only while it is 0. Read unsigned. |
| `0x2B779` | `flag2B779` | widgets314C[1] is active only while it is 0 |
| `0x2B77A` | reference song (header + 2 patterns) | `LoadSoundPatternPreview` copies them from a microgame record (song at +0xB95A); `CompareTrackPhrase` compares a half of a track with the edited pattern |
| `0x2B9A9` | `backups[4]` | [0] and [1] saved and restored by `SaveUndoPattern*` / `CopyTrackRowToScene*`; [2] saved by `OpenSongGenerator` and restored on cancel; [3] saved by `CopySceneTrackRowToSave` and restored by `RestoreSongNoteBackup` |
| `0x2BDF9` / `0x2BE09` | clipboard notes [16], drums [4][16] | `CopySelectedNotes` |
| `0x2BE4C` | `timing` | `MusicTiming` |
| `0x2BE68` | `settingsOpen` | Set by `OpenSongGenerator`, cleared on cancel; `UpdateTrackIndicatorSprite` tests it. Read unsigned. |
| `0x2BEF8`-`0x2BF20` | selection | Touch x/y, left, top, right, probably bottom (12 px per step), move x/y, track (-1 none), first step, end step |
| `0x2BF24` | `audioStream` | `InitAudioStreamFields` |
| `0x2BF78` | `micInput` | Destructor; also passed to `StopMicInputSampling` / `StartMicInputSampling` |
| `0x2CFB0` | `lastSungNote` | The note slot last recorded from the microphone, -1 for none: `UpdateNoteEditorFrame` leaves a step empty while the same note goes on |
| `0x2CFB4` | `generator` | `SongGeneratorPanel`, 0x3590 bytes up to the next member |
| `0x30544` | `list174E4Visible` | `SetSoundPanelVisible` stores it and shows or hides list174E4 with it; the constructor clears it. Read unsigned. |

When `gMusicEditSong` is null, the editor uses the microgame buffer + 0xB95A,
so `patterns[0]` lands at +0xB961, the microgame's one pattern.

## Arrangement scene

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x24D8` | `image24D8` | `DestructImageBuffer`; passed to `DrawPromptTextLayer` |
| `0x2500` | `images[6]` | [2] holds the background tiles of the beat strip (`DrawScoreBarBackgroundsAndNumbers`) |
| `0x2578` | track sounds [5] | [4] (0x2598) plays `PlayArrangementDrumPreview` |
| `0x25A0` | sound effects | |
| `0x25A8` | `picker` | `MusicInstrumentPicker` (0x828C bytes, which confirms its size) |
| `0xA90C` | `widgetsA90C[4]` | [0], [1] two buttons that `SetArrangementButtonsEnabled` enables (animations 155 / 152, table callbacks 21 / 46 in callback6C) or disables (157 / 154, empty callback); disabled in mode 2. Raised to priority 1 during drags. [2] swaps places with songSettings[1] when the picker panel opens (`RestoreSoundControlGrid`) and closes (`ResetPanelCursorPositions`); [3] shown while the panel is open if `flags22458[0]` is set |
| `0xAFA4` | `songSettings[6]` | Layout records at `0220AD1C`. [1] option animation (0xA6 off, 0xA8 on); bit 7 of its flags set while the song is locked, and it moves 32 px down in mode 2; [2]/[3] the tempo digits, showing BPM / 10 = tempo + 6 (tens hidden below 10, `UpdateTempoIndexDigits`); [2]-[5] hidden in modes 0-2 (`IsArrangementModeAtMost2`); [5] the tempo slider knob (animation 2 while tempo edits are not allowed, and in mode 2): x = 0xAB + 36 * tempo / 6 for tempo 0-6, 0xCF + 36 * (tempo - 6) / 12 above (`InitSongArrangementScene`); `BeginSoundControlEdit` sets its animation 1 |
| `0xB844` / `0xBD6C` | `usedSlotMenu` / `blankSlotMenu` | Slot menus: usedSlotMenu is shown for a slot whose pattern is in use, blankSlotMenu for a blank one (`SelectArrangementBar`, `ResetButtonAndUpdatePatternToggle`, `PasteCopiedSoundPattern`, `SetArrangementMode` in modes 0 and 3); while the song is locked only usedSlotMenu, for a slot in use |
| `0xB91C` | `usedSlotButtons[3]` | [0] *probably the copy button*: shown for a slot in use only while some slot is blank (`HasBlankPatternSlot`); [0], [1] hidden and [2] greyed (animation 2) while the slot may not be edited |
| `0xBE44` | `blankSlotButtons[2]` | Hidden with usedSlotButtons[0]/[1] |
| `0xC124` / `0xC1FC` | `listC124` / `widgetsC1FC[3]` | Shown in modes 2-4 and while `021A2B75` is set; [0]/[1] shown only in mode 2; [2] placed on the bar of `selectSlot` (mode 2), `dragSlot` (mode 3) or the last pattern (mode 4), raised to priority 2 during drags |
| `0xC64C` | `listC64C` | Shown only in mode 5 |
| `0xCADC` | `widgetsCADC[2]` | [0] the undo button: motion restarted and animation 0x192/0x193 set by `SaveSongUndoSnapshot`. Both hidden in mode 2. |
| `0xCE94` | `widgetsCE94[16]` | [1] shows the record's title (record + 0x1C); [2]/[3] hidden in mode 5, [3] animation = the edit lock; [4] animation = tempo (`DragTempoSlider`); [5] moves with the song option (y -21 / 11); [6] the end-of-song marker of the beat strip (x = pattern_count * 192 + 32, hidden in modes 1 and 5 and with 24 patterns; `UpdateSoundPatternMarker`), [7] kept hidden; [8]/[9] at (32, 51) swap with the option, and are the playback buttons' sprites (stopped 142/145, playing 143/146, flashing 144/147 when a note plays; bit 2 of motionFlags while stopped or paused); `ScrollArrangementBeatStrip` reads [8].x as the strip's base x. [10] the track marker: x 31, y = 70 + 20 * track (the beat mark rows) for the copied track or, while `gridFlags[0]` and `[2]` are set, the picker track (animation 176), else y 110 (174 / 0xAE); toggled by `TogglePlayButton`, animation 0xB0 while `021A2B75` is set; bit 3 of its flags gates the preview in mode 5. [11 + track] the note indicator of each track on the strip (`UpdateTrackNoteIndicator`), shown with animation 334 (0x14E for drums) when a preview note plays; `RestoreSoundControlGrid` tests bit 3 of their flags |
| `0xE594` / `0xE66C` | `widgetList` / `widgets[52]` | [slot] (0-23) the slot cells (frame 1 = selected), 20 px above their bar; [24] end marker (table handler 51, animation 161, 162 while held; hidden in mode 2); [25 + slot] slot bars (value = widget index, image drawn from the pattern by `RefreshArrangementBarImages`, animation 0x153 + slot or 0x14F; palette 2 past `pattern_count`, or for slots in use while choosing a copy target, 1 for the copy source); [49] the slot cursor on the selected (or highlighted) bar; [50] playhead; [51] the drop marker of a bar drag (shown in mode 3; slides while bit 3 of its flags is set). Layout records at `0220B5DC`. The count 52 is confirmed by the constructor and destructor. |
| `0x1312C` / `0x13204` | `beatMarkList` / `beatMarks[59]` | The beat strip (see below): [track * 11 + column] the beat marks, [55]/[56] the pattern labels, [57]/[58] the pattern numbers |
| `0x187AC` | `timeDigits[6]` | [0]-[2] playback time, [3]-[5] song length (m, s, s); animation 0x185 + digit, 0x18F blank |
| `0x1904C` / `0x19124` | `trackPickerList` / `trackPicker[13]` | The picker panel's track selector (`RestoreSoundControlGrid` opens a prompt on it): options carry the track in value; [5] the cursor, [9] animation 3 for the rhythm track, else 0 (`SelectArrangementPickerTrack`); [12] placed from record 2 of `0220B39C` |
| `0x1A3D4` / `0x1A4AC` | `volumePickerList` / `volumePicker[8]` | Volume picker: [5] the cursor (at record `pickerVolume` of `0220AE9C`), [6] animation 0x6A + volume, [7] 0x6E + volume, hidden at volume 0 (`SelectArrangementVolumeOption`) |
| `0x1B02C` / `0x1B104` | `panPickerList` / `panPicker[8]` | Pan picker: [5] the cursor (at record `pickerPan` of `0220B09C`); a pan figure walks 2 px per frame toward `panPicker[pickerPan].x` (animations 0x62-0x69 as pairs facing left/right: idle, idle while playing, walking, walking while playing; `AnimateArrangementPanFigure`) |
| `0x1BC84` | `listControl` | `ConstructListControl`; its sound handle follows at 0x1BD44 |
| `0x1BD50` | `value1BD50` | `UpdateArrangementPreviewPlayback` advances the playback position only while it is 0. *Writer not found*; it follows the list control and its sound handle, so it may belong to that object. |
| `0x1C5CC` | `mode` | `enum ArrangementMode`, see below |
| `0x1C5D0` | `gridFlags[4]` | [0] and [1] set by `RestoreSoundControlGrid` (which opens the track/volume/pan picker panel), [0] and [3] cleared by the picker close handlers and `ResetPanelCursorPositions`: [0] *probably "picker panel open"*. [2] toggled by `TogglePlayButton`; while [0] and [2] are set, playback previews only `pickerTrack` and the track marker sits on its row. [3] set when a track's note indicator has bit 3 of its flags set, or (in [0] while playing) when the step being played has no note. Read unsigned. |
| `0x1C5D4`-`0x1C5E0` | tempo slider drag | `BeginSoundControlEdit` records the knob x and touch x, sets the last x to -1 and clears the byte `flag1C5E0` |
| `0x1C5E4` | `timing` | `MusicTiming`: option at 0x1C5E8, BPM at 0x1C5EC (60 + 10 * tempo, or 120), song step at 0x1C5F0, position at 0x1C5F8 (0xF0000 per pattern at 120 BPM); `stepReached` (0x1C5FC) is read as a byte by `UpdateArrangementPreviewPlayback`. `MoveArrangementPlaybackToSlot` restarts it at slot * 32. |
| `0x1C600` | `shownTime` | Moves a quarter of the way toward `timing.position` each frame (at least 0x8000; `UpdateArrangementPlayhead`) |
| `0x1C604`-`0x1C61C` | select slot, drag slot, drop slot, end marker start/count, grab x/y | `selectSlot` is the copy source of a pattern copy (`BeginPatternCopySelection`, `PasteCopiedSoundPattern`). `dropSlot` is set on every bar touch and by the bar drag (-1 for none); `MoveArrangementPattern` moves the pattern from `dragSlot` to it. The end marker drag records `pattern_count` in both and writes the count back on drop. Grab x/y is the touch offset inside the grabbed widget. |
| `0x1C620` | `beatMasks[5][192]` | Per track and beat (8 per pattern): bit n set for step n of the beat (`BuildSoundPatternBeatMasks`, not matched) |
| `0x1C9E0` | `beatMarkX` | x of the first beat mark column, 20.12 (47 px) |
| `0x1C9E4` | `otherSongShown` | Set by `EnterSongArrangementScene` when the previous scene (last entry of the scene manager's history, +0x4C with the count at +0x6C) is 10: the scene then shows the song of the record at `021A5D24` (song at `021A5E24`) in mode 5, with tempo `021A2B6A` (6) and option `021A2B60` (0). Cleared by `RestoreSongEditorAfterTransfer_021ed4a0`. Read unsigned. |
| `0x1C9E8` / `0x1E9E8` | undo / redo song | `MI_CpuCopy8(source, destination, MUSIC_SONG_SIZE)` |
| `0x209E8` / `0x209E9` | undo / redo available | Read unsigned |
| `0x209EC` / `0x209F0` | `pickerTrack` / `pickerKind` | Kind: `enum ArrangementPicker`. The track is set by `SelectArrangementPickerTrack`. `ResetArrangementPickerCursors` resets both to 0. |
| `0x209F4` / `0x209F8` / `0x209FC` | value chosen in each picker | Constructor and `ResetArrangementPickerCursors` start them at 0, 3, 2. `SelectPanPickerOption` stores the pan and writes it to pan[track] of every pattern through `SetSongTrackPan`; `SelectArrangementVolumeOption` does the same for the volume (0x209F8) through `SetSongTrackVolume`, which confirms the volume. *The instrument reading of 0x209F4 is inferred from the default.* |
| `0x20A00`-`0x20A30` | `savedInstrument` / `savedVolume` / `savedPan` | One byte per pattern for `pickerTrack` (drum_kit for the rhythm track). The close handlers (`CloseArrangementInstrumentPicker`, `CloseArrangementVolumePicker` / `_021f30a0`) save an undo snapshot when any pattern differs; `ApplySoundPattern{First,Second,Third}Values` write the saved volumes / pans / instruments back (probably on cancel). Read unsigned. |
| `0x20A48` | `dragStartTempo` | A byte: `BeginSoundControlEdit` stores the tempo index there |
| `0x20A4C` | `barDrawArgs[6]` | Current pattern, previous pattern, 0, next two patterns and the strip's scroll offset in pixels, written by `ScrollArrangementBeatStrip` (`ResetArrangementPlaybackView`: 0, 0, 0, 1, 2, 32) and passed each frame to `DrawScoreBarBackgroundsAndNumbers` (`UpdateSoundEditorFrame`) |
| `0x20A64` | `pickerSong` | Exactly `MUSIC_SONG_SIZE` bytes |
| `0x2244B` | `pickerSongSaved` | Set with the copy; `SaveSongUndoSnapshotFromSource` uses the copy when set |
| `0x2244C` / `0x22450` | `dragX` / `dragY` | Last position of a bar or end marker drag (touch less grab offset); 0 when a drag starts |
| `0x22454` | `drag22454` | Cleared when a drag starts; *no reader found* |
| `0x22455`-`0x22457` | bar drag allowed / active, end marker drag active | Cleared when a drag ends |
| `0x22458` | `flags22458[2]` | Constructor sets 1, 0; `RestoreSoundControlGrid` shows widgetsA90C[3] while [0] is set. Read unsigned. |
| `0x2245C` | third vtable | First word of an object built by `ConstructResourceHandle` |

### Modes

`enum ArrangementMode` (`mode`, 0x1C5CC), set by `SetArrangementMode`,
which also shows and hides the controls of each mode:

| Mode | Meaning |
| --- | --- |
| 0 `ARRANGE_NORMAL` | Slot menu for the selected slot, slot cursor shown |
| 1 `ARRANGE_PLAYING` | Set by the play button handler (`HandleArrangementPlayButton`), which also stops the picker's demo phrase; stop and pause set 0. A touched bar moves the playback timing to its slot (`SelectArrangementBar`), the pan figure uses its "playing" animations, and the strip wraps at the song length. |
| 2 `ARRANGE_BAR_SELECTED` | `listC124` with its buttons on `selectSlot`; widgetsA90C[0]/[1] disabled, undo buttons, end marker and tempo knob hidden |
| 3 `ARRANGE_DRAGGING_BAR` | Drop marker shown instead of the slot cursor; slot menu for `dropSlot` |
| 4 `ARRANGE_DRAGGING_END` | `widgetsC1FC[2]` on the last pattern |
| 5 `ARRANGE_HIGHLIGHTING` | Choosing a slot (another record's song, or the track copy mode): `listC64C` shown, the highlighted slot `021A2BF4` marked and playback moved there |

### Beat strip

The lower screen shows the song as a horizontally scrolling strip, 192 px
per pattern and 24 px per beat, with one row per track at y 70 + 20 *
track. `UpdateArrangementPlayhead` runs each frame: it moves `shownTime`
toward `timing.position` and calls `ScrollArrangementBeatStrip`, which
sets the sub screen's x scroll (`gScreens` +0x1F4) and places 11
columns of beat marks (`beatMarks[track * 11 + column]`, animation
`021FEF9C[track]` + the beat's step bits from `beatMasks`). The first
note on the step being played gives each track's note indicator x
(`UpdateTrackNoteIndicator`). `DrawScoreBarBackgroundsAndNumbers` copies the
pattern backgrounds (two tile variants by pattern parity, from
`images[2]`) into the tilemap `021A0B5C` and places the two visible
pattern labels and numbers. `ResetArrangementPlaybackView` and
`MoveArrangementPlaybackToSlot` reset the strip; the playhead (`widgets[50]`) runs
over the bars above, 240 px per row of 12 patterns.

## Instrument picker

`MusicInstrumentPicker` (functions `021de4fc`-`021e01e4`), built by
`ConstructSoundMenuControl_021de6f0`. Instruments and kits are numbered
group * 8 + item (6 groups of 8).

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x0` | `base` (`MusicMenuControl`) | `base.owner` receives the callbacks; `base.sound` plays sounds 7 and 97; bit 7 of `base.flags` cleared by `ResetInstrumentPickerSprites` |
| `0xD8` | `images[17]` (0x28 bytes each) | `PICKER_*`: [0] one-icon buffer, [1] icon sheet (16 icons per row: 48 instruments, then 8 kits), [2] drum icon sheet (column drum, row kit), [3 + drum] the 14 drum icons of the kit (`UploadDrumPreviewTiles`) |
| `0x380` / `0x458` | melodic page: list and 40 widgets | [1]-[6] group tabs (group g at [6 - g]), [8] highlighted tab, [9] group marker, [10]-[17] instrument buttons, [18]-[22] icons animated on a choice, [30]-[34] keys tested by `PreviewInstrumentKeyNote`, [35] cursor; [36]/[37] shown for a melodic track (`ShowSoundSubPanel`). Shown while track is not 4. |
| `0x3DD8` / `0x3EB0` | rhythm page: list and 47 widgets | [1]-[8] kit buttons, [9]-[13] icons animated on a choice, [28]-[41] drum icons, [42] cursor; [43]/[44] shown for the rhythm track |
| `0x8240` | `sounds[5]` | Players of the demo and key notes |
| `0x8268` / `0x826C` | `song` / `pattern` | The pattern whose instrument is shown and compared |
| `0x8270` | `track` | The note editor's copy of `gMusicEditTrack` |
| `0x8274` | `instrument` | Chosen instrument; group * 8 after a tab press. Set by the note editor when the picker opens. Read unsigned. |
| `0x8275` | `instrument8275` | Same encoding; read by `AnimateSelectedSoundSlot` and `PositionSoundTrackSelection`. *Writer not found yet.* |
| `0x8276` | `demoPlaying` | Constructor 1; the note editor sets it while `playState` is not 1 |
| `0x8278` | `demoStep` | Step of the 16-step demo phrase (`AdvanceInstrumentDemoPlayback_021dfc94`); 16 (`PICKER_DEMO_STEPS`) stops it, set by key previews and resets |
| `0x827C` / `0x8284` | `onInstrumentSelect` / `onGroupSelect` | Called on `base.owner` by `SelectTrackInstrument` and `HandleInstrumentGroupTab` |

## Song generator

`SongGeneratorPanel` (0x3590 bytes), the note editor's member at 0x2CFB4.
`InitializeSongGenerator` constructs it and `SetUpSongGeneratorControls`
attaches its widgets; `ReleaseSongGeneratorPanel` (misnamed) releases it.

### Prompts

The panel shows its prompts in its parent (`parent`, +0x08, cast to class
`020c165c`); each change of prompt calls `onStep` on the parent. Message
ids count up from `messageBase`:

| Function | Message | Widgets |
| --- | --- | --- |
| `ShowSongGeneratorIntro` | +0 | `randomPrompt` / `randomOptions`: [0] random, [1] chosen; [2] is the cursor and holds the choice in its value |
| `ShowSongGeneratorMoodQuestion` | +1 | `levelPrompt` / `levelOptions`: levels 0-2 at [0]-[2], cursor [3] |
| `ShowSongGeneratorStyleQuestion` | +2 | `stylePrompt` / `styleOptions`: styles 0-5 at [0]-[5], cursor [6] |
| `ShowSongGeneratorWorkPage` | +3 | `list2124` / `widgets21FC`: after a random choice [1] and [2] show the level picked; otherwise [0] |
| `OpenSoundOptions` | +4 | `summaryList` / `summary`: [3]-[5] show the random / chosen choice, the level and the style |

`UpdateSongGeneratorState` steps by `randomOptions[2].value`: 0 picks a
random style and level and shows prompt 3, 1 shows the level prompt,
anything else hands the parent back (`LinkCastChildToSelfAndResetPos`).
`SelectSongGeneratorOptionButton1`-`3` are the option handlers of the
first three prompts: they swap the old and new option's animation
(`animBase`, `animBase + 1`), store the value in the cursor, slide the
cursor and play sound 14. `ConfirmGeneratorOptionsAndRandomize` plays
sound 7 and picks a random style (0-5) and level (0-2) when the first
prompt chose random.

### Panel fields

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x08` | `parent` | Receiver of the callbacks; __dynamic_cast to class `020c165c` |
| `0xC0` | `sound` | `PlaySoundEffect` player (sounds 7, 14) |
| `0xD8`-`0xE4` | `paramD8`, `animationFile`, `paramE0`, `animBase` | `SetSongGeneratorParams`; passed to `AttachSpriteWidgetToVector`; `NNS_G2dGetAnimSequenceByIdx(animationFile, ...)` reads animations; `animBase` = last argument - 318 |
| `0xE2` / `0xE8` / `0x100` | `promptE2` / `promptE8` / `messageBase` | `SetPromptMessageAndShow`; prompt layout and message ids |
| `0xEC` | `tilemap` | `ConstructSceneControlBase`, `LoadScreenTilemap`, `ReleaseTilemapCells` |
| `0x104` | `prompt` | Built like the lists (`ConstructDisplayContainerB`); the lists are attached to it and it to the panel; owner at +0x58 (0x15C) is the panel; bit 3 of its flags (`hideOption`) tested by `HidePanelIfFlagSet` |
| `0x1DC`-`0x34EC` | six lists, each followed by its widgets | `randomPrompt` + 5, `levelPrompt` + 6, `stylePrompt` + 9, `list2124` + `widgets21FC[3]` ([2] shows the level or style; its motion waits for [1]'s animation), `list264C` + `widgets2724[3]` ([0] gets table callbacks 28, 25, 31, 15 at +0x64, +0x6C, +0x7C, +0x84), `summaryList` + 6 |
| `0x34EC`-`0x350B` | `onStep`, `callback34F4`, `callback34FC`, `callback3504` | Called on `parent` (see the header comment) |
| `0x350C` | `level` | 0-2; `ComposeSongWithCurrentSettings` passes it as the level |
| `0x350D` | `phraseLevel` | 1, 2 or 4 for level 0, 1, 2; tested against `GeneratorRhythm.levels` |
| `0x350E` | `style` | 0-5; style 5 copies presets |
| `0x350F` | `chordCount` | patterns * 4, one chord per 8 steps |
| `0x3510` | `altScale` | 1 for styles 1 and 4, else 0: the scale index tried after the style's own (`GetScaleDegreeForPitch`); also changes the chord rules. *Probably minor / major.* |
| `0x3511` | `melodyRhythms[8]` | Melody rhythm per chord; in style 5, [0] the preset group's melody |
| `0x3519` | `accompaniment` | Bass rhythm and drum pattern index; in style 5 the preset bass and drums |
| `0x351A` / `0x351B` | `lowestNote` / `highestNote` | Range of the notes generated so far; the transposition keeps it within 5-21 (0-24 in style 5) |
| `0x351C` | `chords[8]` | `GenerateChordSequence_021f9a60` |
| `0x3554`-`0x355D` | phrase output | `BuildGeneratorMelodicPhrase` (not matched) leaves the note count and notes here |
| `0x3560`-`0x356C` | `chordTable`, `melodyRhythmTable`, `bassRhythmTable`, `drumTable` | Style tables: `02200BF0 + style * 49`, `022004D0[style]`, `02200488[style]`, `022004A0[style]` |
| `0x3580` | `phraseTable` | `022004B8[style]` (`FindMatchingGeneratorPhrases`) |
| `0x3584`-`0x358C` | `melodyPresets`, `bassPresets`, `rhythmPresets` | Style 5 tables for the level: `0220C4FC`, `0220C4F0`, `0220C4E4` |

### Composing

`ComposeGeneratedSong(panel, patterns, count, style, level)` composes one
pattern (it returns for count * 4 >= 8). For styles 0-4:

1. `GenerateChordSequence_021f9a60` picks the chords
   (`ChooseWeightedChord`). Chord bits group into tonic (0x25),
   subdominant (0x0A) and dominant (0x50) chords *(probable reading:
   I, iii, vi / ii, IV / V, vii)*; after a tonic any chord may follow,
   after a subdominant the same or a dominant, after a dominant the same or
   a tonic, and two of a group in a row move on.
2. `ChooseGeneratedRhythmPatterns` picks a melody rhythm per chord (by
   position: first, middle, last) and one accompaniment rhythm
   (`ChooseGeneratorRhythm`, which reads the rhythm tables, not the phrase
   table).
3. `GenerateSongMelody` / `GenerateMelodyPhraseNotes` build the
   melody (track 0) phrase by phrase on the rhythm's steps;
   `GenerateSongBass` / `FillChordRootRhythmTrack` play each
   chord's root on the bass (track 1).
4. Tracks 0 and 1 are transposed by a random shift
   (`TransposeGeneratedNotes`), `GenerateSongDrums` /
   `FillSoundPercussionRows` add the drums, and volume, instruments and
   kit come from the style (`02200570`, `02200580`, `02200578`).

Style 5 picks a preset group (3 per group, `0220056C[level]` groups) and
copies melody, bass (`CopyPresetMelody`, `CopyPresetBass`) and drums
(`CopyPresetDrums`).

Generator data types: `GeneratorChord` (7 bytes: chord bit, kind, five
note slots with the root first), `GeneratorRhythm` (4 bytes: note count,
levels, position / style flags, step bits), `GeneratorDrumPattern` (four
`GeneratorDrumVoice` rows: count, drum, steps), `GeneratorPhrase` (7
bytes: count, kind, flags, four scale degrees), `GeneratorPreset` (36
bytes: instrument, volume, two bytes, 32 notes) and
`GeneratorRhythmPreset` (0x84 bytes: kit, volume, two bytes, drums).
Scales are 7 semitone offsets per style at `02200504` (-1 for a degree the
style does not use); the key's root is the first note of the style's first
chord.

## Constants and enums

- `MUSIC_EDIT_UNLOCKED` (0) / `MUSIC_EDIT_LOCKED` (1): values of the edit
  lock `gEditLock`. Any other value defers to each pattern's `extra[0]`.
  `IsEditedPatternLocked` returns whether the edited pattern is locked (the
  name says the opposite); `IsArrangementBarEditable` and
  `IsSoundOptionFlag*Clear` return whether editing is allowed.
- `enum ArrangementMode` (above), `enum ArrangementPicker` (0 instrument,
  1 volume, 2 pan), `enum NoteTool`, `enum NoteSelectState`.
- `ARRANGE_*`: indexes into `ArrangementScene.widgets` (`ARRANGE_END_MARKER`
  24, `ARRANGE_SLOT_WIDGETS` 25, `ARRANGE_SLOT_CURSOR` 49,
  `ARRANGE_PLAYHEAD` 50, `ARRANGE_DROP_MARKER` 51), 12 slots and 240 px per
  row, and `ARRANGE_LAYOUT_SHORTS` (32 halfwords per layout record).
- `enum KeyShape` (`KEY_WHITE_BLACK_ABOVE` C/F, `KEY_WHITE_BLACK_BELOW` E/B,
  `KEY_WHITE_BLACK_BOTH` D/G/A, `KEY_BLACK`): the table at `021FB13C` holds one
  per note slot, slot 0 being a G (its label is (0 + 7) % 12). A key's sprite
  animation is `KEY_ANIMATION` (248) + 2 * shape, +1 while it plays
  (`SelectMusicEditorTrack`, `PlayMelodicTrackNote`). `PlayTouchedKeyboardNote`
  moves a touch on a black key right of the keyboard's touchLeft to the white
  key below or above, probably because the black keys end there.
- `KEY_SLOT_HEIGHT` (6 px per note slot) and `DRUM_SLOT_HEIGHT` (11 px per
  drum) on the keyboard and score; slot 0 / drum 0 at y 72 (the touch y is
  measured up from 76 on the keyboard). `NOTE_EDITOR_VISIBLE_STEPS` (16)
  and `NOTE_EDITOR_STEP_WIDTH` (12 px).
- `PICKER_*`: the picker's image buffers, icon size (16), first kit icon
  (48) and demo phrase length (16 steps, `PICKER_DEMO_STEPS`).
- `GENERATOR_*`: 6 styles (`GENERATOR_STYLE_PRESET` 5), 3 levels, 8 chords.
- In `music.h`: song sizes, tempo (BPM = 60 + 10 * tempo), timing units
  (`MUSIC_STEP_TIME` 0x7800, `MUSIC_PATTERN_TIME` 0xF0000).

## Globals

| Address | Meaning |
| --- | --- |
| `020C0B57` | Editor mode flag toggled by `ToggleSoundEditorMode`; while set, `UpdateTrackIndicatorSprite` places the indicator on the edited track and `SelectMusicEditorTrack` stops the old track's player. *Meaning not known.* |
| `020C0B60` | tempo index, or -1 for 120 BPM |
| `020C94F4` | Background layer settings (see [microgame_editor.md](microgame_editor.md)). The arrangement scene scrolls the beat strip with +0x1F4 (sub screen x); +0x258 (byte) set skips the strip's background copy. The note editor writes a window there: rectangle at +0xE4..+0xF0, layers and effect flags inside (+0xFC, +0x100) and outside (+0x10C, +0x110), +0x114 probably the enabled windows, colour effect mode and layers at +0x118..+0x120 (`ConfigureScoreWindow`); the same block for the other screen is 0x128 bytes on (`UpdateNoteSelectionHighlight_021eaf3c`, rectangle +0x1FC). *Field meanings probable.* |
| `021A0B5C` | Tilemap of the beat strip (`CopyTilemapRectangle` called as a method) |
| `021A2B60` / `021A2B6A` | Option / tempo shown in mode 5 for another record's song (`GetShownSongOption` / `Byte`) |
| `021A2B6B` | Set by `BeginSoundSelection` when another record's song is shown |
| `021A2B75` | *Probably the track copy mode*: `EnterSongArrangementScene` then starts in mode 5, copies `gMusicEditTrack` to `021A2C0C` and marks the selected slot's bar |
| `021A2BE4` | pattern to copy a track from, or -1 |
| `021A2BF4` | highlighted slot in mode 5 |
| `021A2BF8` | The own song, saved by `BeginSoundSelection` (with its option in `021A2B60`, tempo in `021A2B6A`, record `021A2C20` in `021A2C08`, flag `021A2B6B` = 1) before another record's song is shown; `ConfirmSoundEditorSaveRoute` copies its pattern choice into it and makes it `gMusicSong` again |
| `021A2BFC` | selected slot. `PrepareSongEditorExit` copies it to `gMusicEditPatternIndex`. |
| `021A2C0C` | Track copied in the track copy mode; the track marker and the playback preview use it then |
| `021A2C20` | Record whose song is shown; its title is at +0x1C |
| `021A2C24` | edit lock (`MUSIC_EDIT_*`) |
| `021A2C9C` | Receives the highlighted slot when another record's song is shown (`ConfirmSoundEditorSaveRoute`) |
| `021FB10A` | Final y of the ten flying notes of `StartAnimatedSoundNotes` |
| `021FB120` / `021FB128` | pan table (signed) / volume table {0, 32, 64, 96, 127} |
| `021FB13C` | `enum KeyShape` per note slot (25 bytes) |
| `021FB3A0` | 64-byte records per note editor tool; +0 is the tool icon animation (42, 44, 46, 48) |
| `021FEF92` / `021FEF9C` / `021FEFDC` | Beat strip: start x of the note indicators (-1 none), first beat mark animation per track, x offset of each step inside a beat mark |
| `02200504` | Scales of the song generator, 7 semitones per style |
| `02207820` | Table of 8-byte member-function callbacks for the note editor (see `MusicCallback`) |
| `02208398` | Animation numbers (halfwords) used by `RefreshTrackVolumeSprite` |
| `0220A244` | Callback table of the arrangement scene (as `02207820`, 112 subtracted from word[1]) |
| `0220AD1C` | Layout records of `songSettings`; record 1 (x +0x42, y +0x44) is where widgetsA90C[2] and songSettings[1] swap |
| `0220B5DC` | Widget layout records of the arrangement scene (`ArrangementLayout`). Slot cells are at y 47/95, the bars (widgets 25-48) at y 67/115, 20 px apart in x from 18. `GetArrangementBarX` reads +4 (from `0220B5E0`), which is the y: `EnterSongArrangementScene` stores it in a widget's y, and every drag handler compares it with the touch y and the +2 value with the touch x (rename proposed: `GetArrangementBarY`). |
| `0220C3DC` | Callback table of the song generator |

## Matching notes

General shapes kept for matching, each with a comment in its source:

- Several functions call a helper without arguments and rely on r0 still
  holding the scene (`SlideHelpTextOut`, `IsArrangementHighlighting` in
  `SelectArrangementSlot`, `ConstructDisplayContainer`). Writing the argument
  out can compile differently.
- `_s32_div_f` and `RuntimeU32Div` return the remainder in r1. Files that
  need `%` declare them as returning a 64-bit pair and take the high word
  (`REMAINDER`, `RANDOM_BELOW` macros). Tested in `UpdateSongLengthTimeDigits`
  (signed) and `UpdateSongGeneratorState` (unsigned): `%` by a constant
  compiles to an inline multiply sequence, not to a call.
- Bitfield reads of motionFlags bit 0 (`& 1` compiles differently), and
  bitfield stores replaced by byte or halfword masks where the bitfield
  form compiles differently (the bar palette in `InitSongArrangementScene`).
- Image addresses added after indexing (`(u8 *)&widgets[i] + 0xC8`, or a
  helper that takes the widget and passes `widget->image`) in
  `SelectMusicEditorTrack`, `PlayMelodicTrackNote`, `PlayDrumTrackNote`,
  `InitSongArrangementScene` and `DrawScoreBarBackgroundsAndNumbers`:
  `widgets[i].image` compiles differently.
- Calls through methods whose relocation names the method:
  `SetControlVisibility` as `method_0200ea20` in
  `ResetInstrumentPickerSprites`, `CopyTilemapRectangle` as
  `Object_021a0b5c::method_0200906c` in `DrawScoreBarBackgroundsAndNumbers`.
- Byte fields read unsigned by the retail code are `unsigned char` in the
  header (`editPending`, `undoAvailable`, `gridFlags`, `pickerSongSaved`,
  `dragStartTempo`, `eraseBackedUp`, `gridTouched`, `settingsOpen`,
  `otherSongShown`, `list174E4Visible`, the `saved*` arrays, `flags22458`,
  the generator's `level` / `style` / `chordCount`). The song bytes are
  `signed char`; matched code writes `(u8)pattern->volume[track]` where the
  value is used, and `CopySoundPattern` copies volume, pan and instrument
  through `unsigned char` lvalues on both sides (a `(u8)` cast of the value
  is optimised away; converting only the source assigns registers
  differently).
- Slot bar fields: `scene->widgets[ARRANGE_SLOT_WIDGETS + i].field` folds the
  25 into the offset, and several handlers compile differently with it. They
  keep the retail shapes behind small macros: `SLOT_BAR` (indexing through a
  byte-pointer cast of `widgets`) and `BAR_PRIORITY` (byte arithmetic for
  the priority loops of the drags). Element addresses
  (`&scene->widgets[i + 25]`) compile the same.
- Byte offsets kept where the member form compiles differently:
  `CompareTrackPhrase` (`referencePatterns`), `AnimateArrangementPanFigure`
  (`panPicker[pickerPan].x`), `ScrollArrangementBeatStrip` (beat mark x and
  y), `GenerateChordSequence_021f9a60` (the chord writes),
  `GenerateMelodyPhraseNotes` (the lowestNote / highestNote stores),
  `SetUpSongGeneratorControls` (motionFlags through the motion pointer),
  `ApplySoundPattern*Values` and `SetSoundSlot*` (the pattern bytes).
- Two-step address assignments (`p = scene; p = p + offset`) in
  `UpdateTempoIndexDigits` and `ResetButtonAndUpdatePatternToggle`; a single
  assignment compiles differently.
- Locals and their order: `StopPlaybackAndShowControl` casts the list
  control at 0x22B34 twice; `StartAnimatedSoundNotes` indexes
  `flyingNotes[i]` for x and y before taking the pointer it uses for the
  rest; `EnterSongArrangementScene` takes the selected bar into a local
  twice; `DragArrangementPattern` keeps the drop marker as a macro;
  `CopyPresetMelody` / `CopyPresetBass` re-read the preset through the panel
  at each use. The other forms compile differently.
- `SelectSecondSoundSetting` compares through a small `equalTo` template; a
  plain `==` assigns the registers differently. `UploadDrumPreviewTiles`
  calls `SetCanvasPixel` through a template for the same reason.
- `ConfigureScoreWindow` declares `gScreens` as bytes and casts it
  to its `DisplaySettings` view; declaring the global with the struct type
  orders the last four stores differently.
- `gMusicSong` is declared `volatile` (or re-read through a volatile
  access) where the retail code reloads it each time.
- Shapes found not to be needed and removed: the unsigned shift
  `(u32)chordCount >> 2` in the generator loops (`chordCount / 4` compiles
  the same), and the byte-address cursor and address-sum layout reads in
  `SetArrangementMode` (the member forms compile the same).

## Names

Renames are proposed in the batch renames file (not applied to the symbol
files). The main ones:

- `BackupSongNoteData` is now `RestoreSongNoteBackup` (it copies from the
  backup into the song), `ApplyTrackInstrumentToChannel` is
  `ApplyTrackVolumeToChannel`, `StartSongRecordPreview` is
  `PlayArrangementDrumPreview` (one drum sound).
- `GetSongLengthSeconds` (02031e90) returns the song length in seconds:
  `(u8)(480 * pattern_count / (60 + 10 * tempo))`. Proposed:
  `GetSongLengthSeconds`.
- `IsPatternInUse` returns 1 for every non-blank pattern
  (proposed `IsPatternInUse`), so `HasBlankPatternSlot` returns 1 when some
  slot is blank (proposed `HasBlankPatternSlot`).
- `AnimateArrangementUndoButton` is the arrangement scene's undo button;
  `UndoArrangementEdit` / `_021f48f8` are undo and redo.
  The close handlers of the three pickers are `CloseArrangementInstrumentPicker`
  and `CloseArrangementVolumePicker` / `_021f30a0`;
  `ApplySoundPattern{First,Second,Third}Values` restore the saved volumes,
  pans and instruments.
- `GetArrangementBarY` returns the bar's y.
- Arrangement playback: `ScrollArrangementBeatStrip` (scrolls the beat
  strip), `ResetArrangementPlaybackView`, `MoveArrangementPlaybackToSlot` (moves playback to
  a slot), `UpdateTrackNoteIndicator` (note indicators), `SetArrangementMode`
  (sets `ArrangementScene.mode`), `SetArrangementButtonsEnabled` (enables two
  buttons), `ResetArrangementPickerCursors` (resets the picker cursors),
  `MoveSongPattern` (moves a pattern).
- Song generator: `ReleaseSongGeneratorPanel` releases the generator panel;
  `GenerateSongMelody`, `GenerateSongBass` and
  `GenerateSongDrums` generate melody, bass and drums;
  `ChooseGeneratorRhythm` picks a rhythm; `CopyPresetDrums`
  copies the preset drums.

## Open questions

- `NoteEditor`: `flag24C4`, `value2B750`, `flag2B778` / `flag2B779` (the
  state of widgets314C[1]), `list174E4` and its 32 widgets,
  `widgets44D4` (playback buttons?), the microphone lists.
- `ArrangementScene`: the writer of `value1BD50`, the reader of
  `drag22454`, `flags22458`, `flag1C5E0`, `widgetsA90C[2]`/`[3]`,
  `widgetsCADC[1]`, `listCA04`, `listC64C`.
- `MusicInstrumentPicker.instrument8275`: writer not found.
- Song generator: the meaning of the styles and levels on screen, of
  `GeneratorChord.kind`, `GeneratorPhrase.kind`, the scale table rows used
  by `altScale`, `widgets21FC` / `widgets2724` and the four callbacks.
- `BuildGeneratorMelodicPhrase` and `RefreshPatternOverview` are not
  matched yet; their sources in `src/usa/ov018_music_editor/_nonmatching` include these headers.
