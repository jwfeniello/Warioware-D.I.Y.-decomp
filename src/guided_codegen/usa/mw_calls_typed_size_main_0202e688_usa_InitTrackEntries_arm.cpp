/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitBlankMusicPattern main_0202e688_usa_InitTrackEntries
/* NAMES END */
#include "wwdiy/music.h"

// Makes a blank music pattern: no notes and no drums, volume index 3, pan
// centred (index 2), instrument 0 and drum kit 0, and extra[1] set (the mark
// of a blank pattern that IsGameTrackInUse tests).
extern "C" void InitBlankMusicPattern(MusicPattern *pattern) {
  int i, j, k;
  for (i = 0; i < MUSIC_MELODIC_TRACKS; i++)
    for (j = 0; j < MUSIC_STEPS; j++)
      pattern->notes[i][j] = MUSIC_NO_NOTE;
  for (k = 0; k < MUSIC_DRUM_ROWS; k++)
    for (i = 0; i < MUSIC_STEPS; i++)
      pattern->drums[k][i] = MUSIC_NO_NOTE;
  for (j = 0; j < MUSIC_TRACKS; j++) {
    pattern->volume[j] = 3;
    pattern->pan[j] = 2;
    pattern->instrument[j] = 0;  // instrument[4] is drum_kit
  }
  pattern->extra[1] = 1;
}
