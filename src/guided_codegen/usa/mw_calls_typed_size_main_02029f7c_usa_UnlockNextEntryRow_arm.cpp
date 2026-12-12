/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnlockNextEntryRow main_02029f7c_usa_UnlockNextEntryRow
/* NAMES END */
// Unlocks the next row of primary menu entries: the first row always, a later
// row once every entry of the row before it is complete (status 3).
// Returns 1 when a later row was unlocked.
#include "wwdiy/save.h"

#define MenuEntryCounts target_020c0df0  // [0] secondary total, [1] its row width,
                                         // [2] primary row width, [3] its total
#define GetMenuSlotStatePrimary target_0202a4d8
extern "C" {
extern int MenuEntryCounts[];
int GetMenuSlotStatePrimary(SaveRecord *, int group, int entry);
}

extern "C" int UnlockNextEntryRow(SaveRecord *save) {
  int total = MenuEntryCounts[3];
  int i;
  // The first locked entry decides the row.
  for (i = 0; i < total; ++i)
    if (!save->entryStatusPrimary[i])
      break;
  int width = MenuEntryCounts[2];
  int row = i / width;
  if (row == 0) {
    for (int i = 0; i < MenuEntryCounts[2]; ++i)
      if (!GetMenuSlotStatePrimary(save, 0, row * MenuEntryCounts[2] + i))
        save->entryStatusPrimary[i + row * MenuEntryCounts[2]] = 1;
  } else if (row < total / width) {
    int complete = 1;
    for (int j = 0; j < MenuEntryCounts[2]; ++j)
      if (GetMenuSlotStatePrimary(save, 0, (row - 1) * MenuEntryCounts[2] + j) != 3) {
        complete = 0;
        break;
      }
    if (complete) {
      for (int i = 0; i < MenuEntryCounts[2]; ++i)
        if (!GetMenuSlotStatePrimary(save, 0, row * MenuEntryCounts[2] + i))
          save->entryStatusPrimary[i + row * MenuEntryCounts[2]] = 1;
      return 1;
    }
  }
  return 0;
}
