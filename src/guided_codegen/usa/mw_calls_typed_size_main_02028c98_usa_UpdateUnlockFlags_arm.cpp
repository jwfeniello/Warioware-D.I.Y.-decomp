/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateUnlockFlags main_02028c98_usa_UpdateUnlockFlags
#define IsItemRowObtained target_02029620
/* NAMES END */
#include "wwdiy/save.h"

// Threshold tables: an unlock series i is reached when the counter reaches
// table[i] (the numbers are the retail values).
#define gUnlockMenuCompleteSteps target_020b7b98   // {4, 8, 12, 16} primary entries complete
#define gUnlockCounter2cbcSteps target_020b7b64    // {10, 20}
#define gUnlockMenu2CompleteSteps target_020b7bf4  // {4, 8, 16, 24, 32} secondary entries complete
#define gUnlockGameCountSteps target_020b7c34      // {1, 10, 20, 30, 40, 50}
#define gUnlockRecordCountSteps target_020b7c4c    // {1, 5, 10, 15, 20, 25}
#define gUnlockComicCountSteps target_020b7c1c     // {1, 5, 10, 15, 20, 25}
#define gUnlockGameTimeSteps target_020b7c64       // 1, 3, 5, 10, 20, 30, 50 hours
#define gUnlockRecordTimeSteps target_020b7bb8     // 1, 3, 5, 10, 20 hours
#define gUnlockComicTimeSteps target_020b7bcc      // 1, 3, 5, 10, 20 hours
#define gUnlockCounter2cc0Steps target_020b7be0    // {1, 5, 10, 20, 30}
#define gUnlockCounter2cccSteps target_020b7c08    // {5, 10, 30, 50, 100}
#define gUnlockCounter2cd0Steps target_020b7ba8    // {5, 10, 30, 50}
#define gUnlockCounter2cd4Steps target_020b7b88    // {1, 3, 5, 10}
#define gUnlockCounter2cc8Steps target_020b7b6c    // {1, 2, 5}
#define gUnlockDaySteps target_020b7b78            // {10, 20, 30, 50} days
extern "C" {
int IsItemRowObtained(SaveRecord *, int kind, int row);
extern int gUnlockMenuCompleteSteps[];
extern unsigned gUnlockCounter2cbcSteps[];
extern unsigned gUnlockMenu2CompleteSteps[];
extern unsigned gUnlockGameCountSteps[];
extern unsigned gUnlockRecordCountSteps[];
extern unsigned gUnlockComicCountSteps[];
extern unsigned gUnlockGameTimeSteps[];
extern unsigned gUnlockRecordTimeSteps[];
extern unsigned gUnlockComicTimeSteps[];
extern unsigned gUnlockCounter2cc0Steps[];
extern unsigned gUnlockCounter2cccSteps[];
extern unsigned gUnlockCounter2cd0Steps[];
extern unsigned gUnlockCounter2cd4Steps[];
extern unsigned gUnlockCounter2cc8Steps[];
extern unsigned gUnlockDaySteps[];
}

// Indexes into SaveRecord.unlockStage. A series of unlocks is checked only
// while its last unlock is still 0.
enum Unlock {
  UNLOCK_GAME_ROWS = 1,          // 1-5: IsItemRowObtained(kind 0, row)
  UNLOCK_MENU_ENTRIES = 6,       // menu entries 0-6 and 18-20 unlocked
  UNLOCK_ENTRY_SCORES = 7,       // 7-13: best score of menu entry 0-6
  UNLOCK_RECORD_ROWS = 14,       // 14-18: IsItemRowObtained(kind 1, row)
  UNLOCK_ALL_COMICS = 19,        // all 90 built-in comics obtained
  UNLOCK_GAME_SLOTS_FULL = 20,   // 20-22: slots 0-89 of kind 0, 1, 2 in use
  UNLOCK_MENU_COMPLETE = 41,     // 41-44
  UNLOCK_COUNTER_2CBC = 45,      // 45-46
  UNLOCK_MENU2_COMPLETE = 47,    // 47-51
  UNLOCK_GAME_COUNT = 52,        // 52-57: lifetimeCounters[0]
  UNLOCK_RECORD_COUNT = 58,      // 58-63: lifetimeCounters[1]
  UNLOCK_COMIC_COUNT = 64,       // 64-69: lifetimeCounters[2]
  UNLOCK_GAME_TIME = 70,         // 70-76: editTime[0]
  UNLOCK_RECORD_TIME = 77,       // 77-81: editTime[1]
  UNLOCK_COMIC_TIME = 82,        // 82-86: editTime[2]
  UNLOCK_COLLECTION = 87,        // collection items 0-59 owned
  UNLOCK_COUNTER_2CC4 = 88,
  UNLOCK_COUNTER_2CC0 = 89,      // 89-93
  UNLOCK_COUNTER_2CCC = 94,      // 94-98
  UNLOCK_COUNTER_2CD0 = 99,      // 99-102
  UNLOCK_COUNTER_2CD4 = 107,     // 107-110
  UNLOCK_COUNTER_2CC8 = 111,     // 111-113
  UNLOCK_DAYS = 114,             // 114-117: dayCount
  UNLOCK_PROGRESS_8 = 118        // progressFlags[8] == 2
};

