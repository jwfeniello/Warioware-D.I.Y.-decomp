#include "wwdiy/save.h"

// Counts the built-in items of one 18-item row of kind `kind` that are
// obtained but not done (status 1 or 2).
extern "C" int CountObtainedRowItems(SaveRecord *save, int kind, int row) {
  int count = 0;
  for (int i = 0; i < SAVE_ITEM_ROW; ++i) {
    u8 status = save->itemStatus[kind][row * SAVE_ITEM_ROW + i];
    if (status && status != ITEM_ARRIVED)
      ++count;
  }
  return count;
}
