/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasBlankPatternSlot ov018_021f7958_usa_HasActiveSoundPattern
#define gMusicSong target_021a2c1c
#define IsPatternInUse target_021ed3c8
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
/* volatile makes the compiler reload the pointer each time, as retail does. */
extern MusicSong *volatile gMusicSong;
int IsPatternInUse(MusicSong *, int);
}

/* Returns 1 if some pattern slot of the song is blank, 0 otherwise.
 * IsPatternInUse returns 1 for every non-blank pattern,
 * so the names say the opposite (renames proposed). Callers show the copy
 * button usedSlotButtons[0] only while this returns 1. `scene` is not used. */
extern "C" int HasBlankPatternSlot(ArrangementScene *scene) {
  /* (u8): retail reads the slot count unsigned. */
  for (int slot = 0; slot < (u8)gMusicSong->pattern_slots; ++slot) {
    if (!IsPatternInUse(gMusicSong, slot))
      return 1;
  }
  return 0;
}
