/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnlockNextAlternateRow main_0202a0d0_usa_UnlockNextAlternateRow
#define gMenuEntryCounts target_020c0df0
/* NAMES END */
#include "wwdiy/save.h"

#define MenuEntryCounts gMenuEntryCounts  // {32, 8, 4, 16}: MENU_* indexes
#define GetMenuSlotStateSecondary target_0202a4fc
extern "C" {
extern int MenuEntryCounts[];
int GetMenuSlotStateSecondary(SaveRecord *, int kind, int entry);  // 0 unless kind 0
}

// Unlocks the next row of secondary menu entries: the first row always, a later
// row once every entry of the row before it is complete (ENTRY_COMPLETE).
// Returns 1 when a later row was unlocked.
extern "C" int UnlockNextAlternateRow(SaveRecord *save) {
  int total = MenuEntryCounts[MENU_SECONDARY_TOTAL];
  int i;
  // The first locked entry decides the row.
  for (i = 0; i < total; ++i)
    if (!save->entryStatusSecondary[i])
      break;
  int width = MenuEntryCounts[MENU_SECONDARY_ROW];
  int row = i / width;
  if (row == 0) {
    for (int i = 0; i < MenuEntryCounts[MENU_SECONDARY_ROW]; ++i)
      if (!GetMenuSlotStateSecondary(save, SAVE_KIND_GAME, row * MenuEntryCounts[MENU_SECONDARY_ROW] + i))
        save->entryStatusSecondary[i + row * MenuEntryCounts[MENU_SECONDARY_ROW]] = ENTRY_UNLOCKED;
  } else if (row < total / width) {
    int complete = 1;
    for (int j = 0; j < MenuEntryCounts[MENU_SECONDARY_ROW]; ++j)
      if (GetMenuSlotStateSecondary(save, SAVE_KIND_GAME, (row - 1) * MenuEntryCounts[MENU_SECONDARY_ROW] + j) != ENTRY_COMPLETE) {
        complete = 0;
        break;
      }
    if (complete) {
      for (int i = 0; i < MenuEntryCounts[MENU_SECONDARY_ROW]; ++i)
        if (!GetMenuSlotStateSecondary(save, SAVE_KIND_GAME, row * MenuEntryCounts[MENU_SECONDARY_ROW] + i))
          save->entryStatusSecondary[i + row * MenuEntryCounts[MENU_SECONDARY_ROW]] = ENTRY_UNLOCKED;
      return 1;
    }
  }
  return 0;
}
