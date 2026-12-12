/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopySelectedNotes ov018_021e9c48_usa_CopySelectedNotes
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditTrack target_021a2c48
#define gMusicEditSong target_021a2c50
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
}

/* Copies the selected steps of the edited track into the clipboard
 * (clipNotes, or clipDrums for the rhythm track). The selection runs from
 * selectLeft to selectRight (12 px per step) on top of firstVisibleStep;
 * at most 16 steps are expected. The clipboard is cleared to
 * MUSIC_NO_NOTE first, and steps outside 0-31 are skipped. */
extern "C" void CopySelectedNotes(NoteEditor *editor) {
  for (int i = 0; i < 16; ++i) {
    editor->clipNotes[i] = MUSIC_NO_NOTE;
    for (int row = 0; row < MUSIC_DRUM_ROWS; ++row)
      editor->clipDrums[row][i] = MUSIC_NO_NOTE;
  }
  int first_step = editor->firstVisibleStep;
  int from = first_step + editor->selectLeft / NOTE_EDITOR_STEP_WIDTH,
      to = first_step + editor->selectRight / NOTE_EDITOR_STEP_WIDTH;
  if (gMusicEditTrack != MUSIC_RHYTHM_TRACK) {
    for (int step = from; step < to; ++step)
      if (step >= 0 && step < MUSIC_STEPS) {
        /* patterns[gMusicEditPatternIndex].notes[gMusicEditTrack][step],
         * computed as an integer address to match the retail code. */
        long note = (long)(((long)gMusicEditSong + gMusicEditPatternIndex * (long)sizeof(MusicPattern)) +
                           (gMusicEditTrack << 5));
        note += step;
        editor->clipNotes[step - from] = ((signed char *)note)[MUSIC_SONG_PATTERNS_OFFSET];
      }
  } else {
    for (int step = from; step < to; ++step)
      if (step >= 0 && step < MUSIC_STEPS)
        for (int row = 0; row < MUSIC_DRUM_ROWS; ++row)
          /* patterns[gMusicEditPatternIndex].drums[row][step], in the
           * retail operand order. */
          editor->clipDrums[row][step - from] =
              (step + (signed char *)&gMusicEditSong->patterns[gMusicEditPatternIndex] +
               (row << 5))[MUSIC_PATTERN_DRUMS_OFFSET];
  }
}
