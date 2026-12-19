/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMedals main_02028c98_usa_UpdateUnlockFlags
#define IsItemRowObtained target_02029620
/* NAMES END */
#include "wwdiy/save.h"

// Threshold tables: medal i of a series is reached when the counter reaches
// table[i] (the numbers are the retail values).
#define gMedalJobSteps target_020b7b98   // {4, 8, 12, 16} jobs
#define gMedalJobGamesShippedSteps target_020b7b64    // {10, 20}
#define gMedalTechniqueSteps target_020b7bf4  // {4, 8, 16, 24, 32} techniques
#define gMedalGamesShippedSteps target_020b7c34      // {1, 10, 20, 30, 40, 50}
#define gMedalRecordsShippedSteps target_020b7c4c    // {1, 5, 10, 15, 20, 25}
#define gMedalComicsShippedSteps target_020b7c1c     // {1, 5, 10, 15, 20, 25}
#define gMedalGameTimeSteps target_020b7c64       // 1, 3, 5, 10, 20, 30, 50 hours
#define gMedalRecordTimeSteps target_020b7bb8     // 1, 3, 5, 10, 20 hours
#define gMedalComicTimeSteps target_020b7bcc      // 1, 3, 5, 10, 20 hours
#define gMedalFriendConnectionSteps target_020b7be0    // {1, 5, 10, 20, 30}
#define gMedalProductsSentSteps target_020b7c08    // {5, 10, 30, 50, 100}
#define gMedalProductsReceivedSteps target_020b7ba8    // {5, 10, 30, 50}
#define gMedalFriendCodeSteps target_020b7b88    // {1, 3, 5, 10}
#define gMedalChallengeSteps target_020b7b6c    // {1, 2, 5}
#define gMedalDaySteps target_020b7b78            // {10, 20, 30, 50} days
extern "C" {
int IsItemRowObtained(SaveRecord *, int kind, int row);
extern int gMedalJobSteps[];
extern unsigned gMedalJobGamesShippedSteps[];
extern unsigned gMedalTechniqueSteps[];
extern unsigned gMedalGamesShippedSteps[];
extern unsigned gMedalRecordsShippedSteps[];
extern unsigned gMedalComicsShippedSteps[];
extern unsigned gMedalGameTimeSteps[];
extern unsigned gMedalRecordTimeSteps[];
extern unsigned gMedalComicTimeSteps[];
extern unsigned gMedalFriendConnectionSteps[];
extern unsigned gMedalProductsSentSteps[];
extern unsigned gMedalProductsReceivedSteps[];
extern unsigned gMedalFriendCodeSteps[];
extern unsigned gMedalChallengeSteps[];
extern unsigned gMedalDaySteps[];
}

// Indexes into SaveRecord.medalState; the text of medal i is message
// 0x39007a + i. A series of medals is checked only while its last one is
// still 0. Others are set where they are earned: 0 the shop entered, 23-35
// copies sold (UpdateDailyRecords), 36-40 lessons completed, 103-106 the
// Warehouse and the NinSoft Store, 119 a perfect score in the credits.
enum Medal {
  MEDAL_STOCKED_GAMES = 1,       // 1-5: every game of Mona ... 9-Volt in stock
  MEDAL_ALL_STAGES = 6,          // stages 0-6 and 18-20 unlocked
  MEDAL_STAGE_SCORES = 7,        // 7-13: best score on stage 0-6
  MEDAL_STOCKED_RECORDS = 14,    // 14-18: every record of a character
  MEDAL_ALL_COMICS = 19,
  MEDAL_SHELVES_FULL = 20,       // 20-22: the D.I.Y. shelf of each kind full
  MEDAL_JOBS = 41,               // 41-44: 4, 8, 12, 16 different jobs shipped
  MEDAL_JOB_GAMES_SHIPPED = 45,  // 45-46
  MEDAL_TECHNIQUES = 47,         // 47-51: dojo techniques mastered
  MEDAL_GAMES_SHIPPED = 52,      // 52-57
  MEDAL_RECORDS_SHIPPED = 58,    // 58-63
  MEDAL_COMICS_SHIPPED = 64,     // 64-69
  MEDAL_GAME_TIME = 70,          // 70-76: hours with the Game MakerMatic
  MEDAL_RECORD_TIME = 77,        // 77-81
  MEDAL_COMIC_TIME = 82,         // 82-86
  MEDAL_FORUM_FULL = 87,         // all 60 threads on the D.I.Y. Forum
  MEDAL_WII = 88,
  MEDAL_FRIEND_CONNECTIONS = 89, // 89-93
  MEDAL_PRODUCTS_SENT = 94,      // 94-98
  MEDAL_PRODUCTS_RECEIVED = 99,  // 99-102
  MEDAL_FRIEND_CODES = 107,      // 107-110
  MEDAL_CHALLENGES = 111,        // 111-113
  MEDAL_DAYS = 114,              // 114-117
  MEDAL_CREDITS = 118            // the staff credits played
};

