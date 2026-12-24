#ifndef WWDIY_SAVE_ACCESS_H
#define WWDIY_SAVE_ACCESS_H

// The save manager with the member functions the game's code reads it
// through. They were inline in the original: the compiled code reaches the
// fields as "this" + offset (a page address, 0x021CAD24, plus 0xB08), which
// CodeWarrior only does when the access comes from an inlined member
// function; a plain gSaveManager.dirty loads the field's own address.
//
// Use it instead of gSaveManagerHigh, gSaveRecord2000, gSaveFlags and
// gSaveWriteRecord, which name addresses inside the same object.

#include "wwdiy/save.h"

#pragma always_inline on

struct GameSave : SaveManager {
  // The creation being edited (a game, record or comic): writeRecord.
  // EditedGameSlot is the pointer itself, for code that keeps its address.
  u8 *EditedGame() const { return (u8 *)writeRecord; }
  u8 *&EditedGameSlot() { return *(u8 **)&writeRecord; }
  // The edited game's rules (GAME_RULES, the program of its objects).
  u8 *EditedRules() { return EditedGameSlot() + 0xbb89; }

  // The record has changes that are not on the card yet.
  bool IsDirty() const { return dirty; }
  void SetDirty(u8 value) { dirty = value; }

  // What LoadLatestSave found out about the date of the last save; the main
  // menu warns about it once.
  bool DayWentBack() const { return dayWentBack; }
  void SetDayWentBack(u8 value) { dayWentBack = value; }
  bool SavedLaterElsewhere() const { return savedLaterElsewhere; }
  void SetSavedLaterElsewhere(u8 value) { savedLaterElsewhere = value; }

  // SaveRecord.medalState.
  bool HasMedal(int medal) const { return record.medalState[medal] != 0; }
  void SetMedal(int medal, u8 state) { record.medalState[medal] = state; }

  // SaveRecord.flags, by SAVE_FLAG_* mask.
  unsigned &Flags() { return *(unsigned *)&record.flags; }
  bool HasFlag(unsigned mask) const { return (record.flags & mask) != 0; }
  void PutFlag(unsigned mask, unsigned value) {
    record.flags &= ~mask;
    record.flags |= value;
  }
};

extern "C" GameSave gSaveManager;

#endif
