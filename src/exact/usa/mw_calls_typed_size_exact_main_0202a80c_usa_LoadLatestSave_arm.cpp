/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadLatestSave main_0202a80c_usa_LoadLatestSave
/* NAMES END */
// Loads the newer valid copy of the save record from the cartridge into the
// save manager, then updates the day counters.
#include "wwdiy/save.h"

#define FreeSaveDataBuffer target_0202b2c0
#define InitFileHandle target_02098a98
#define ReadDeviceDataWithRetry target_02006d1c
#define ResetSaveDataAndMarkDirty target_0202876c
#define MemFill32 target_02095568
#define FreeHeapLocked target_0200274c
#define SetSoundModeBySetting target_020060b8
#define AllocWithFlags target_02002730
#define VerifySaveRecordChecksum target_0202d2dc
#define SaveMatchesMacAddress target_02028870
#define GetCurrentDayNumber target_0202d37c
#define SaveDevice target_0219f920
#define SoundSettings target_020ca010
#define MenuEntryCounts target_020c0df0
extern "C" {
extern u8 SaveDevice[], SoundSettings[];
extern int MenuEntryCounts[];
void FreeSaveDataBuffer(u8 *), InitFileHandle(void *),
    ReadDeviceDataWithRetry(void *, unsigned, void *, unsigned),
    ResetSaveDataAndMarkDirty(u8 *), MemFill32(unsigned, void *, unsigned),
    FreeHeapLocked(void *), SetSoundModeBySetting(void *, int);
u8 *AllocWithFlags(unsigned, int);
int VerifySaveRecordChecksum(u8 *, SaveRecord *), SaveMatchesMacAddress(u8 *);
u16 GetCurrentDayNumber();
}
template <class T, int N> struct ArrayBlock {
  T items[N];
};
#define CopySaveField(out, in) \
  (*(ArrayBlock<typeof((out)[0]), sizeof(out) / sizeof((out)[0])> *)(out) = \
       *(ArrayBlock<typeof((out)[0]), sizeof(out) / sizeof((out)[0])> *)(in))

extern "C" void LoadLatestSave(u8 *save) {
  SaveRecord *dest = (SaveRecord *)save;
  FreeSaveDataBuffer(save);
  save[0x28b08] = 0;
  save[0x28b28] = 0;
  save[0x28b29] = 0;
  *(int *)(save + 0x28b2c) = 0;
  for (int i = 0; i < 3; ++i) {
    *(int *)(save + 4 * i + 0x28b30) = 0;
    *(int *)(save + 4 * i + 0x28b3c) = 0;
    *(int *)(save + 4 * i + 0x28b48) = 0;
  }
  *(int *)(save + 0x28b54) = 0;
  InitFileHandle(save + 0x28b58);
  u8 *buffer = AllocWithFlags(SAVE_COPIES * SAVE_RECORD_SIZE, 0);
  ReadDeviceDataWithRetry(SaveDevice, 0, buffer, SAVE_COPIES * SAVE_RECORD_SIZE);
  SaveRecord *copies[2];
  for (int i = 0; i < 2; ++i) {
    copies[i] = (SaveRecord *)(buffer + SAVE_RECORD_SIZE * i);
    if (!VerifySaveRecordChecksum(save, copies[i]))
      copies[i] = 0;
  }
  SaveRecord *latest = 0;
  for (int i = 0; i < 2; ++i) {
    if (!latest || (copies[i] && (signed char)(copies[i]->sequence -
                                               latest->sequence) >= 0)) {
      latest = copies[i];
      *(int *)(save + 0x28b04) = i;
    }
  }
  if (latest) {
    // Copied field by field, as retail does.
    dest->version = latest->version;
    dest->unknown0004 = latest->unknown0004;
    CopySaveField(dest->magic, latest->magic);
    dest->unknown0010 = latest->unknown0010;
    dest->sequence = latest->sequence;
    CopySaveField(dest->unknown0018, latest->unknown0018);
    dest->unknown0020 = latest->unknown0020;
    dest->unknown0022 = latest->unknown0022;
    dest->unknown0024 = latest->unknown0024;
    dest->saveDay = latest->saveDay;
    CopySaveField(dest->unknown0028, latest->unknown0028);
    CopySaveField(dest->unknown003b, latest->unknown003b);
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
    CopySaveField(dest->rewardOwned, latest->rewardOwned);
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
    CopySaveField(dest->unknown2a82, latest->unknown2a82);
    CopySaveField(dest->unknown2a98, latest->unknown2a98);
    CopySaveField(dest->progressFlags, latest->progressFlags);
    dest->flags = latest->flags;
    dest->collectedCount = latest->collectedCount;
    CopySaveField(dest->collectedOrder, latest->collectedOrder);
    CopySaveField(dest->collectedOwned, latest->collectedOwned);
    CopySaveField(dest->unlockStage, latest->unlockStage);
    dest->unknown2cac = latest->unknown2cac;
    dest->unknown2cb0 = latest->unknown2cb0;
    dest->unknown2cbc = latest->unknown2cbc;
    dest->unknown2cc0 = latest->unknown2cc0;
    dest->unknown2cc4 = latest->unknown2cc4;
    dest->unknown2cc8 = latest->unknown2cc8;
    dest->unknown2ccc = latest->unknown2ccc;
    dest->unknown2cd0 = latest->unknown2cd0;
    dest->unknown2cd4 = latest->unknown2cd4;
    dest->dayCount = latest->dayCount;
    dest->lastDay = latest->lastDay;
    CopySaveField(dest->unknown2cdc, latest->unknown2cdc);
    dest->selectedEntry = latest->selectedEntry;
    CopySaveField(dest->unknown2d73, latest->unknown2d73);
    CopySaveField(dest->lastMac, latest->lastMac);
    dest->itemsToday = latest->itemsToday;
    dest->unknown2d7f = latest->unknown2d7f;
    CopySaveField(dest->unknown2d80, latest->unknown2d80);
    u16 savedDay = dest->saveDay;
    save[0x28b28] = GetCurrentDayNumber() < savedDay;
    int later = 0;
    if (!SaveMatchesMacAddress(save)) {
      u16 laterDay = dest->saveDay;
      if (GetCurrentDayNumber() > laterDay)
        later = 1;
    }
    save[0x28b29] = later;
  } else {
    *(int *)(save + 0x28b04) = 0;
    ResetSaveDataAndMarkDirty(save);
  }
  MemFill32(0, save + 0x3000, 0x10000);
  MemFill32(0, save + 0x13000, 0x10000);
  u16 day = GetCurrentDayNumber();
  if (!(dest->flags & SAVE_FLAG_STARTED)) {
    dest->saveDay = day;
    dest->lastDay = day;
    save[0x28b28] = 0;
    save[0x28b29] = 0;
  }
  // A new day: count it and reset the daily item limit.
  if (dest->lastDay < day) {
    ++dest->dayCount;
    if (dest->dayCount > 99)
      dest->dayCount = 99;
    dest->itemsToday = 0;
  }
  dest->lastDay = day;
  FreeHeapLocked(buffer);
  SetSoundModeBySetting(SoundSettings, (dest->flags & SAVE_FLAG_SOUND_MODE) != 0);
  int selected = dest->selectedEntry;
  if (selected >= MenuEntryCounts[3])
    selected = 0;
  *(int *)(save + 0x28b48) = selected;
}