/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceMicrogameObjectInRegion itcm_01ffd5a8_usa_PlaceMicrogameObjectInRegion
#define GetObjectSize target_02030fec
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
/* NAMES END */
#include "wwdiy/microgame_engine.h"

#define GetObjectAnimationByte GetObjectSize
#define IsObjectSlotUsed target_02030964
#define RandomRange RandomRangeInclusive_01ff80b4
#define TestMicrogameObjectOverlap target_01ff97f0
extern "C" {
int GetObjectAnimationByte(u8 *game, int object),  // size: (n + 1) * 16 px
    IsObjectSlotUsed(u8 *game, int object),
    RandomRange(RandomState *, int low, int high),  // inclusive
    TestMicrogameObjectOverlap(MicrogameObject *, u8 *game, MicrogameObject *, int);
}

// Whole pixels of a 20.12 position.
static inline int pixel(int pos) { return MICROGAME_WHOLE_PIXELS(pos); }

// Places an object at a random spot of the area (x1, y1)-(x2, y2), keeping
// its visible pixels inside, and stops it. The area is also stored as the
// object's MoveInArea area. Unless `unrestricted`, tries up to `attempts`
// spots for one that touches no other object, falling back to the spot
// whose nearest object is farthest away (squared distances count up to
// 4096, that is 64 pixels; ties go to the later spot).
extern "C" void PlaceMicrogameObjectInRegion(MicrogameRuntime *runtime, int index,
                                             int x1, int y1, int x2, int y2,
                                             bool unrestricted, int attempts) {
  MicrogameObject *obj = &runtime->objects[index];
  obj->movementArgs[MOVE_AREA_LEFT] = x1;
  obj->movementArgs[MOVE_AREA_TOP] = y1;
  obj->movementArgs[MOVE_AREA_RIGHT] = x2;
  obj->movementArgs[MOVE_AREA_BOTTOM] = y2;
  // Shrink the area by half the art size, less the art's empty margins.
  int side = MICROGAME_ART_SIZE(GetObjectAnimationByte(runtime->game, index));
  int art = runtime->objects[index].art;
  x1 = x1 + side / 2 - runtime->objects[index].contactLeft[art];
  x2 = x2 - side / 2 + runtime->objects[index].contactRight[art] + 1;
  y1 = y1 + side / 2 - runtime->objects[index].contactTop[art];
  y2 = y2 - side / 2 + runtime->objects[index].contactBottom[art] + 1;
  if (x1 > x2)
    x1 = x2 = (x1 + x2) / 2;
  if (y1 > y2)
    y1 = y2 = (y1 + y2) / 2;
  int x = 0, y = 0;
  if (unrestricted) {
    x = RandomRange(&runtime->random, x1, x2);
    y = RandomRange(&runtime->random, y1, y2);
  } else {
    int best = 0;
    for (int n = 0; n < attempts; ++n) {
      int cx = RandomRange(&runtime->random, x1, x2);
      int cy = RandomRange(&runtime->random, y1, y2);
      int nearest = 4096;
      runtime->objects[index].x = cx << 12;
      runtime->objects[index].y = cy << 12;
      bool overlap = false;
      for (int i = 0; i < MICROGAME_OBJECTS; ++i) {
        if (index == i || !IsObjectSlotUsed(runtime->game, i))
          continue;
        MicrogameObject *other = &runtime->objects[i];
        if (other->x == OFF_SCREEN || other->y == OFF_SCREEN)
          continue;
        if (TestMicrogameObjectOverlap(&runtime->objects[index], runtime->game, other, 1))
          overlap = true;
        int dx = cx - pixel(other->x), dy = cy - pixel(other->y);
        int dist = dx * dx + dy * dy;
        if (dist < nearest)
          nearest = dist;
      }
      if (!overlap) {
        x = cx;
        y = cy;
        break;
      }
      if (best <= nearest) {
        best = nearest;
        x = cx;
        y = cy;
      }
    }
  }
  runtime->objects[index].x = x << 12;
  runtime->objects[index].y = y << 12;
  runtime->objects[index].velocityX = 0;
  runtime->objects[index].velocityY = 0;
}
