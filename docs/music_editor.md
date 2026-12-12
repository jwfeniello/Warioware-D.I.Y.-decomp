# Music editor objects (ov018)

ov018 holds two large scene objects:

- **Note editor:** about 0x2C000 bytes. It edits one pattern on the score grid,
  with the keyboard, the rhythm view, track settings and copy/paste.
- **Arrangement scene:** built by `ConstructSongArrangementScene`. It edits the
  song: the order of the 24 patterns, the song length, tempo, playback and the
  instrument, volume and pan pickers.

Functions from `021ec4d4` upward mostly take the arrangement scene.

These fields were found while cleaning up the ov018 sources. Each one is
supported by at least one function, and most by several. The sources still
use offsets, often through a file-local macro, and comments name the
fields. A shared struct comes next. Where cleanups disagreed, the entry says
so. Song data types are in [include/wwdiy/music.h](../include/wwdiy/music.h),
and the byte layout is in [diy_music_format.md](diy_music_format.md).

Most widgets are 0x170-byte control objects:

| Offset in control | Meaning |
| --- | --- |
| +0x14, +0x16 | x and y (s16) |
| +0x20 | flags. Bit 0x80 is toggled next to the visibility calls, so it is probably hidden or disabled. |
| +200 | sprite image |

## Note editor

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x94` | callback (8 bytes) | Set to the empty callback `020bfc00` |
| `0x26C2` (s16) | tool or mode | `HandleScoreGridNoteTouch` switches on it: 0 draw, 1 erase, 2 select. When it is 3, notes come from the microphone: volume is halved and the touch setup changes. *The cleanups disagreed on its name.* |
| `0x4B8D` bit 6 | input blocked | The grid touch handlers return early when it is set |
| `0xAFC8` (s16) | score scroll x | 120 - first visible step × 12 |
| `0xB08C` | note sprites, 0x170 each | Index step + row × 32. y = 72 - slot × 6 for notes, or 72 - id × 11 for drums. Animation 83 + drum id. |
| `0x16964` | beat widgets [8] | |
| `0x1BB3C` | drum icons [14] | Idle animation 83 + drum, played 152 + drum |
| `0x1D034` | keyboard keys [25], 0x170 each | Idle animation 248 + 2 × `021fb13c[key]`, played 249 + … |
| `0x2347C` | sound-effect player | `PlaySoundEffect` |
| `0x2348C` + track × 8 | sound handle per track | `0x234AC` is the rhythm track. `PlayMelodicTrackNote` and `PlayDrumTrackNote` start sequences on these. |
| `0x2B724` | copy of `gMusicEditTrack` | Set by `SelectMusicEditorTrack` |
| `0x2B744` | selection state | 1 = stretching a selection, 2 = selected, 3 = moving it. Paste works in 2 and 3. `ClearScoreSelection` sets 4. |
| `0x2B74C` | first visible step | 16 steps are visible, 12 px each |
| `0x2B754` / `0x2B758` | step being drawn (-1 for none) and its sprite | |
| `0x2B75C` | last touched note | `PlayTouchedKeyboardNote` plays only when the note changes |
| `0x2B76C` | value chosen in a picker | Stored into `instrument`, `volume` or `pan[track]`. The instrument is clamped to 47. |
| `0x2B77A` | reference song (header + 2 patterns) | `LoadSoundPatternPreview` fills it from a microgame file. `CompareTrackPhrase` compares against it. |
| `0x2B9A9`, `0x2BABD`, `0x2BBD1`, `0x2BCE5` | four `MusicPattern` copies | `0x2BBD1` is saved when track settings open. `RestoreSongNoteBackup` copies the notes of `0x2BCE5` back into the edited pattern. |
| `0x2BDF9` / `0x2BE09` | clipboard: notes [16], drums [4][16] | Filled by `CopySelectedNotes` |
| `0x2BE4C` | timing block | `+0x4` option, `+0x8` BPM, `+0xC` step (negative during the mic count-in), `+0x14` play position (0x7800 per step), `+0x18` step reached |
| `0x2BEF8`–`0x2BF20` | selection | Touch x/y, left, top, right (pixels, 12 per step), move offset x/y, track (-1 for none), first step, end step (exclusive) |

## Arrangement scene

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x2578` + track × 8 | sound handle per track | |
| `0x2598` | drum preview sound handle | `StartSongRecordPreview` plays sequence archive 6, kit × 14 + drum |
| `0x25A0` | sound-effect player | |
| `0xE66C` | widgets, 0x170 each | Index 25 + slot is the bar for arrangement slot `slot`. Callback at +0xB4. The palette is in bits 12–15 of +0x164. |
| `0x108EC` | end-marker widget | |
| `0x12E60` / `0x12E62` | playhead x/y | 240 px per row of 12 patterns |
| `0x13204` | beat marks [5 tracks × 11] | |
| `0x18874`, `0x189E4`, `0x18B54` | playback time digits (m, ss) | Animation 0x185 + digit, 0x18F for blank |
| `0x1C5CC` | mode | 0 normal, 1, 2 (bar selected), 3 (dragging a bar), 4 (dragging the end marker), 5 (highlighting) |
| `0x1C5D4`–`0x1C5DC` | tempo slider drag: slider x, touch x, last x | `BeginSoundControlEdit`, `DragTempoSlider` |
| `0x1C5E4` | tempo timing block | `InitTempoTiming(…, slot * 32)` |
| `0x1C5EC` | BPM | 60 + 10 × tempo, or 120 |
| `0x1C5F0` | song step | pattern × 32 + step |
| `0x1C5F8` / `0x1C600` | song time / shown time | 0xF0000 per pattern at 120 BPM. The shown time moves toward the song time each frame. *The cleanups read these two slightly differently.* |
| `0x1C604` | slot to select, or copy source | |
| `0x1C608` / `0x1C60C` | dragged slot / drop slot (-1 for none) | `MoveSongRecord(from, to)` |
| `0x1C610` / `0x1C614` | end marker start / current count | Written back to `pattern_count` on drop |
| `0x1C618` / `0x1C61C` | grab offset x/y | |
| `0x1C620` | beat masks [5][192] | Per track and beat; bit n = step n |
| `0x1C9E8` / `0x1E9E8` | whole-song snapshots, probably undo / redo | `MemCopyAsm(source, destination, 0x19E7)` |
| `0x209E8` / `0x209E9` | undo / redo available | Choose the button animation |
| `0x209EC` | track in the picker | 0–3 melodic, 4 rhythm |
| `0x209F0` | picker kind | 0 instrument, 1 volume, 2 pan |
| `0x20A00` / `0x20A18` / `0x20A30` | instrument / volume / pan for each of the 24 patterns | Compared with the song when a picker closes; an undo snapshot is saved if any differ |
| `0x20A48` | tempo saved when a drag starts | |
| `0x20A64` | song copy taken when a picker opens | |
| `0x22455`–`0x22457` | bar drag allowed / active, end marker drag active | |

## Globals

| Address | Meaning |
| --- | --- |
| `020C0B60` | tempo index, or -1 for 120 BPM |
| `021A2BE4` | pattern to copy a track from, or -1 |
| `021A2BF4` | highlighted slot in mode 5 |
| `021A2BFC` | selected slot. `PrepareSongEditorExit` copies it to `gMusicEditPatternIndex`. |
| `021A2C24` | edit permission: 0 everything, 1 nothing, anything else follows the song's `reserved` flags |
| `021FB120` / `021FB128` | pan table (signed) / volume table {0, 32, 64, 96, 127} |

When `gMusicEditSong` is null, the editor uses the microgame buffer + 0xB95A,
so `patterns[0]` lands at +0xB961, the microgame's one pattern.

## Renamed after the cleanup

- `BackupSongNoteData` is now `RestoreSongNoteBackup`. It copies from the
  backup into the song.
- `ApplyTrackInstrumentToChannel` is now `ApplyTrackVolumeToChannel`.
- `StartSongRecordPreview` is now `PlayArrangementDrumPreview`. It plays one
  drum sound.
- `ComputeRecordTempoValue` probably returns the song length in seconds. It
  keeps its name until that is confirmed.