// Medal `first + i`. The retail code adds `i` to the save address first;
// medalState[first + i] compiles differently.
struct MedalStates {
  u8 flag[SAVE_MEDALS];
};
#define MEDAL_AT(first, i) \
  (((MedalStates *)((u8 *)save + (i) + OFFSET_OF(SaveRecord, medalState)))->flag[first])

// Gives every medal whose condition holds: SaveRecord.medalState goes from 0
// to 1. Returns 1 if any was given.
extern "C" int UpdateMedals(SaveRecord *save) {
  int changed = 0;
  for (int i = 0; i < SAVE_ITEM_ROWS; ++i) {
    u8 &flag = MEDAL_AT(MEDAL_STOCKED_GAMES, i);
    if (!flag && IsItemRowObtained(save, SAVE_KIND_GAME, i)) {
      flag = 1;
      changed = 1;
    }
  }
  if (!save->medalState[MEDAL_ALL_STAGES]) {
    int all = 1;
    for (int i = 0; i < BLENDER_STAGES; ++i) {
      if (i != 7 && i != 8 && (i < 9 || i > 17) && i != 21 &&
          !save->stageState[i]) {
        all = 0;
        break;
      }
    }
    if (all) {
      save->medalState[MEDAL_ALL_STAGES] = 1;
      changed = 1;
    }
  }
  if (!save->medalState[MEDAL_STAGE_SCORES + 0]) {
    if (save->stageScores[0][0] >= 40) {
      save->medalState[MEDAL_STAGE_SCORES + 0] = 1;
      changed = 1;
    }
  }
  if (!save->medalState[MEDAL_STAGE_SCORES + 1]) {
    if (save->stageScores[1][0] >= 40) {
      save->medalState[MEDAL_STAGE_SCORES + 1] = 1;
      changed = 1;
    }
  }
  if (!save->medalState[MEDAL_STAGE_SCORES + 2]) {
    if (save->stageScores[2][0] >= 40) {
      save->medalState[MEDAL_STAGE_SCORES + 2] = 1;
      changed = 1;
    }
  }
  if (!save->medalState[MEDAL_STAGE_SCORES + 3]) {
    if (save->stageScores[3][0] >= 40) {
      save->medalState[MEDAL_STAGE_SCORES + 3] = 1;
      changed = 1;
    }
  }
  if (!save->medalState[MEDAL_STAGE_SCORES + 4]) {
    if (save->stageScores[4][0] >= 40) {
      save->medalState[MEDAL_STAGE_SCORES + 4] = 1;
      changed = 1;
    }
  }
  if (!save->medalState[MEDAL_STAGE_SCORES + 5]) {
    if (save->stageScores[5][0] >= 60) {
      save->medalState[MEDAL_STAGE_SCORES + 5] = 1;
      changed = 1;
    }
  }
  if (!save->medalState[MEDAL_STAGE_SCORES + 6]) {
    if (save->stageScores[6][0] >= 30) {
      save->medalState[MEDAL_STAGE_SCORES + 6] = 1;
      changed = 1;
    }
  }
  for (int i = 0; i < SAVE_ITEM_ROWS; ++i) {
    u8 &flag = MEDAL_AT(MEDAL_STOCKED_RECORDS, i);
    if (!flag && IsItemRowObtained(save, SAVE_KIND_RECORD, i)) {
      flag = 1;
      changed = 1;
    }
  }
  if (!save->medalState[MEDAL_ALL_COMICS]) {
    int all = 1;
    for (int i = 0; i < SAVE_ITEMS; ++i) {
      if (!save->itemStatus[SAVE_KIND_COMIC][i]) {
        all = 0;
        break;
      }
    }
    if (all) {
      save->medalState[MEDAL_ALL_COMICS] = 1;
      changed = 1;
    }
  }
  if (!save->medalState[MEDAL_SHELVES_FULL + SAVE_KIND_GAME]) {
    int all = 1;
    for (int i = SAVE_ITEMS - 1; i >= 0; --i) {
      if (!save->groupSlots[SAVE_KIND_GAME][i]) {
        all = 0;
        break;
      }
    }
    if (all) {
      save->medalState[MEDAL_SHELVES_FULL + SAVE_KIND_GAME] = 1;
      changed = 1;
    }
  }
  if (!save->medalState[MEDAL_SHELVES_FULL + SAVE_KIND_RECORD]) {
    int all = 1;
    for (int i = SAVE_ITEMS - 1; i >= 0; --i) {
      if (!save->groupSlots[SAVE_KIND_RECORD][i]) {
        all = 0;
        break;
      }
    }
    if (all) {
      save->medalState[MEDAL_SHELVES_FULL + SAVE_KIND_RECORD] = 1;
      changed = 1;
    }
  }
  if (!save->medalState[MEDAL_SHELVES_FULL + SAVE_KIND_COMIC]) {
    int all = 1;
    for (int i = SAVE_ITEMS - 1; i >= 0; --i) {
      if (!save->groupSlots[SAVE_KIND_COMIC][i]) {
        all = 0;
        break;
      }
    }
    if (all) {
      save->medalState[MEDAL_SHELVES_FULL + SAVE_KIND_COMIC] = 1;
      changed = 1;
    }
  }
  if (!save->medalState[MEDAL_JOBS + 3]) {
    int value = 0;
    for (int j = 0; j < 30; ++j)
      if (save->jobStatus[j] == ENTRY_COMPLETE)
        ++value;
    for (int i = 0; i < 4; ++i) {
      if (value < gMedalJobSteps[i])
        break;
      u8 &flag = MEDAL_AT(MEDAL_JOBS, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->medalState[MEDAL_JOB_GAMES_SHIPPED + 1]) {
    unsigned value = save->jobGamesShipped;
    for (int i = 0; i < 2; ++i) {
      if (value < gMedalJobGamesShippedSteps[i])
        break;
      u8 &flag = MEDAL_AT(MEDAL_JOB_GAMES_SHIPPED, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->medalState[MEDAL_TECHNIQUES + 4]) {
    unsigned value = 0;
    for (int j = 0; j < 32; ++j)
      if (save->techniqueStatus[j] == ENTRY_COMPLETE)
        ++value;
    for (int i = 0; i < 5; ++i) {
      if (value < gMedalTechniqueSteps[i])
        break;
      u8 &flag = MEDAL_AT(MEDAL_TECHNIQUES, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->medalState[MEDAL_GAMES_SHIPPED + 5]) {
    unsigned value = save->creationsShipped.words[SAVE_KIND_GAME];
    for (int i = 0; i < 6; ++i) {
      if (value < gMedalGamesShippedSteps[i])
        break;
      u8 &flag = MEDAL_AT(MEDAL_GAMES_SHIPPED, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->medalState[MEDAL_RECORDS_SHIPPED + 5]) {
    unsigned value = save->creationsShipped.words[SAVE_KIND_RECORD];
    for (int i = 0; i < 6; ++i) {
      if (value < gMedalRecordsShippedSteps[i])
        break;
      u8 &flag = MEDAL_AT(MEDAL_RECORDS_SHIPPED, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->medalState[MEDAL_COMICS_SHIPPED + 5]) {
    unsigned value = save->creationsShipped.words[SAVE_KIND_COMIC];
    for (int i = 0; i < 6; ++i) {
      if (value < gMedalComicsShippedSteps[i])
        break;
      u8 &flag = MEDAL_AT(MEDAL_COMICS_SHIPPED, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  // The time series need more than the threshold (<=, not <).
  if (!save->medalState[MEDAL_GAME_TIME + 6]) {
    unsigned value = save->editTime.words[SAVE_KIND_GAME];
    for (int i = 0; i < 7; ++i) {
      if (value <= gMedalGameTimeSteps[i])
        break;
      u8 &flag = MEDAL_AT(MEDAL_GAME_TIME, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->medalState[MEDAL_RECORD_TIME + 4]) {
    unsigned value = save->editTime.words[SAVE_KIND_RECORD];
    for (int i = 0; i < 5; ++i) {
      if (value <= gMedalRecordTimeSteps[i])
        break;
      u8 &flag = MEDAL_AT(MEDAL_RECORD_TIME, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->medalState[MEDAL_COMIC_TIME + 4]) {
    unsigned value = save->editTime.words[SAVE_KIND_COMIC];
    for (int i = 0; i < 5; ++i) {
      if (value <= gMedalComicTimeSteps[i])
        break;
      u8 &flag = MEDAL_AT(MEDAL_COMIC_TIME, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->medalState[MEDAL_FORUM_FULL]) {
    int all = 1;
    for (int i = 0; i < 60; ++i) {
      if (!save->threadStates[i]) {
        all = 0;
        break;
      }
    }
    if (all) {
      save->medalState[MEDAL_FORUM_FULL] = 1;
      changed = 1;
    }
  }
  if (!save->medalState[MEDAL_WII]) {
    if (save->wiiConnections) {
      save->medalState[MEDAL_WII] = 1;
      changed = 1;
    }
  }
  if (!save->medalState[MEDAL_FRIEND_CONNECTIONS + 4]) {
    unsigned value = save->friendConnections;
    for (int i = 0; i < 5; ++i) {
      if (value < gMedalFriendConnectionSteps[i])
        break;
      u8 &flag = MEDAL_AT(MEDAL_FRIEND_CONNECTIONS, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->medalState[MEDAL_PRODUCTS_SENT + 4]) {
    unsigned value = save->productsSentToFriends;
    for (int i = 0; i < 5; ++i) {
      if (value < gMedalProductsSentSteps[i])
        break;
      u8 &flag = MEDAL_AT(MEDAL_PRODUCTS_SENT, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->medalState[MEDAL_PRODUCTS_RECEIVED + 3]) {
    unsigned value = save->productsReceivedFromFriends;
    for (int i = 0; i < 4; ++i) {
      if (value < gMedalProductsReceivedSteps[i])
        break;
      u8 &flag = MEDAL_AT(MEDAL_PRODUCTS_RECEIVED, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->medalState[MEDAL_FRIEND_CODES + 3]) {
    unsigned value = save->friendCodesRegistered;
    for (int i = 0; i < 4; ++i) {
      if (value < gMedalFriendCodeSteps[i])
        break;
      u8 &flag = MEDAL_AT(MEDAL_FRIEND_CODES, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->medalState[MEDAL_CHALLENGES + 2]) {
    unsigned value = save->challengesEntered;
    for (int i = 0; i < 3; ++i) {
      if (value < gMedalChallengeSteps[i])
        break;
      u8 &flag = MEDAL_AT(MEDAL_CHALLENGES, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->medalState[MEDAL_DAYS + 3]) {
    unsigned value = save->dayCount;
    for (int i = 0; i < 4; ++i) {
      if (value < gMedalDaySteps[i])
        break;
      u8 &flag = MEDAL_AT(MEDAL_DAYS, i);
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save->medalState[MEDAL_CREDITS] && save->progressFlags[8] == 2) {
    save->medalState[MEDAL_CREDITS] = 1;
    changed = 1;
  }
  return changed;
}
