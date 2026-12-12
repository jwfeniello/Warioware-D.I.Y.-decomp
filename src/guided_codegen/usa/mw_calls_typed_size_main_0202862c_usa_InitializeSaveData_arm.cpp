/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeSaveData main_0202862c_usa_InitializeSaveData
#define OS_GetMacAddress target_02094c8c
/* NAMES END */
// Resets the save record to a new game, keeping the write sequence and the
// lifetime counters.
#include "wwdiy/save.h"

#define MemFill32 target_02095568
#define MemCopyBytes target_020a8c44
#define ReadMacAddress OS_GetMacAddress
#define GetLatestDate target_0202d3c4
#define GetCurrentDayNumber target_0202d37c
#define NextMicrogameRandomValue target_01ff8024
#define SaveMagic target_020b7c80
#define SaveRandom target_01ffe200
#define MenuEntryCounts target_020c0df0
extern "C" {
void MemFill32(int, void *, unsigned), MemCopyBytes(void *, const void *, int),
    ReadMacAddress(void *);
u16 GetLatestDate(), GetCurrentDayNumber();
unsigned NextMicrogameRandomValue(void *);
extern u8 SaveMagic[], SaveRandom[];
extern volatile int MenuEntryCounts[];  // [1], [2]: secondary, primary row widths
}

extern "C" void InitializeSaveData(SaveRecord *save) {
  unsigned retained = save->sequence,
           first = save->lifetimeCounters.words[0],
           second = save->lifetimeCounters.words[1],
           third = save->lifetimeCounters.words[2];
  MemFill32(0, save, SAVE_RECORD_SIZE);
  save->version = SAVE_VERSION;
  save->sequence = retained;
  save->lifetimeCounters.words[0] = first;
  save->lifetimeCounters.words[1] = second;
  save->lifetimeCounters.words[2] = third;
  MemCopyBytes(save->magic, SaveMagic, 8);
  for (int i = 0; i < 8; ++i)
    ((signed char *)save->unknown0018)[i] = -1;
  save->createdDay = GetLatestDate();
  save->saveId = NextMicrogameRandomValue(SaveRandom);
  ReadMacAddress(save->ownerMac);
  u16 value = GetCurrentDayNumber();
  save->saveDay = value;
  save->lastDay = value;
  save->dayCount = 1;
  if (save->dayCount > 99)
    save->dayCount = 99;
  save->progressFlags[5] = 1;
  save->progressFlags[6] = 1;
  // The first row of each menu starts unlocked.
  for (int i = 0; i < MenuEntryCounts[2]; ++i)
    save->entryStatusPrimary[i] = 1;
  for (int i = 0; i < MenuEntryCounts[1]; ++i)
    save->entryStatusSecondary[i] = 1;
}
