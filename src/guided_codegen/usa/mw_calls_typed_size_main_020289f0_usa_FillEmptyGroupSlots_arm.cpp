/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillEmptyGroupSlots main_020289f0_usa_FillEmptyGroupSlots
/* NAMES END */
// Gives every placeholder slot (0xe000) of a group the id `id`.
#include "wwdiy/save.h"

#define SLOT_PLACEHOLDER 0xe000

extern "C" void FillEmptyGroupSlots(SaveRecord *save, int group,
                                                      int id) {
  if (id == -1)
    return;
  {
    for (int i = 0; i < 91; ++i) {
      u16 entry = save->groupSlots[group][i];
      if (entry == SLOT_PLACEHOLDER)
        save->groupSlots[group][i] = ((u16)((id & 255) + 1));
    }
  }
}
