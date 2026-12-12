/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountMicrogameObjectOams main_020345d4_usa_recovered_types
#define IsObjectSlotUsed target_02030964
#define GetObjectSize target_02030fec
/* NAMES END */
#include "wwdiy/microgame_engine.h"
typedef int s32;

extern s32 IsObjectSlotUsed();
extern u8 GetObjectSize();   /* the art size n */

/* 48 x 48 art takes four OBJs (BuildObjectSpriteAttributes). */
#define OAMS_48 4

/* Counts the OAM entries the game's objects take: for every used object
 * four for 48 x 48 art, else one, plus extraOams. 0 without a game.
 * AnimateSceneChildSprites shows only as many particles as are left of
 * DISPLAY_OAM_BUDGET. */
int CountMicrogameObjectOams(MicrogameDisplay *display)

{
  u8 artSize;
  int used;
  int count;
  int object;

  if (display->game == 0) {
    return 0;
  }
  count = 0;
  object = 0;
  do {
    used = IsObjectSlotUsed(display->game,object);
    if (used != 0) {
      artSize = GetObjectSize(display->game,object);
      if (artSize == DISPLAY_ART_SIZE_48) {
        count = count + OAMS_48;
      } else {
        count = count + 1;
      }
      count = count + display->extraOams;
    }
    object = object + 1;
  } while (object < MICROGAME_OBJECTS);
  return count;
}
