/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeSaveData main_0202862c_usa_InitializeSaveData
#define OS_GetMacAddress target_02094c8c
#define gSaveMagic target_020b7c80
#define gRandom target_01ffe200
#define gMenuEntryCounts target_020c0df0
/* NAMES END */
#include "wwdiy/save.h"

#define MemFill32 target_02095568
#define MemCopyBytes target_020a8c44
#define ReadMacAddress OS_GetMacAddress
#define GetLatestDate target_0202d3c4
#define GetCurrentDayNumber target_0202d37c
#define NextMicrogameRandomValue target_01ff8024
#define SaveMagic gSaveMagic
#define SaveRandom gRandom  // RandomState used for save ids
#define MenuEntryCounts gMenuEntryCounts
extern "C" {
void MemFill32(int, void *, unsigned), MemCopyBytes(void *, const void *, int),
    ReadMacAddress(void *);
u16 GetLatestDate(), GetCurrentDayNumber();
unsigned NextMicrogameRandomValue(void *);
extern u8 SaveMagic[], SaveRandom[];
// Read through volatile: each loop test reloads the count, as in retail.
extern volatile int MenuEntryCounts[];  // MENU_* indexes
}

// Resets the save record to a new game, keeping the write sequence and the
// lifetime counters: sets the version and magic, marks every block bank
// unused (-1), stamps the creation day, a random save id and this console's
// MAC address, starts the day count at 1 and unlocks the first row of each
// menu.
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
  MemCopyBytes(save->magic, SaveMagic, sizeof(save->magic));  // "DSMIO_S"
  for (int i = 0; i < (int)sizeof(save->blockBank); ++i)
    save->blockBank[i] = -1;
  save->createdDay = GetLatestDate();
  save->saveId = NextMicrogameRandomValue(SaveRandom);
  ReadMacAddress(save->ownerMac);
  u16 today = GetCurrentDayNumber();
  save->saveDay = today;
  save->lastDay = today;
  save->dayCount = 1;
  if (save->dayCount > SAVE_MAX_DAYS)
    save->dayCount = SAVE_MAX_DAYS;
  save->progressFlags[5] = 1;
  save->progressFlags[6] = 1;
  // The first row of each menu starts unlocked.
  for (int i = 0; i < MenuEntryCounts[MENU_PRIMARY_ROW]; ++i)
    save->entryStatusPrimary[i] = ENTRY_UNLOCKED;
  for (int i = 0; i < MenuEntryCounts[MENU_SECONDARY_ROW]; ++i)
    save->entryStatusSecondary[i] = ENTRY_UNLOCKED;
}
