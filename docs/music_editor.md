# Music editor objects (ov018)

ov018 holds two large scene objects:

- **Note editor** (`NoteEditor`, 0x3054C bytes): edits one pattern on the
  score grid, with the keyboard, the rhythm view, track settings,
  copy/paste and the song generator.
- **Arrangement scene** (`ArrangementScene`, 0x22460 bytes): built by
  `ConstructSongArrangementScene`. It edits the song: the order of the 24
  patterns, the song length, tempo, playback and the instrument, volume and
  pan pickers.

Functions from `021ec4d4` upward mostly take the arrangement scene; below,
the note editor. Some take a member object instead (a widget, the
instrument picker, the song generator panel).

The types are in [include/wwdiy/music_editor.h](../include/wwdiy/music_editor.h).
Song data types are in [include/wwdiy/music.h](../include/wwdiy/music.h), and
the byte layout is in [diy_music_format.md](diy_music_format.md).

## Where the layouts come from

The member objects of both scenes come from their destructors
(`DestructSoundEditorScene` 021e0aec, `DestructSongArrangementScene`
021ec908) and the arrangement constructor (`ConstructSongArrangementScene`
021ec4d4). Each destructor frees, in reverse order: widget lists (0xD8
bytes) each followed by an array of 0x170-byte widgets, 0x14-byte images,
8-byte sound handles, the instrument picker and a few panels. The two
scenes share a base class up to about 0x24D8 (vtables at 0 and 0x38, scene
manager at 0x10, resource handles at 0x24C8). Members whose use is not
known keep their offset in the name (`widgets314C`, `listA834`).

## Shared types

