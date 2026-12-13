/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveDuplicateDrumNotes ov018_021eb550_usa_RemoveDuplicateDrumNotes
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex;
}

/* Rhythm hit `row` at `step` of the pattern being edited, addressed from the
 * start of the song. The retail code computes the address in this order;
 * writing it as patterns[...].drums[row][step] compiles differently. */
#define EDIT_DRUM(row) (*(signed char *)((u8 *)gMusicEditSong + gMusicEditPatternIndex * sizeof(MusicPattern) + step \
    + (row) * MUSIC_STEPS + MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_DRUMS_OFFSET))

/* Cleans up the rhythm hits at one step of the pattern being edited: a hit
 * that repeats a drum already in a lower row is removed, then the remaining
 * hits move down so they fill the lowest rows. */
extern "C" void RemoveDuplicateDrumNotes(NoteEditor *editor, int step) {
  int row;
  for (row = MUSIC_DRUM_ROWS - 1; row >= 1; row--) {
    for (int lower = row - 1; lower >= 0; lower--) {
      MusicPattern *pattern = &gMusicEditSong->patterns[gMusicEditPatternIndex];
      int offset = row * MUSIC_STEPS + step; /* drums[row][step] */
      if ((pattern->drums[0] + offset)[0] != MUSIC_NO_NOTE &&
          (pattern->drums[0] + offset)[0] == pattern->drums[lower][step]) {
        pattern->drums[row][step] = MUSIC_NO_NOTE;
        break;
      }
    }
  }
  for (row = 0; row < MUSIC_DRUM_ROWS - 1; row++) {
    if (EDIT_DRUM(row) == MUSIC_NO_NOTE) {
      for (int i = row; i < MUSIC_DRUM_ROWS - 1; i++) {
        MusicPattern *pattern = &gMusicEditSong->patterns[gMusicEditPatternIndex];
        pattern->drums[i][step] = pattern->drums[i + 1][step];
      }
      EDIT_DRUM(MUSIC_DRUM_ROWS - 1) = MUSIC_NO_NOTE;
    }
  }
}
