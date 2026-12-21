#include "wwdiy/save.h"

#define MenuEntryCounts gMenuEntryCounts  // {32, 8, 4, 16}: MENU_* indexes
#define GetTechniqueStatus target_0202a4fc
extern "C" {
extern int MenuEntryCounts[];
int GetTechniqueStatus(SaveRecord *, int kind, int entry);  // 0 unless kind 0
}

// Unlocks the next row of secondary menu entries: the first row always, a later
// row once every entry of the row before it is complete (ENTRY_COMPLETE).
// Returns 1 when a later row was unlocked.
extern "C" int UnlockNextTechniqueRow(SaveRecord *save) {
  int total = MenuEntryCounts[TECHNIQUE_TOTAL];
  int i;
  // The first locked entry decides the row.
  for (i = 0; i < total; ++i)
    if (!save->techniqueStatus[i])
      break;
  int width = MenuEntryCounts[TECHNIQUE_ROW];
  int row = i / width;
  if (row == 0) {
    for (int i = 0; i < MenuEntryCounts[TECHNIQUE_ROW]; ++i)
      if (!GetTechniqueStatus(save, SAVE_KIND_GAME, row * MenuEntryCounts[TECHNIQUE_ROW] + i))
        save->techniqueStatus[i + row * MenuEntryCounts[TECHNIQUE_ROW]] = ENTRY_UNLOCKED;
  } else if (row < total / width) {
    int complete = 1;
    for (int j = 0; j < MenuEntryCounts[TECHNIQUE_ROW]; ++j)
      if (GetTechniqueStatus(save, SAVE_KIND_GAME, (row - 1) * MenuEntryCounts[TECHNIQUE_ROW] + j) != ENTRY_COMPLETE) {
        complete = 0;
        break;
      }
    if (complete) {
      for (int i = 0; i < MenuEntryCounts[TECHNIQUE_ROW]; ++i)
        if (!GetTechniqueStatus(save, SAVE_KIND_GAME, row * MenuEntryCounts[TECHNIQUE_ROW] + i))
          save->techniqueStatus[i + row * MenuEntryCounts[TECHNIQUE_ROW]] = ENTRY_UNLOCKED;
      return 1;
    }
  }
  return 0;
}