| Type | Size | Fields and evidence |
| --- | --- | --- |
| `MusicWidget` | 0x170 | +0x0C time (20.12 fixed point, `AnimateTilemapRevealStep`); +0x12 touch top (`GetTouchYRelative_021e6d90`); +0x14/+0x16 x, y; +0x1E touch id; +0x20 flags, bit 7 probably hidden; +0x21 bit 4 busy, bit 6 held (touch handlers act only while set); +0x24 motion object; +0x2C motionFlags (bit 0 toggled by the selection buttons, bit 2 set next to animation resets); +0x40 drawFlags bit 0 (set by `SetAllNoteControlsDirtyFlag`, cleared by `RedrawScoreGridAndHideNotes`, probably "drawn"); callbacks at +0x5C, +0x74, +0xA4, +0xB4; +0xBC value of a selector widget; +0xC8 sprite image object (word +0xF4 and +0xFC used); +0x164 tile:12 / palette:4 |
| `MusicWidgetList` | 0xD8 | +0x14/+0x16 x, y (moves the whole array: the score scroll is the x of the note sprite list); +0x20 flags; callbacks at +0x5C and +0xB4 as in widgets |
| `MusicButton` / `MusicButtonGroup` | 0x174 / 0xE8 | Buttons start like a widget. The group keeps the chosen index at +0xD6: the note editor's tool is `toolGroup.selected`. |
| `MusicImage` | 0x14 | +4 data, +8 u16 size (`CopyGraphicsDataToVram`) |
| `MusicSound` | 8 | Sound handle (`DestroySoundHandle`) |
| `MusicCallback` | 8 | Member-function pointer, copied whole from tables such as the empty callback at `020bfc00` |
| `MusicTiming` | 0x1C | +4 option, +8 BPM, +0xC step (negative during the mic count-in), +0x14 position (0x7800 per step), +0x18 step reached |
| `MusicInstrumentPicker` | 0x828C | Built by `ConstructSoundMenuControl_021de6f0`. +0x380 / +0x3DD8 widget lists with 40 and 47 widgets; +0x8240 five sound handles; +0x8270 track (the note editor's copy of `gMusicEditTrack`). `ShowSoundSubPanel` shows widgets458[36..37] for a melodic track, widgets3EB0[43..44] for the rhythm track. |
| `SongGeneratorPanel` | 0x3594 (0x3510 declared) | The note editor's member at 0x2CFB4. +0x08 parent (DynamicCast to class `020c165c`); +0xD8..+0xE4 `SetSongGeneratorParams` values, +0xE4 animation base; +0x100 message id base; three option prompts; +0x350C / +0x350E the two choices (random 0-2 / 0-5 or taken from option widgets), passed to `ComposeGeneratedSong`. The widget at +0x2B4 [2] has the step value that `UpdateSongGeneratorState` switches on. |

## Note editor

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x10` | `sceneManager` | `RequestSceneMode`, `SetSceneDirtyFlag` |
| `0x58` | `flags58` bit 7 | Cleared when a widget animation ends |
| `0x94`, `0xEC` | callbacks | Cleared by `OpenTrackSettingsPrompt`, `RestoreScoreScreenGraphics` |
| `0xC84` | `object0C84` | Base class; its animation is turned on and off |
| `0x24C8`-`0x24D4` | palette/texture handles and files | `LoadAndRegister*File`, `FreeHeapLocked`; the texture file is also the animation table |
| `0x24E8` | `images[13]` | [3]/[6] melodic score backgrounds, [4]/[7] rhythm ones, [9]/[10] grid tilemaps, [11] reveal animation tiles |
| `0x25EC` / `0x26D4` | `toolGroup` / 4 tool buttons | `toolGroup.selected` at 0x26C2: 0 draw, 1 erase, 2 select, 3 microphone (`enum NoteTool`) |
| `0x314C` | `widgets314C[13]` | [1] active only while `flag2B779` is 0; [3]-[5] the track settings sprites (volume [4], pan [5]); [9]-[12] the selection panel buttons |
| `0x4B6C` | `panelWidgets[5]` | [0].held (bit 6 of 0x4B8D) blocks score touches; [2] moves to y = (track + shift) * 13 - 12; [4].image is the track icon (animation 0x114 + 3 * track) |
| `0x529C` | `list529C` | Slid to y = -32 and back to 0 |
| `0x6214` | `widgets6214[54]` | [2] and [49] the overview playhead, [44]-[48] hidden on stop, [52]/[53] hidden while the pattern is locked |
| `0xAFB4` / `0xB08C` | note sprite list / `noteSprites[128]` | List x is the score scroll (120 - first visible step * 12). Index step + row * 32. |
| `0x16964`, `0x1BB3C`, `0x1D034` | beat widgets [8], drum icons [14], keys [25] | Each after its list |
| `0x21D9C` | `widget21D9C` | Note label shown over the sprite being drawn: animation 0x124 + (note + 7) % 12 |
| `0x2347C` / `0x23484` / `0x2348C` | sound effects / `sound23484` / track sounds [5] | `PlaySoundEffect`; the destructor frees track sounds [0]-[3] as an array |
| `0x234B4` | `picker` | `MusicInstrumentPicker`; `picker.track` at 0x2B724 |
| `0x2B740` | `playState` | 0 after `StopSongPlayback`, 1 after composing; `OpenTrackSettingsPrompt` tests for 1 or 2 |
| `0x2B744` | `selectState` | 1 stretching, 2 selected, 3 moving, 4 cleared (`enum NoteSelectState`) |
| `0x2B74C` | `firstVisibleStep` | 16 steps visible, 12 px each |
| `0x2B754` / `0x2B758` | `drawStep` / `drawSprite` | -1 for none |
| `0x2B75C` | `lastTouchedNote` | |
| `0x2B762` | `editPending` | Set by `ShowTrackSelectionControls`; `RevertPendingScoreEdit` then copies backups[3] over backups[0]. Read unsigned. |
| `0x2B76C` | `pickerValue` | Instrument, volume or pan chosen |
| `0x2B774` | `trackListShift` | Track = touched row - shift; panel list y = 70 - 13 * shift; reset to 0 when a panel closes |
| `0x2B779` | `flag2B779` | Meaning unknown |
| `0x2B77A` | reference song (header + 2 patterns) | `LoadSoundPatternPreview`, `CompareTrackPhrase` |
| `0x2B9A9` | `backups[4]` | [0] and [1] saved and restored by `CopyTrackSettingsFromEditor*` / `CopyTrackRowToScene*`; [2] saved by `OpenTrackSettingsPrompt` and restored on cancel; [3] saved by `CopySceneTrackRowToSave` and restored by `RestoreSongNoteBackup` |
| `0x2BDF9` / `0x2BE09` | clipboard notes [16], drums [4][16] | `CopySelectedNotes` |
| `0x2BE4C` | `timing` | `MusicTiming` |
| `0x2BE68` | `settingsOpen` | Set by `OpenTrackSettingsPrompt`, cleared on cancel |
| `0x2BEF8`-`0x2BF20` | selection | Touch x/y, left, top, right (12 px per step), move x/y, track (-1 none), first step, end step |
| `0x2BF78`, `0x2CFB4` | mic input, `generator` | Destructor |

## Arrangement scene

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x2500` | `images[6]` | |
| `0x2578` | track sounds [5] | [4] (0x2598) plays `PlayArrangementDrumPreview` |
| `0x25A0` | sound effects | |
| `0x25A8` | `picker` | `MusicInstrumentPicker` (0x828C bytes, which confirms its size) |
| `0xCADC` | `widgetsCADC[0]` | Undo button: motion restarted and animation 0x192/0x193 set by `SaveSongUndoSnapshot` |
| `0xCE94` | `widgetsCE94[16]` | [5] moves with the song option; [8]/[9] swap with the option; [10] toggled by `TogglePlayButton` |
| `0xE66C` | `widgets[52]` | [slot] (0-23) the slot cells (frame 1 = selected); [24] end marker; [25 + slot] slot bars; [50] playhead. The count 52 is confirmed by the constructor and destructor. |
| `0x13204` | `beatMarks[59]` | 5 tracks * 11 used |
| `0x187AC` | `timeDigits[6]` | [0]-[2] playback time, [3]-[5] song length (m, s, s); animation 0x185 + digit, 0x18F blank |
| `0x1B104` | `widgets1B104[8]` | [5] is the cursor of the pan picker |
| `0x1C5CC` | `mode` | 0 normal, 1 (unknown), 2 bar selected, 3 dragging a bar, 4 dragging the end marker, 5 highlighting |
| `0x1C5D0` | `gridFlags[4]` | Set by `RestoreSoundControlGrid`; [2] toggled by `TogglePlayButton`. Read unsigned. |
| `0x1C5D4`-`0x1C5DC` | tempo slider drag | |
| `0x1C5E4` | `timing` | `MusicTiming`: BPM at 0x1C5EC, song step at 0x1C5F0, position at 0x1C5F8 (0xF0000 per pattern at 120 BPM), option at 0x1C5E8 |
| `0x1C600` | `shownTime` | Moves toward `timing.position` each frame |
| `0x1C604`-`0x1C61C` | select slot, drag slot, drop slot, end marker start/count, grab x/y | |
| `0x1C620` | `beatMasks[5][192]` | |
| `0x1C9E8` / `0x1E9E8` | undo / redo song | `MemCopyAsm(..., sizeof(MusicSong))` |
| `0x209E8` / `0x209E9` | undo / redo available | Read unsigned |
| `0x209EC` / `0x209F0` | picker track / kind | Kind: 0 instrument, 1 volume, 2 pan |
| `0x209F4` / `0x209F8` / `0x209FC` | value chosen in each picker | Constructor starts them at 0, 3, 2. `SelectSoundSlotPromptValue` stores the pan and writes it to pan[track] of every pattern through `SetSoundSlotSelection`. *The instrument/volume reading of 0x209F4/0x209F8 is inferred from the defaults.* |
| `0x20A00`-`0x20A30` | saved instrument / volume / pan per pattern | |
| `0x20A48` | `dragStartTempo` | A byte: `BeginSoundControlEdit` stores the tempo index there |
| `0x20A64` | `pickerSong` | Exactly `MUSIC_SONG_SIZE` bytes |
| `0x2244B` | `pickerSongSaved` | Set with the copy; `SaveSongUndoSnapshotFromSource` uses the copy when set |
| `0x22455`-`0x22457` | bar drag allowed / active, end marker drag active | Cleared when a drag ends |
| `0x22458` | `flags22458[2]` | Constructor sets 1, 0 |
| `0x2245C` | third vtable | First word of an object built by `ConstructResourceHandle` |

## Constants

- `MUSIC_EDIT_UNLOCKED` (0) / `MUSIC_EDIT_LOCKED` (1): values of the edit
  lock `data_021a2c24`. Any other value defers to each pattern's `extra[0]`.
  `IsSoundSlotEnabled` returns whether the edited pattern is locked (the
  name says the opposite); `IsArrangementBarEditable` and
  `IsSoundOptionFlag*Clear` return whether editing is allowed.
- `enum ArrangementMode`, `enum ArrangementPicker`, `enum NoteTool`,
  `enum NoteSelectState`, `ARRANGE_*` widget indexes.

## Globals

| Address | Meaning |
| --- | --- |
| `020C0B60` | tempo index, or -1 for 120 BPM |
| `021A2BE4` | pattern to copy a track from, or -1 |
| `021A2BF4` | highlighted slot in mode 5 |
| `021A2BFC` | selected slot. `PrepareSongEditorExit` copies it to `gMusicEditPatternIndex`. |
| `021A2C24` | edit lock (`MUSIC_EDIT_*`) |
| `021FB120` / `021FB128` | pan table (signed) / volume table {0, 32, 64, 96, 127} |
| `0220B5E0` | widget layout table of the arrangement scene, 64 bytes per widget, x at +0 (`GetArrangementBarX`) |

When `gMusicEditSong` is null, the editor uses the microgame buffer + 0xB95A,
so `patterns[0]` lands at +0xB961, the microgame's one pattern.

## Matching notes

- Several functions call a helper without arguments and rely on r0 still
  holding the scene (`HideElementAtD4C`, `IsArrangementMode5` in
  `SelectArrangementSlot`, `ConstructMenuControlBase`). Writing the argument
  out can compile differently, so those calls stay as they are, with a
  comment.
- `_s32_div_f` and `RuntimeU32Div` return the remainder in r1. Files that
  need `%` declare them as returning a 64-bit pair and take the high word
  (`REMAINDER` macros).
- Some byte fields are read unsigned by the retail code (`editPending`,
  `undoAvailable`, `gridFlags`, `pickerSongSaved`, `dragStartTempo`), so they
  are `unsigned char` in the header.

## Renamed after the cleanup

- `BackupSongNoteData` is now `RestoreSongNoteBackup`. It copies from the
  backup into the song.
- `ApplyTrackInstrumentToChannel` is now `ApplyTrackVolumeToChannel`.
- `StartSongRecordPreview` is now `PlayArrangementDrumPreview`. It plays one
  drum sound.
- `ComputeRecordTempoValue` probably returns the song length in seconds. It
  keeps its name until that is confirmed.
