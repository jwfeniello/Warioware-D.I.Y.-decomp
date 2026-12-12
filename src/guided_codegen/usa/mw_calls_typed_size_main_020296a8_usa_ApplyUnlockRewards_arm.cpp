/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyUnlockRewards main_020296a8_usa_ApplyUnlockRewards
/* NAMES END */
// Advances every unlock at stage 1 or 2 by two stages. An unlock tied to a
// reward bank also grants a random unowned reward of that bank (18 rewards
// per bank, group 1), stamps the day, and advances two more stages.
// Returns whether any reward was granted.
#include "wwdiy/save.h"

#define RewardBankOfUnlock target_020b7c88  // bank per unlock, -1 for none
#define SaveRandom target_01ffe200
#define MemClear target_020b68d0
#define NextMicrogameRandomValue target_01ff8024
#define GetLatestDate target_0202d3c4
extern "C" {
extern signed char RewardBankOfUnlock[];
extern u8 SaveRandom[];
void MemClear(void *, unsigned);
unsigned NextMicrogameRandomValue(void *);
u16 GetLatestDate();
}

#define REWARDS_PER_BANK 18

extern "C" int ApplyUnlockRewards(SaveRecord *save) {
  int changed = 0;
  for (int i = 0; i < 120; ++i) {
    u8 stage = save->unlockStage[i];
    if ((u8)(stage + 255) <= 1) {  // stage 1 or 2
      stage += 2;
      int bank = RewardBankOfUnlock[i];
      int count = 0;
      save->unlockStage[i] = stage;
      if (bank != -1) {
        u8 choices[REWARDS_PER_BANK];
        MemClear(choices, REWARDS_PER_BANK);
        for (int j = 0; j < REWARDS_PER_BANK; ++j) {
          if (!save->rewardOwned[1][bank * REWARDS_PER_BANK + j])
            choices[count++] = j + bank * REWARDS_PER_BANK;
        }
        if (count) {
          save->unlockStage[i] = stage + 2;
          int pick = choices[NextMicrogameRandomValue(SaveRandom) % count];
          save->rewardOwned[1][pick] = 1;
          save->obtainedDay[1][pick] = GetLatestDate();
          changed = 1;
        }
      }
    }
  }
  return changed;
}
