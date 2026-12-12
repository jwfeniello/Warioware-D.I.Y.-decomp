/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindAnimationContactBounds itcm_01ff94c8_usa_FindAnimationContactBounds
#define GetObjectSize target_02030fec
/* NAMES END */
#include "wwdiy/microgame.h"

#define GetObjectAnimationByte GetObjectSize
extern "C" int GetObjectAnimationByte(u8 *game, int object);  // size: (n + 1) * 16 px

// Measures the empty margins around each art's all-frames contact mask, used
// to keep objects inside the screen. An empty mask gets zero margins.
extern "C" void FindAnimationContactBounds(MicrogameObject *object,
                                                             u8 *game) {
  int size = (GetObjectAnimationByte(game, object->index) + 1) * 16;
  for (int anim = 0; anim < 4; ++anim) {
    MaskRow *rows = object->masks[anim][4].rows;
    for (object->contactTop[anim] = 0; object->contactTop[anim] < size; ++object->contactTop[anim]) {
      if (rows[object->contactTop[anim]])
        break;
    }
    for (object->contactBottom[anim] = 0; object->contactBottom[anim] < 64; ++object->contactBottom[anim]) {
      if (rows[size - object->contactBottom[anim] - 1])
        break;
    }
    MaskRow columns = 0;
    for (int y = 0; y < size; ++y)
      columns |= rows[y];
    MaskRow work = columns;
    for (object->contactLeft[anim] = 0; object->contactLeft[anim] < size; ++object->contactLeft[anim]) {
      if (columns & 1)
        break;
      columns >>= 1;
    }
    work = work << (64 - size);
    for (object->contactRight[anim] = 0; object->contactRight[anim] < size; ++object->contactRight[anim]) {
      if (work & (1ULL << 63))
        break;
      work <<= 1;
    }
    if (size == object->contactTop[anim]) {
      object->contactTop[anim] = 0;
      object->contactBottom[anim] = 0;
      object->contactLeft[anim] = 0;
      object->contactRight[anim] = 0;
    }
  }
}
