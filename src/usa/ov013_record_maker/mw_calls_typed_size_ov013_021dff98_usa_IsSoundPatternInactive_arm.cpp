/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsRecordPatternUsed ov013_021dff98_usa_IsSoundPatternInactive
#define IsMusicPatternEmpty target_0202e728
/* NAMES END */
#include "wwdiy/music.h"
typedef unsigned char u8;

/* MusicPattern.extra[1]: 1 in a blank pattern (InitBlankMusicPattern). */
#define PATTERN_BLANK_FLAG 1

extern "C" int IsMusicPatternEmpty(MusicPattern *);

/* Whether pattern `index` of the song is in use: 0 only when it has no
 * notes and no drums (IsMusicPatternEmpty) and is still marked blank,
 * 1 otherwise. The name says the opposite; see the renames file. */
extern "C" int IsRecordPatternUsed(MusicSong *song,
                                                         int index) {
  int unused = 0;
  MusicPattern *pattern = &song->patterns[index];
  /* The flag is read as an unsigned byte; a (u8) cast of the signed
   * member still compiles to a signed load here. */
  if (IsMusicPatternEmpty(pattern) && *(u8 *)&pattern->extra[PATTERN_BLANK_FLAG])
    unused = 1;
  return !unused;
}
