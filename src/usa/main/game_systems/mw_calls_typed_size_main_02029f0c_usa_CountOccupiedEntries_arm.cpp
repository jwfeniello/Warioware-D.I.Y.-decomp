/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountObtainedItems main_02029f0c_usa_CountOccupiedEntries
/* NAMES END */
#include "wwdiy/save.h"

// Counts the built-in items of kind `kind` that are obtained but not done
// (status 1 or 2).
extern "C" int CountObtainedItems(SaveRecord *save, int kind) {
  int count = 0;
  for (int i = 0; i < SAVE_ITEMS; ++i) {
    int status = save->itemStatus[kind][i];
    if (status != ITEM_NONE && status != ITEM_ARRIVED)
      ++count;
  }
  return count;
}
