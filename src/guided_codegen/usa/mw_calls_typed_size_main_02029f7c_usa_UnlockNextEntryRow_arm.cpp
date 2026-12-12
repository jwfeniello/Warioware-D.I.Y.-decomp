/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnlockNextEntryRow main_02029f7c_usa_UnlockNextEntryRow
#define gMenuEntryCounts target_020c0df0
/* NAMES END */
#include "wwdiy/save.h"

#define MenuEntryCounts gMenuEntryCounts  // {32, 8, 4, 16}: MENU_* indexes
#define GetMenuSlotStatePrimary target_0202a4d8
extern "C" {
extern int MenuEntryCounts[];
int GetMenuSlotStatePrimary(SaveRecord *, int kind, int entry);  // 0 unless kind 0
}

// Unlocks the next row of primary menu entries: the first row always, a later
// row once every entry of the row before it is complete (ENTRY_COMPLETE).
// Returns 1 when a later row was unlocked.
extern "C" int UnlockNextEntryRow(SaveRecord *save) {
  int total = MenuEntryCounts[MENU_PRIMARY_TOTAL];
  int i;
  // The first locked entry decides the row.
  for (i = 0; i < total; ++i)
    if (!save->entryStatusPrimary[i])
      break;
  int width = MenuEntryCounts[MENU_PRIMARY_ROW];
  int row = i / width;
  if (row == 0) {
    for (int i = 0; i < MenuEntryCounts[MENU_PRIMARY_ROW]; ++i)
      if (!GetMenuSlotStatePrimary(save, SAVE_KIND_GAME, row * MenuEntryCounts[MENU_PRIMARY_ROW] + i))
        save->entryStatusPrimary[i + row * MenuEntryCounts[MENU_PRIMARY_ROW]] = ENTRY_UNLOCKED;
  } else if (row < total / width) {
    int complete = 1;
    for (int j = 0; j < MenuEntryCounts[MENU_PRIMARY_ROW]; ++j)
      if (GetMenuSlotStatePrimary(save, SAVE_KIND_GAME, (row - 1) * MenuEntryCounts[MENU_PRIMARY_ROW] + j) != ENTRY_COMPLETE) {
        complete = 0;
        break;
      }
    if (complete) {
      for (int i = 0; i < MenuEntryCounts[MENU_PRIMARY_ROW]; ++i)
        if (!GetMenuSlotStatePrimary(save, SAVE_KIND_GAME, row * MenuEntryCounts[MENU_PRIMARY_ROW] + i))
          save->entryStatusPrimary[i + row * MenuEntryCounts[MENU_PRIMARY_ROW]] = ENTRY_UNLOCKED;
      return 1;
    }
  }
  return 0;
}
