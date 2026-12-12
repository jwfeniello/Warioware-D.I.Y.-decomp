/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindMicrogameObjectContact itcm_01ffd500_usa_FindMicrogameObjectContact
/* NAMES END */
// Finds an object touching `object`, skipping objects linked to it by the
// rule flags and objects parked off screen. Stores its index in `found`.
#include "wwdiy/microgame.h"

#define IsObjectSlotUsed target_02030964
#define TestMicrogameObjectOverlap target_01ff97f0
extern "C" {
int IsObjectSlotUsed(u8 *game, int object),
    TestMicrogameObjectOverlap(MicrogameObject *, u8 *game, MicrogameObject *, int);
}

extern "C" int FindMicrogameObjectContact(MicrogameRuntime *runtime,
                                                            int object,
                                                            int *found) {
  int mask = 1 << object;
  MicrogameObject *objects = runtime->objects;
  MicrogameObject *subject = &objects[object];
  for (int i = 0; i < 15; ++i) {
    if (runtime->ruleFlags[i] & mask)
      continue;
    if (!IsObjectSlotUsed(runtime->game, i))
      continue;
    MicrogameObject *other = &objects[i];
    if (other->x == OFF_SCREEN || other->y == OFF_SCREEN)
      continue;
    if (TestMicrogameObjectOverlap(subject, runtime->game, other, 0)) {
      if (found)
        *found = i;
      return 1;
    }
  }
  return 0;
}
