/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceMicrogameObjectInRegion itcm_01ffd5a8_usa_PlaceMicrogameObjectInRegion
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
/* NAMES END */
// Places an object at a random spot of the area (x1, y1)-(x2, y2), keeping
// its visible pixels inside. Unless `unrestricted`, tries up to `attempts`
// spots for one that touches no other object, falling back to the spot
// farthest from the others.
#include "wwdiy/microgame.h"

#define GetObjectAnimationByte target_02030fec
#define IsObjectSlotUsed target_02030964
#define RandomRange RandomRangeInclusive_01ff80b4
#define TestMicrogameObjectOverlap target_01ff97f0
extern "C" {
int GetObjectAnimationByte(u8 *game, int object),  // size: (n + 1) * 16 px
    IsObjectSlotUsed(u8 *game, int object),
    RandomRange(RandomState *, int low, int high),  // inclusive
    TestMicrogameObjectOverlap(MicrogameObject *, u8 *game, MicrogameObject *, int);
}
static inline int pixel(int pos) { return (pos + OFF_SCREEN) / 4096 - 65536; }

extern "C" void PlaceMicrogameObjectInRegion(MicrogameRuntime *s, int id,
                                                               int x1, int y1,
                                                               int x2, int y2,
                                                               bool unrestricted,
                                                               int attempts) {
  MicrogameObject *obj = &s->objects[id];
  obj->movementArgs[MOVE_AREA_LEFT] = x1;
  obj->movementArgs[MOVE_AREA_TOP] = y1;
  obj->movementArgs[MOVE_AREA_RIGHT] = x2;
  obj->movementArgs[MOVE_AREA_BOTTOM] = y2;
  // Shrink the area by half the art size, less the art's empty margins.
  int side = (GetObjectAnimationByte(s->game, id) + 1) * 16;
  int art = s->objects[id].art;
  x1 = x1 + side / 2 - s->objects[id].contactLeft[art];
  x2 = x2 - side / 2 + s->objects[id].contactRight[art] + 1;
  y1 = y1 + side / 2 - s->objects[id].contactTop[art];
  y2 = y2 - side / 2 + s->objects[id].contactBottom[art] + 1;
  if (x1 > x2)
    x1 = x2 = (x1 + x2) / 2;
  if (y1 > y2)
    y1 = y2 = (y1 + y2) / 2;
  int x = 0, y = 0;
  if (unrestricted) {
    x = RandomRange(&s->random, x1, x2);
    y = RandomRange(&s->random, y1, y2);
  } else {
    int best = 0;
    for (int n = 0; n < attempts; ++n) {
      int cx = RandomRange(&s->random, x1, x2);
      int cy = RandomRange(&s->random, y1, y2);
      int nearest = 4096;
      s->objects[id].x = cx << 12;
      s->objects[id].y = cy << 12;
      bool overlap = false;
      for (int i = 0; i < 15; ++i) {
        if (id == i || !IsObjectSlotUsed(s->game, i))
          continue;
        MicrogameObject *other = &s->objects[i];
        if (other->x == OFF_SCREEN || other->y == OFF_SCREEN)
          continue;
        if (TestMicrogameObjectOverlap(&s->objects[id], s->game, other, 1))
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
  s->objects[id].x = x << 12;
  s->objects[id].y = y << 12;
  s->objects[id].velocityX = 0;
  s->objects[id].velocityY = 0;
}
