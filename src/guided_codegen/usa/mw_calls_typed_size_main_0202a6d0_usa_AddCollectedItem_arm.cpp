/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AddCollectedItem main_0202a6d0_usa_AddCollectedItem
/* NAMES END */
// Adds item `item` (1-based) to the collection. Fails if it is already
// owned, the collection is full, or ten items were already collected today
// (unless `ignoreLimit`).
#include "wwdiy/save.h"

extern "C" int AddCollectedItem(SaveRecord *save, int item,
                                                  int ignoreLimit) {
  if (item - 1 < 0)
    return 0;
  if (!ignoreLimit && save->itemsToday >= 10)
    return 0;
  u8 count = save->collectedCount;
  if (count >= 128)
    return 0;
  for (int i = 0; i < count; ++i)
    if (save->collectedOrder[i] == item - 1)
      return 0;
  save->collectedOwned[item - 1] = 1;
  save->collectedOrder[save->collectedCount] = item - 1;
  ++save->collectedCount;
  ++save->itemsToday;
  return 1;
}
