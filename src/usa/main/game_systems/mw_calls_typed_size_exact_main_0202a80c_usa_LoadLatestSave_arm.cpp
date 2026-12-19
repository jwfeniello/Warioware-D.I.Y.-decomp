/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadLatestSave main_0202a80c_usa_LoadLatestSave
#define ReadBackupData target_02006d1c
#define gSound target_020ca010
#define gMenuEntryCounts target_020c0df0
/* NAMES END */
#include "wwdiy/save.h"

#define FreeSaveDataBuffer target_0202b2c0
#define InitFileHandle target_02098a98
#define ReadDeviceDataWithRetry ReadBackupData
#define ResetSaveDataAndMarkDirty target_0202876c
#define MemFill32 target_02095568
#define FreeHeapLocked target_0200274c
#define SetSoundModeBySetting target_020060b8
#define AllocWithFlags target_02002730
#define VerifySaveRecordChecksum target_0202d2dc
#define SaveMatchesMacAddress target_02028870
#define GetCurrentDayNumber target_0202d37c
#define gBackupDevice target_0219f920  // cartridge backup (save) device
#define SoundSettings gSound
#define MenuEntryCounts gMenuEntryCounts
extern "C" {
extern u8 gBackupDevice[], SoundSettings[];
extern int MenuEntryCounts[];
void FreeSaveDataBuffer(SaveManager *), InitFileHandle(void *),
    ReadDeviceDataWithRetry(void *, unsigned, void *, unsigned),
    ResetSaveDataAndMarkDirty(SaveManager *), MemFill32(unsigned, void *, unsigned),
    FreeHeapLocked(void *), SetSoundModeBySetting(void *, int);
u8 *AllocWithFlags(unsigned, int);
int VerifySaveRecordChecksum(SaveManager *, SaveRecord *), SaveMatchesMacAddress(SaveManager *);
u16 GetCurrentDayNumber();
}
template <class T, int N> struct ArrayBlock {
  T items[N];
};
#define CopySaveField(out, in) \
  (*(ArrayBlock<typeof((out)[0]), sizeof(out) / sizeof((out)[0])> *)(out) = \
       *(ArrayBlock<typeof((out)[0]), sizeof(out) / sizeof((out)[0])> *)(in))

