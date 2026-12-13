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
    dest->unknown06b6 = latest->unknown06b6;
    dest->unknown06b7 = latest->unknown06b7;
    dest->unknown06b8 = latest->unknown06b8;
    dest->lifetimeCounters = latest->lifetimeCounters;
    dest->unknown06c8 = latest->unknown06c8;
    CopySaveField(dest->groupPairSlots, latest->groupPairSlots);
    CopySaveField(dest->groupSlots, latest->groupSlots);
    CopySaveField(dest->extraSlots, latest->extraSlots);
    CopySaveField(dest->smallSlots, latest->smallSlots);
    CopySaveField(dest->itemStatus, latest->itemStatus);
    CopySaveField(dest->entryStatusPrimary, latest->entryStatusPrimary);
    CopySaveField(dest->unknown0a8b, latest->unknown0a8b);
    CopySaveField(dest->entryStatusSecondary, latest->entryStatusSecondary);
    CopySaveField(dest->unknown0ab4, latest->unknown0ab4);
    CopySaveField(dest->unknown0b6a, latest->unknown0b6a);
    CopySaveField(dest->stat0C1E, latest->stat0C1E);
    CopySaveField(dest->stat0CD4, latest->stat0CD4);
    CopySaveField(dest->stat0D88, latest->stat0D88);
    CopySaveField(dest->stat0E3E, latest->stat0E3E);
    CopySaveField(dest->stat0EF2, latest->stat0EF2);
    CopySaveField(dest->stat0FA8, latest->stat0FA8);
    CopySaveField(dest->recordStatPrimary, latest->recordStatPrimary);
    CopySaveField(dest->recordStatSecondary, latest->recordStatSecondary);
    CopySaveField(dest->stat2154, latest->stat2154);
    CopySaveField(dest->stat220A, latest->stat220A);
    CopySaveField(dest->unknown22be, latest->unknown22be);
    CopySaveField(dest->unknown2374, latest->unknown2374);
    CopySaveField(dest->menuStatPrimary, latest->menuStatPrimary);
    CopySaveField(dest->menuStatSecondary, latest->menuStatSecondary);
    CopySaveField(dest->obtainedDay, latest->obtainedDay);
    CopySaveField(dest->menuEntryState, latest->menuEntryState);
    CopySaveField(dest->menuEntryScores, latest->menuEntryScores);
    CopySaveField(dest->progressFlags, latest->progressFlags);
    dest->flags = latest->flags;
    dest->threadCount = latest->threadCount;
    CopySaveField(dest->threadOrder, latest->threadOrder);
    CopySaveField(dest->threadStates, latest->threadStates);
    CopySaveField(dest->unlockStage, latest->unlockStage);
    dest->unknown2cac = latest->unknown2cac;
    dest->editTime = latest->editTime;
    dest->unknown2cbc = latest->unknown2cbc;
    dest->unknown2cc0 = latest->unknown2cc0;
    dest->unknown2cc4 = latest->unknown2cc4;
    dest->unknown2cc8 = latest->unknown2cc8;
    dest->unknown2ccc = latest->unknown2ccc;
    dest->unknown2cd0 = latest->unknown2cd0;
    dest->unknown2cd4 = latest->unknown2cd4;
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
  if (selected >= MenuEntryCounts[MENU_PRIMARY_TOTAL])
    selected = 0;
  manager->selection[0] = selected;
}