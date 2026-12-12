/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearMovedNotes ov018_021e99a8_usa_ClearMovedNotes
#define gMusicEditSong target_021a2c50
#define gMusicEditTrack target_021a2c48
#define gMusicEditPatternIndex target_021a2bac
#define MemCopyAsm target_020956d8
#define gMessageBank target_021a2760
#define ConfigureScoreTouchRegion target_021ea214
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define SetPromptTextImmediate target_02039814
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define CopyTrackSettingsFromEditor target_021e973c
#define PlaySoundEditorOpenCloseSound target_021e9834
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"

extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
extern u8 gMessageBank[];
void ConfigureScoreTouchRegion(u8 *), SetMusicSettingSpriteFrame107(u8 *, int),
    SetMusicSettingSpriteFrame10C(u8 *, int), SetPromptTextImmediate(u8 *, int),
    SetSoundEditorPanelFlags_021e6f48(u8 *, int), CopyTrackSettingsFromEditor(u8 *), PlaySoundEditorOpenCloseSound(u8 *);
int GetMessageString(u8 *, int);
}
/* Copies `size` bytes from `source` to `destination`. */
extern "C" void MemCopyAsm(void *source, void *destination, unsigned size);

/* Editor fields used here. */
#define SELECT_STATE(e)       (*(int *)((e) + 0x2b744)) /* 2: a selection exists */
#define FIRST_VISIBLE_STEP(e) (*(int *)((e) + 0x2b74c))
#define SELECT_LEFT(e)        (*(int *)((e) + 0x2bf00)) /* selection rectangle, grid pixels */
#define SELECT_RIGHT(e)       (*(int *)((e) + 0x2bf08))
#define SELECT_OFFSET_X(e)    (*(int *)((e) + 0x2bf10)) /* how far the selection was dragged */
/* 0x2BCE5: a MusicPattern copy saved before the move (notes; drums at 0x2BD65).
 * Byte offsets are kept below because the struct form compiles differently. */
#define STEP_WIDTH 12 /* pixels per step in the grid */

/* The 8 rows of 32 steps (4 melodic tracks, then 4 drum rows) of the pattern
 * being edited. The retail code adds the 7-byte song header after the pattern
 * offset; gMusicEditSong->patterns[...] compiles differently here. */
#define EDIT_ROWS ((signed char (*)[MUSIC_STEPS])((signed char *)gMusicEditSong \
    + gMusicEditPatternIndex * sizeof(MusicPattern) + MUSIC_SONG_PATTERNS_OFFSET))

/* While a selection is being moved: restores the edited track of the pattern
 * being edited (all four drum rows for the rhythm track) from the copy saved
 * at 0x2BCE5, then clears the steps the selection now covers. */
extern "C" void ClearMovedNotes(u8 *editor) {
  if (SELECT_STATE(editor) != 2)
    return;
  if (gMusicEditTrack != 4) {
    MemCopyAsm(editor + 0x2bce5 + gMusicEditTrack * MUSIC_STEPS,
               gMusicEditSong->patterns[gMusicEditPatternIndex].notes[gMusicEditTrack], MUSIC_STEPS);
    int dx = SELECT_OFFSET_X(editor), first = FIRST_VISIBLE_STEP(editor);
    int end = first + (SELECT_RIGHT(editor) + dx) / STEP_WIDTH;
    {
      int step = first + (SELECT_LEFT(editor) + dx) / STEP_WIDTH;
      for (; step < end; ++step) {
        if (step >= 0 && step < MUSIC_STEPS)
          EDIT_ROWS[gMusicEditTrack][step] = MUSIC_NO_NOTE;
      }
    }
  } else {
    MusicPattern *pattern = &gMusicEditSong->patterns[gMusicEditPatternIndex];
    MemCopyAsm(editor + 0x2bd65, pattern->drums, sizeof(pattern->drums));
    int dx = SELECT_OFFSET_X(editor), first = FIRST_VISIBLE_STEP(editor);
    int end = first + (SELECT_RIGHT(editor) + dx) / STEP_WIDTH;
    for (int step = first + (SELECT_LEFT(editor) + dx) / STEP_WIDTH; step < end; ++step) {
      if (step >= 0 && step < MUSIC_STEPS)
        for (int row = 0; row < MUSIC_DRUM_ROWS; ++row)
          EDIT_ROWS[MUSIC_MELODIC_TRACKS + row][step] = MUSIC_NO_NOTE;
    }
  }
}
