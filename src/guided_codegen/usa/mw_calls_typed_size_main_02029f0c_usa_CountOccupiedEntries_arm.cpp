/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountOccupiedEntries main_02029f0c_usa_CountOccupiedEntries
/* NAMES END */
// Counts the first 90 rewards of a group that are obtained but not done.
#include "wwdiy/save.h"

extern "C" int CountOccupiedEntries(SaveRecord *save, int group) {
  int count;
  int i;
  u8 *items;
  items = (u8 *)save + group * sizeof(save->rewardOwned[0]);
  count = 0;
  i = 0;
  do {
    int value = (items + i)[OFFSET_OF(SaveRecord, rewardOwned)];
    ++i;
    if (value != 0 && value != 3)
      ++count;
  } while (i < 90);
  return count;
}
