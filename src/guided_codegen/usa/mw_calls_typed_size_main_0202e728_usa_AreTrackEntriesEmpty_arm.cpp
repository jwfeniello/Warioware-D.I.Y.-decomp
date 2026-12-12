/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMusicPatternEmpty main_0202e728_usa_AreTrackEntriesEmpty
/* NAMES END */
#include "wwdiy/music.h"

// Returns 1 when a music pattern has no notes and no drums.
extern "C" int IsMusicPatternEmpty(MusicPattern *pattern) {
  int i, j;
  for (i = 0; i < MUSIC_MELODIC_TRACKS; i++)
    for (j = 0; j < MUSIC_STEPS; j++)
      if (pattern->notes[i][j] != MUSIC_NO_NOTE)
        return 0;
  for (i = 0; i < MUSIC_DRUM_ROWS; i++)
    for (j = 0; j < MUSIC_STEPS; j++)
      if (pattern->drums[i][j] != MUSIC_NO_NOTE)
        return 0;
  return 1;
}
