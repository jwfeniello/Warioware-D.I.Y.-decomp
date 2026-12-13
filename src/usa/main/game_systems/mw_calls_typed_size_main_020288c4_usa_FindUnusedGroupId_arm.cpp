/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindUnusedGroupId main_020288c4_usa_FindUnusedGroupId
/* NAMES END */
#include "wwdiy/save.h"

#define GetSaveGroupEntry target_0202a448
extern "C" int GetSaveGroupEntry(SaveRecord *, int kind, int i);  // extraSlots[i], 0 unless kind 0

// Note: retail evaluates `entry` twice, so this stays a macro.
#define HOLDS(entry, id) (((entry) & SLOT_FLAGS) == 0 && (id) == SLOT_ID(entry))

// Returns the lowest id (0-127) not held by any slot entry of kind `kind`
// (pair slots, the main slots, the extra slots of kind 0 and the small
// slots), or -1 when all are taken.
extern "C" int FindUnusedGroupId(SaveRecord *save, int kind) {
  for (int id = 0; id < SLOT_IDS; ++id) {
    for (int i = 0; i < 2; ++i)
      if (HOLDS(save->groupPairSlots[kind][i], id))
        goto inUse;
    for (int i = 0; i < 91; ++i)
      if (HOLDS(save->groupSlots[kind][i], id))
        goto inUse;
    for (int i = 0; i < 30; ++i)
      if (HOLDS(GetSaveGroupEntry(save, kind, i), id))
        goto inUse;
    for (int i = 0; i < 3; ++i)
      if (HOLDS(save->smallSlots[kind][i], id))
        goto inUse;
    return id;
  inUse:;
  }
  return -1;
}
