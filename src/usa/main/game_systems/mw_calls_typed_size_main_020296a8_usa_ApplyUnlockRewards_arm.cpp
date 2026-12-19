/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GiveMedalRewards main_020296a8_usa_ApplyUnlockRewards
#define gMedalRecordRows target_020b7c88
#define gRandom target_01ffe200
/* NAMES END */
#include "wwdiy/save.h"

#define RecordRowOfMedal gMedalRecordRows  // record row 0-4 per medal, -1 for none
#define SaveRandom gRandom
#define MemClear target_020b68d0
#define NextMicrogameRandomValue target_01ff8024
#define GetLatestDate target_0202d3c4
extern "C" {
extern signed char RecordRowOfMedal[];
extern u8 SaveRandom[];
void MemClear(void *, unsigned);
unsigned NextMicrogameRandomValue(void *);
u16 GetLatestDate();
}

// Rewards the new medals: each at state 1 or 2 goes up by two. A medal tied to a
// row of built-in records (kind 1, 18 per row) also grants a random record of
// that row not yet obtained, stamps the day, and goes up two more.
// Returns whether any record was granted.
extern "C" int GiveMedalRewards(SaveRecord *save) {
  int changed = 0;
  for (int i = 0; i < SAVE_MEDALS; ++i) {
    u8 stage = save->medalState[i];
    if ((u8)(stage + 255) <= 1) {  // stage 1 or 2, as one unsigned compare
      stage += 2;
      int row = RecordRowOfMedal[i];
      int count = 0;
      save->medalState[i] = stage;
      if (row != -1) {
        u8 choices[SAVE_ITEM_ROW];
        MemClear(choices, SAVE_ITEM_ROW);
        for (int j = 0; j < SAVE_ITEM_ROW; ++j) {
          if (!save->itemStatus[SAVE_KIND_RECORD][row * SAVE_ITEM_ROW + j])
            choices[count++] = j + row * SAVE_ITEM_ROW;
        }
        if (count) {
          save->medalState[i] = stage + 2;
          int pick = choices[NextMicrogameRandomValue(SaveRandom) % count];
          save->itemStatus[SAVE_KIND_RECORD][pick] = ITEM_OBTAINED;
          save->obtainedDay[SAVE_KIND_RECORD][pick] = GetLatestDate();
          changed = 1;
        }
      }
    }
  }
  return changed;
}