// Unlock `first + i`. The retail code adds `i` to the save address first;
// unlockStage[first + i] compiles differently.
struct UnlockFlags {
  u8 flag[SAVE_UNLOCKS];
};
#define UNLOCK_AT(first, i) \
  (((UnlockFlags *)((u8 *)save + (i) + OFFSET_OF(SaveRecord, unlockStage)))->flag[first])

// Checks every unlock condition of the save and sets the unlock's stage
// (SaveRecord.unlockStage) from 0 to 1 when it holds. Returns 1 if any
// unlock was set.
extern "C" int UpdateUnlockFlags(SaveRecord *save) {
  int changed = 0;
  for (int i = 0; i < SAVE_ITEM_ROWS; ++i) {
    u8 &flag = UNLOCK_AT(UNLOCK_GAME_ROWS, i);
    if (!flag && IsItemRowObtained(save, SAVE_KIND_GAME, i)) {
      flag = 1;
      changed = 1;
    }
  }
  if (!save->unlockStage[UNLOCK_MENU_ENTRIES]) {
    int all = 1;
    for (int i = 0; i < MENU_ENTRIES; ++i) {
      if (i != 7 && i != 8 && (i < 9 || i > 17) && i != 21 &&
          !save->menuEntryState[i]) {
        all = 0;
        break;
      }
    }
    if (all) {
      save->unlockStage[UNLOCK_MENU_ENTRIES] = 1;
      changed = 1;
    }
  }
  if (!save->unlockStage[UNLOCK_ENTRY_SCORES + 0]) {
    if (save->menuEntryScores[0][0] >= 40) {
      save->unlockStage[UNLOCK_ENTRY_SCORES + 0] = 1;
      changed = 1;
    }
  }
  if (!save->unlockStage[UNLOCK_ENTRY_SCORES + 1]) {
    if (save->menuEntryScores[1][0] >= 40) {
      save->unlockStage[UNLOCK_ENTRY_SCORES + 1] = 1;
      changed = 1;
    }
  }
  if (!save->unlockStage[UNLOCK_ENTRY_SCORES + 2]) {
    if (save->menuEntryScores[2][0] >= 40) {
      save->unlockStage[UNLOCK_ENTRY_SCORES + 2] = 1;
      changed = 1;
    }
  }
  if (!save->unlockStage[UNLOCK_ENTRY_SCORES + 3]) {
    if (save->menuEntryScores[3][0] >= 40) {
      save->unlockStage[UNLOCK_ENTRY_SCORES + 3] = 1;
      changed = 1;
    }
  }
  if (!save->unlockStage[UNLOCK_ENTRY_SCORES + 4]) {
    if (save->menuEntryScores[4][0] >= 40) {
      save->unlockStage[UNLOCK_ENTRY_SCORES + 4] = 1;
      changed = 1;
    }
  }
  if (!save->unlockStage[UNLOCK_ENTRY_SCORES + 5]) {
    if (save->menuEntryScores[5][0] >= 60) {
      save->unlockStage[UNLOCK_ENTRY_SCORES + 5] = 1;
      changed = 1;
    }
  }
  if (!save->unlockStage[UNLOCK_ENTRY_SCORES + 6]) {
    if (save->menuEntryScores[6][0] >= 30) {
      save->unlockStage[UNLOCK_ENTRY_SCORES + 6] = 1;
      changed = 1;
    }
  }
  for (int i = 0; i < SAVE_ITEM_ROWS; ++i) {
    u8 &flag = UNLOCK_AT(UNLOCK_RECORD_ROWS, i);
    if (!flag && IsItemRowObtained(save, SAVE_KIND_RECORD, i)) {
      flag = 1;
      changed = 1;
    }
  }
  if (!save->unlockStage[UNLOCK_ALL_COMICS]) {
    int all = 1;
    for (int i = 0; i < SAVE_ITEMS; ++i) {
      if (!save->itemStatus[SAVE_KIND_COMIC][i]) {
        all = 0;
        break;
      }
    }
    if (all) {
      save->unlockStage[UNLOCK_ALL_COMICS] = 1;
      changed = 1;
    }
  }
  if (!save->unlockStage[UNLOCK_GAME_SLOTS_FULL + SAVE_KIND_GAME]) {
    int all = 1;
    for (int i = SAVE_ITEMS - 1; i >= 0; --i) {
      if (!save->groupSlots[SAVE_KIND_GAME][i]) {
        all = 0;
        break;
      }
    }
    if (all) {
      save->unlockStage[UNLOCK_GAME_SLOTS_FULL + SAVE_KIND_GAME] = 1;
      changed = 1;
    }
  }
  if (!save->unlockStage[UNLOCK_GAME_SLOTS_FULL + SAVE_KIND_RECORD]) {
    int all = 1;
    for (int i = SAVE_ITEMS - 1; i >= 0; --i) {
      if (!save->groupSlots[SAVE_KIND_RECORD][i]) {
        all = 0;
        break;
      }
    }
    if (all) {
      save->unlockStage[UNLOCK_GAME_SLOTS_FULL + SAVE_KIND_RECORD] = 1;
      changed = 1;
    }
  }
  if (!save->unlockStage[UNLOCK_GAME_SLOTS_FULL + SAVE_KIND_COMIC]) {
    int all = 1;
    for (int i = SAVE_ITEMS - 1; i >= 0; --i) {
      if (!save->groupSlots[SAVE_KIND_COMIC][i]) {
        all = 0;
        break;
      }
    }
    if (all) {
      save->unlockStage[UNLOCK_GAME_SLOTS_FULL + SAVE_KIND_COMIC] = 1;
      changed = 1;
    }
  }
  if (!save->unlockStage[UNLOCK_MENU_COMPLETE + 3]) {
    int value = 0;
    for (int j = 0; j < 30; ++j)
      if (save->entryStatusPrimary[j] == ENTRY_COMPLETE)
        ++value;
    for (int i = 0; i < 4; ++i) {
      if (value < gUnlockMenuCompleteSteps[i])
        break;
      u8 &flag = UNLOCK_AT(UNLOCK_MENU_COMPLETE, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->unlockStage[UNLOCK_COUNTER_2CBC + 1]) {
    unsigned value = save->unknown2cbc;
    for (int i = 0; i < 2; ++i) {
      if (value < gUnlockCounter2cbcSteps[i])
        break;
      u8 &flag = UNLOCK_AT(UNLOCK_COUNTER_2CBC, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->unlockStage[UNLOCK_MENU2_COMPLETE + 4]) {
    unsigned value = 0;
    for (int j = 0; j < 32; ++j)
      if (save->entryStatusSecondary[j] == ENTRY_COMPLETE)
        ++value;
    for (int i = 0; i < 5; ++i) {
      if (value < gUnlockMenu2CompleteSteps[i])
        break;
      u8 &flag = UNLOCK_AT(UNLOCK_MENU2_COMPLETE, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->unlockStage[UNLOCK_GAME_COUNT + 5]) {
    unsigned value = save->lifetimeCounters.words[SAVE_KIND_GAME];
    for (int i = 0; i < 6; ++i) {
      if (value < gUnlockGameCountSteps[i])
        break;
      u8 &flag = UNLOCK_AT(UNLOCK_GAME_COUNT, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->unlockStage[UNLOCK_RECORD_COUNT + 5]) {
    unsigned value = save->lifetimeCounters.words[SAVE_KIND_RECORD];
    for (int i = 0; i < 6; ++i) {
      if (value < gUnlockRecordCountSteps[i])
        break;
      u8 &flag = UNLOCK_AT(UNLOCK_RECORD_COUNT, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->unlockStage[UNLOCK_COMIC_COUNT + 5]) {
    unsigned value = save->lifetimeCounters.words[SAVE_KIND_COMIC];
    for (int i = 0; i < 6; ++i) {
      if (value < gUnlockComicCountSteps[i])
        break;
      u8 &flag = UNLOCK_AT(UNLOCK_COMIC_COUNT, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  // The time series need more than the threshold (<=, not <).
  if (!save->unlockStage[UNLOCK_GAME_TIME + 6]) {
    unsigned value = save->editTime.words[SAVE_KIND_GAME];
    for (int i = 0; i < 7; ++i) {
      if (value <= gUnlockGameTimeSteps[i])
        break;
      u8 &flag = UNLOCK_AT(UNLOCK_GAME_TIME, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->unlockStage[UNLOCK_RECORD_TIME + 4]) {
    unsigned value = save->editTime.words[SAVE_KIND_RECORD];
    for (int i = 0; i < 5; ++i) {
      if (value <= gUnlockRecordTimeSteps[i])
        break;
      u8 &flag = UNLOCK_AT(UNLOCK_RECORD_TIME, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->unlockStage[UNLOCK_COMIC_TIME + 4]) {
    unsigned value = save->editTime.words[SAVE_KIND_COMIC];
    for (int i = 0; i < 5; ++i) {
      if (value <= gUnlockComicTimeSteps[i])
        break;
      u8 &flag = UNLOCK_AT(UNLOCK_COMIC_TIME, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->unlockStage[UNLOCK_COLLECTION]) {
    int all = 1;
    for (int i = 0; i < 60; ++i) {
      if (!save->collectedOwned[i]) {
        all = 0;
        break;
      }
    }
    if (all) {
      save->unlockStage[UNLOCK_COLLECTION] = 1;
      changed = 1;
    }
  }
  if (!save->unlockStage[UNLOCK_COUNTER_2CC4]) {
    if (save->unknown2cc4) {
      save->unlockStage[UNLOCK_COUNTER_2CC4] = 1;
      changed = 1;
    }
  }
  if (!save->unlockStage[UNLOCK_COUNTER_2CC0 + 4]) {
    unsigned value = save->unknown2cc0;
    for (int i = 0; i < 5; ++i) {
      if (value < gUnlockCounter2cc0Steps[i])
        break;
      u8 &flag = UNLOCK_AT(UNLOCK_COUNTER_2CC0, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->unlockStage[UNLOCK_COUNTER_2CCC + 4]) {
    unsigned value = save->unknown2ccc;
    for (int i = 0; i < 5; ++i) {
      if (value < gUnlockCounter2cccSteps[i])
        break;
      u8 &flag = UNLOCK_AT(UNLOCK_COUNTER_2CCC, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->unlockStage[UNLOCK_COUNTER_2CD0 + 3]) {
    unsigned value = save->unknown2cd0;
    for (int i = 0; i < 4; ++i) {
      if (value < gUnlockCounter2cd0Steps[i])
        break;
      u8 &flag = UNLOCK_AT(UNLOCK_COUNTER_2CD0, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->unlockStage[UNLOCK_COUNTER_2CD4 + 3]) {
    unsigned value = save->unknown2cd4;
    for (int i = 0; i < 4; ++i) {
      if (value < gUnlockCounter2cd4Steps[i])
        break;
      u8 &flag = UNLOCK_AT(UNLOCK_COUNTER_2CD4, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->unlockStage[UNLOCK_COUNTER_2CC8 + 2]) {
    unsigned value = save->unknown2cc8;
    for (int i = 0; i < 3; ++i) {
      if (value < gUnlockCounter2cc8Steps[i])
        break;
      u8 &flag = UNLOCK_AT(UNLOCK_COUNTER_2CC8, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->unlockStage[UNLOCK_DAYS + 3]) {
    unsigned value = save->dayCount;
    for (int i = 0; i < 4; ++i) {
      if (value < gUnlockDaySteps[i])
        break;
      u8 &flag = UNLOCK_AT(UNLOCK_DAYS, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->unlockStage[UNLOCK_PROGRESS_8] && save->progressFlags[8] == 2) {
    save->unlockStage[UNLOCK_PROGRESS_8] = 1;
    changed = 1;
  }
  return changed;
}
