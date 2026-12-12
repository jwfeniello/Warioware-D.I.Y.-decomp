/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasActiveSoundPattern ov018_021f7958_usa_HasActiveSoundPattern
#define gMusicSong target_021a2c1c
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"
extern "C" {
/* volatile makes the compiler reload the pointer each time, as retail does. */
extern MusicSong *volatile gMusicSong;
int IsSoundPatternInactive_021ed3c8(MusicSong *, int);
}

/* Returns 1 if any pattern slot of the song is not inactive
 * (IsSoundPatternInactive_021ed3c8), 0 otherwise. */
extern "C" int HasActiveSoundPattern() {
  /* (u8): retail reads the slot count unsigned. */
  for (int slot = 0; slot < (u8)gMusicSong->pattern_slots; ++slot) {
    if (!IsSoundPatternInactive_021ed3c8(gMusicSong, slot))
      return 1;
  }
  return 0;
}
