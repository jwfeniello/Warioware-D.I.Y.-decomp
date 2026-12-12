/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillEmptyGroupSlots main_020289f0_usa_FillEmptyGroupSlots
/* NAMES END */
#include "wwdiy/save.h"

// Gives every placeholder slot (SLOT_PLACEHOLDER) of kind `kind` the id `id`.
// Does nothing when `id` is -1.
extern "C" void FillEmptyGroupSlots(SaveRecord *save, int kind, int id) {
  if (id == -1)
    return;
  {
    for (int i = 0; i < 91; ++i) {
      u16 entry = save->groupSlots[kind][i];
      if (entry == SLOT_PLACEHOLDER)
        save->groupSlots[kind][i] = ((u16)((id & 255) + 1));
    }
  }
}
