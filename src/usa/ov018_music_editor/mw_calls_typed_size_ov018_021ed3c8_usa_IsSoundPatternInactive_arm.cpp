/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsPatternInUse ov018_021ed3c8_usa_IsSoundPatternInactive
#define IsMusicPatternEmpty target_0202e728
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"
extern "C" int IsMusicPatternEmpty(MusicPattern *);

/* Returns 0 for a blank pattern: one whose entries are all empty
 * (IsMusicPatternEmpty) and whose extra[1] is set, as InitTrackEntries
 * leaves it. Returns 1 for every other pattern, so despite the name it
 * tells whether pattern `index` of `song` is in use. */
extern "C" int IsPatternInUse(MusicSong *song, int index) {
  int blank = 0;
  MusicPattern *pattern = &song->patterns[index];
  /* extra[1] is read unsigned, as the retail code does. */
  if (IsMusicPatternEmpty(pattern) && ((u8 *)pattern->extra)[1])
    blank = 1;
  return !blank;
}
