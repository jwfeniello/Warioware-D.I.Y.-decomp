/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnlockNextAlternateRow main_0202a0d0_usa_UnlockNextAlternateRow
/* NAMES END */
// Unlocks the next row of secondary menu entries: the first row always, a later
// row once every entry of the row before it is complete (status 3).
// Returns 1 when a later row was unlocked.
#include "wwdiy/save.h"

#define MenuEntryCounts target_020c0df0  // [0] secondary total, [1] its row width,
                                         // [2] primary row width, [3] its total
#define GetMenuSlotStateSecondary target_0202a4fc
extern "C" {
extern int MenuEntryCounts[];
int GetMenuSlotStateSecondary(SaveRecord *, int group, int entry);
}

extern "C" int UnlockNextAlternateRow(SaveRecord *save) {
  int total = MenuEntryCounts[0];
  int i;
  // The first locked entry decides the row.
  for (i = 0; i < total; ++i)
    if (!save->entryStatusSecondary[i])
      break;
  int width = MenuEntryCounts[1];
  int row = i / width;
  if (row == 0) {
    for (int i = 0; i < MenuEntryCounts[1]; ++i)
      if (!GetMenuSlotStateSecondary(save, 0, row * MenuEntryCounts[1] + i))
        save->entryStatusSecondary[i + row * MenuEntryCounts[1]] = 1;
  } else if (row < total / width) {
    int complete = 1;
    for (int j = 0; j < MenuEntryCounts[1]; ++j)
      if (GetMenuSlotStateSecondary(save, 0, (row - 1) * MenuEntryCounts[1] + j) != 3) {
        complete = 0;
        break;
      }
    if (complete) {
      for (int i = 0; i < MenuEntryCounts[1]; ++i)
        if (!GetMenuSlotStateSecondary(save, 0, row * MenuEntryCounts[1] + i))
          save->entryStatusSecondary[i + row * MenuEntryCounts[1]] = 1;
      return 1;
    }
  }
  return 0;
}
