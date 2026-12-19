/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearMovedNotes ov018_021e99a8_usa_ClearMovedNotes
#define gMusicEditSong target_021a2c50
#define gMusicEditTrack target_021a2c48
#define gMusicEditPatternIndex target_021a2bac
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
}
/* Copies `size` bytes from `source` to `destination`. */
extern "C" void MI_CpuCopy8(void *source, void *destination, unsigned size);

/* The 8 rows of 32 steps (4 melodic tracks, then 4 drum rows) of the pattern
 * being edited. The retail code adds the 7-byte song header after the pattern
 * offset; gMusicEditSong->patterns[...] compiles differently here. */
#define EDIT_ROWS ((signed char (*)[MUSIC_STEPS])((signed char *)gMusicEditSong \
    + gMusicEditPatternIndex * sizeof(MusicPattern) + MUSIC_SONG_PATTERNS_OFFSET))

/* While a selection is shown (NOTE_SELECT_SELECTED): restores the edited
 * track of the pattern being edited (all four drum rows for the rhythm
 * track) from backups[3], saved when the selection was made, then clears
 * the steps the selection covers after its move (moveX). */
extern "C" void ClearMovedNotes(NoteEditor *editor) {
  if (editor->selectState != NOTE_SELECT_SELECTED)
    return;
  if (gMusicEditTrack != MUSIC_RHYTHM_TRACK) {
    MI_CpuCopy8(editor->backups[3].notes[gMusicEditTrack],
               gMusicEditSong->patterns[gMusicEditPatternIndex].notes[gMusicEditTrack], MUSIC_STEPS);
    int dx = editor->moveX, first = editor->firstVisibleStep;
    int end = first + (editor->selectRight + dx) / NOTE_EDITOR_STEP_WIDTH;
    {
      int step = first + (editor->selectLeft + dx) / NOTE_EDITOR_STEP_WIDTH;
      for (; step < end; ++step) {
        if (step >= 0 && step < MUSIC_STEPS)
          EDIT_ROWS[gMusicEditTrack][step] = MUSIC_NO_NOTE;
      }
    }
  } else {
    MusicPattern *pattern = &gMusicEditSong->patterns[gMusicEditPatternIndex];
    MI_CpuCopy8(editor->backups[3].drums, pattern->drums, sizeof(pattern->drums));
    int dx = editor->moveX, first = editor->firstVisibleStep;
    int end = first + (editor->selectRight + dx) / NOTE_EDITOR_STEP_WIDTH;
    for (int step = first + (editor->selectLeft + dx) / NOTE_EDITOR_STEP_WIDTH; step < end; ++step) {
      if (step >= 0 && step < MUSIC_STEPS)
        for (int row = 0; row < MUSIC_DRUM_ROWS; ++row)
          EDIT_ROWS[MUSIC_MELODIC_TRACKS + row][step] = MUSIC_NO_NOTE;
    }
  }
}
