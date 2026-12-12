/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TestObjectPixelAtPoint itcm_01ff9700_usa_TestObjectPixelAtPoint
/* NAMES END */
// Returns whether the screen point (x, y) lands on a solid pixel of the
// object's current frame.
#include "wwdiy/microgame.h"

#define GetObjectAnimationByte target_02030fec
extern "C" int GetObjectAnimationByte(u8 *game, int object);  // size: (n + 1) * 16 px

extern "C" int TestObjectPixelAtPoint(MicrogameObject *object, u8 *game,
                                                        int x, int y) {
  int side = (GetObjectAnimationByte(game, object->index) + 1) * 16;
  int px = (object->x + OFF_SCREEN) / 4096 - 65536;
  int py = (object->y + OFF_SCREEN) / 4096 - 65536;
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