// Loads the newer valid copy of the save record from the cartridge into the
// save manager (or starts a new save when neither copy is valid), clears the
// work buffers, then updates the day counters: a new day adds to dayCount
// and resets the daily item limit.
extern "C" void LoadLatestSave(SaveManager *manager) {
  SaveRecord *dest = &manager->record;
  FreeSaveDataBuffer(manager);
  manager->dirty = 0;
  manager->dayWentBack = 0;
  manager->savedLaterElsewhere = 0;
  manager->writeRecord = 0;
  for (int i = 0; i < SAVE_KINDS; ++i) {
    manager->pairSlot[i] = 0;
    manager->unknown28b3c[i] = 0;
    manager->selection[i] = 0;
  }
  manager->unknown28b54 = 0;
  InitFileHandle(manager->file);
  u8 *buffer = AllocWithFlags(SAVE_COPIES * SAVE_RECORD_SIZE, 0);
  ReadDeviceDataWithRetry(gBackupDevice, 0, buffer, SAVE_COPIES * SAVE_RECORD_SIZE);
  SaveRecord *copies[SAVE_COPIES];
  for (int i = 0; i < SAVE_COPIES; ++i) {
    copies[i] = (SaveRecord *)(buffer + SAVE_RECORD_SIZE * i);
    if (!VerifySaveRecordChecksum(manager, copies[i]))
      copies[i] = 0;
  }
  // The sequence numbers are compared modulo 256.
  SaveRecord *latest = 0;
  for (int i = 0; i < SAVE_COPIES; ++i) {
    if (!latest || (copies[i] && (signed char)(copies[i]->sequence -
                                               latest->sequence) >= 0)) {
      latest = copies[i];
      manager->copyIndex = i;
    }
  }
  if (latest) {
    // Copied field by field, as retail does.
    dest->version = latest->version;
    dest->unknown0004 = latest->unknown0004;
    CopySaveField(dest->magic, latest->magic);
    dest->unknown0010 = latest->unknown0010;
    dest->sequence = latest->sequence;
    CopySaveField(dest->blockBank, latest->blockBank);
    dest->unknown0020 = latest->unknown0020;
    dest->unknown0022 = latest->unknown0022;
    dest->unknown0024 = latest->unknown0024;
    dest->saveDay = latest->saveDay;
    CopySaveField(dest->brand, latest->brand);
    CopySaveField(dest->playerName, latest->playerName);
    dest->saveId = latest->saveId;
    dest->createdDay = latest->createdDay;
    CopySaveField(dest->ownerMac, latest->ownerMac);
    CopySaveField(dest->unknown005c, latest->unknown005c);
    CopySaveField(dest->unknown009c, latest->unknown009c);
    CopySaveField(dest->unknown00a8, latest->unknown00a8);
    CopySaveField(dest->unknown0300, latest->unknown0300);
    dest->gameMakerOpen = latest->gameMakerOpen;
    dest->recordMakerOpen = latest->recordMakerOpen;
    dest->comicMakerOpen = latest->comicMakerOpen;
    dest->creationsShipped = latest->creationsShipped;
    dest->jobsShipped = latest->jobsShipped;
    CopySaveField(dest->groupPairSlots, latest->groupPairSlots);
    CopySaveField(dest->groupSlots, latest->groupSlots);
    CopySaveField(dest->extraSlots, latest->extraSlots);
    CopySaveField(dest->smallSlots, latest->smallSlots);
    CopySaveField(dest->itemStatus, latest->itemStatus);
    CopySaveField(dest->jobStatus, latest->jobStatus);
    CopySaveField(dest->lessonStepsDone, latest->lessonStepsDone);
    CopySaveField(dest->techniqueStatus, latest->techniqueStatus);
    CopySaveField(dest->unknown0ab4, latest->unknown0ab4);
    CopySaveField(dest->unknown0b6a, latest->unknown0b6a);
    CopySaveField(dest->totalSales, latest->totalSales);
    CopySaveField(dest->totalSalesBuiltin, latest->totalSalesBuiltin);
    CopySaveField(dest->salesToday, latest->salesToday);
    CopySaveField(dest->salesTodayBuiltin, latest->salesTodayBuiltin);
    CopySaveField(dest->salesYesterday, latest->salesYesterday);
    CopySaveField(dest->salesYesterdayBuiltin, latest->salesYesterdayBuiltin);
    CopySaveField(dest->weeklySales, latest->weeklySales);
    CopySaveField(dest->weeklySalesBuiltin, latest->weeklySalesBuiltin);
    CopySaveField(dest->salesLastWeek, latest->salesLastWeek);
    CopySaveField(dest->salesLastWeekBuiltin, latest->salesLastWeekBuiltin);
    CopySaveField(dest->salesThisWeek, latest->salesThisWeek);
    CopySaveField(dest->salesThisWeekBuiltin, latest->salesThisWeekBuiltin);
    CopySaveField(dest->bestScores, latest->bestScores);
    CopySaveField(dest->bestScoresBuiltin, latest->bestScoresBuiltin);
    CopySaveField(dest->obtainedDay, latest->obtainedDay);
    CopySaveField(dest->stageState, latest->stageState);
    CopySaveField(dest->stageScores, latest->stageScores);
    CopySaveField(dest->progressFlags, latest->progressFlags);
    dest->flags = latest->flags;
    dest->threadCount = latest->threadCount;
    CopySaveField(dest->threadOrder, latest->threadOrder);
    CopySaveField(dest->threadStates, latest->threadStates);
    CopySaveField(dest->medalState, latest->medalState);
    dest->brandCopiesSold = latest->brandCopiesSold;
    dest->editTime = latest->editTime;
    dest->jobGamesShipped = latest->jobGamesShipped;
    dest->friendConnections = latest->friendConnections;
    dest->wiiConnections = latest->wiiConnections;
    dest->challengesEntered = latest->challengesEntered;
    dest->productsSentToFriends = latest->productsSentToFriends;
    dest->productsReceivedFromFriends = latest->productsReceivedFromFriends;
    dest->friendCodesRegistered = latest->friendCodesRegistered;
    dest->dayCount = latest->dayCount;
    dest->lastDay = latest->lastDay;
    CopySaveField(dest->medalGameNames, latest->medalGameNames);
    dest->selectedEntry = latest->selectedEntry;
    CopySaveField(dest->unknown2d73, latest->unknown2d73);
    CopySaveField(dest->lastMac, latest->lastMac);
    dest->itemsToday = latest->itemsToday;
    dest->unknown2d7f = latest->unknown2d7f;
    CopySaveField(dest->unknown2d80, latest->unknown2d80);
    u16 savedDay = dest->saveDay;
    manager->dayWentBack = GetCurrentDayNumber() < savedDay;
    int later = 0;
    // Saved on another console on a later day than today.
    if (!SaveMatchesMacAddress(manager)) {
      u16 laterDay = dest->saveDay;
      if (GetCurrentDayNumber() > laterDay)
        later = 1;
    }
    manager->savedLaterElsewhere = later;
  } else {
    manager->copyIndex = 0;
    ResetSaveDataAndMarkDirty(manager);
  }
  MemFill32(0, manager->workBuffers[0], SAVE_WORK_BUFFER_SIZE);
  MemFill32(0, manager->workBuffers[1], SAVE_WORK_BUFFER_SIZE);
  u16 day = GetCurrentDayNumber();
  if (!(dest->flags & SAVE_FLAG_STARTED)) {
    dest->saveDay = day;
    dest->lastDay = day;
    manager->dayWentBack = 0;
    manager->savedLaterElsewhere = 0;
  }
  // A new day: count it and reset the daily item limit.
  if (dest->lastDay < day) {
    ++dest->dayCount;
    if (dest->dayCount > SAVE_MAX_DAYS)
      dest->dayCount = SAVE_MAX_DAYS;
    dest->itemsToday = 0;
  }
  dest->lastDay = day;
  FreeHeapLocked(buffer);
  SetSoundModeBySetting(SoundSettings, (dest->flags & SAVE_FLAG_SOUND_MODE) != 0);
  int selected = dest->selectedEntry;
  if (selected >= MenuEntryCounts[JOB_TOTAL])
    selected = 0;
  manager->selection[0] = selected;
}