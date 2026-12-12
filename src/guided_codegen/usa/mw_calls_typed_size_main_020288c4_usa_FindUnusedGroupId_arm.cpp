/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindUnusedGroupId main_020288c4_usa_FindUnusedGroupId
/* NAMES END */
// Returns the lowest id (0-127) not held by any slot entry of `group`, or -1.
#include "wwdiy/save.h"

#define GetSaveGroupEntry target_0202a448
extern "C" int GetSaveGroupEntry(SaveRecord *, int group, int i);

// Note: retail evaluates `entry` twice, so this stays a macro.
#define HOLDS(entry, id) (((entry) & SLOT_FLAGS) == 0 && (id) == SLOT_ID(entry))

extern "C" int FindUnusedGroupId(SaveRecord *save, int group) {
  for (int id = 0; id < 128; ++id) {
    for (int i = 0; i < 2; ++i)
      if (HOLDS(save->groupPairSlots[group][i], id))
        goto inUse;
    for (int i = 0; i < 91; ++i)
      if (HOLDS(save->groupSlots[group][i], id))
        goto inUse;
    for (int i = 0; i < 30; ++i)
      if (HOLDS(GetSaveGroupEntry(save, group, i), id))
        goto inUse;
    for (int i = 0; i < 3; ++i)
      if (HOLDS(save->smallSlots[group][i], id))
        goto inUse;
    return id;
  inUse:;
  }
  return -1;
}
