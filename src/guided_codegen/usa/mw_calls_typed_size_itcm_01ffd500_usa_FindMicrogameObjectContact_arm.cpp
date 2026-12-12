/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindMicrogameObjectContact itcm_01ffd500_usa_FindMicrogameObjectContact
/* NAMES END */
#include "wwdiy/microgame_engine.h"

#define IsObjectSlotUsed target_02030964
#define TestMicrogameObjectOverlap target_01ff97f0
extern "C" {
int IsObjectSlotUsed(u8 *game, int object),
    TestMicrogameObjectOverlap(MicrogameObject *, u8 *game, MicrogameObject *, int);
}

// Finds an object touching `object`, skipping `object` itself, the objects
// that hang from it (ruleFlags) and objects parked off screen. Stores the
// index in `found` (if not null) and returns 1, or returns 0.
extern "C" int FindMicrogameObjectContact(MicrogameRuntime *runtime,
                                          int object, int *found) {
  int mask = 1 << object;
  MicrogameObject *objects = runtime->objects;
  MicrogameObject *subject = &objects[object];
  for (int i = 0; i < MICROGAME_OBJECTS; ++i) {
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
