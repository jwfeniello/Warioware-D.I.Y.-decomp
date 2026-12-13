/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TestObjectPixelAtPoint itcm_01ff9700_usa_TestObjectPixelAtPoint
#define GetObjectSize target_02030fec
/* NAMES END */
#include "wwdiy/microgame_engine.h"

#define GetObjectAnimationByte GetObjectSize
extern "C" int GetObjectAnimationByte(u8 *game, int object);  // size: (n + 1) * 16 px

// Returns whether the play-area point (x, y) lands on a solid pixel of the
// object's current frame.
extern "C" int TestObjectPixelAtPoint(MicrogameObject *object, u8 *game,
                                      int x, int y) {
  int side = MICROGAME_ART_SIZE(GetObjectAnimationByte(game, object->index));
  int px = MICROGAME_WHOLE_PIXELS(object->x);
  int py = MICROGAME_WHOLE_PIXELS(object->y);
  // Position of the point inside the art, whose centre is (px, py).
  int col = -((px - side / 2) - x);
  int row = -((py - side / 2) - y);
  if (row < 0)
    return 0;
  if (col < 0)
    return 0;
  if (row >= side)
    return 0;
  if (col >= side)
    return 0;
  MaskRow *rows = object->masks[object->art][object->frame].rows;
  MaskRow bit = 1ULL << col;
  MaskRow occupied = rows[row];
  int hit = 1;
  if (!(occupied & bit))
    hit = 0;
  return hit;
}
