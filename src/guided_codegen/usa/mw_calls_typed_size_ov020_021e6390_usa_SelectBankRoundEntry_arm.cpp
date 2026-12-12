/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectBankRoundEntry ov020_021e6390_usa_SelectBankRoundEntry
#define AdvanceRoundSpeedCounter target_021e57ac
#define ShuffleIndexArray target_021e5384
#define GetSaveRecordTableEntry target_0202a41c
#define ClampInt_021e4fac target_021e4fac
#define LoadIntroductoryRoundEntry target_021e53e0
#define LoadPresetRoundEntryA target_021e5b2c
#define LoadPresetRoundEntryB target_021e5ef8
#define LoadPresetRoundEntryC target_021e62c4
/* NAMES END */
#include "src/guided_codegen/usa/ov020_round_list.h"
extern "C" {
extern int target_021a2c78;
extern u8 target_01ffe200[];
void ShuffleIndexArray(u8 *, int *, int);
void AdvanceRoundSpeedCounter(RoundList *, int, int, int, int);
extern const unsigned short target_021e76c4[];
extern const unsigned short target_021e76ba[];
extern const unsigned short target_021e76b0[];
}

extern "C" {
extern int target_021a2c80, target_020c0b70;
extern u8 target_021a2d24[];
int GetSaveRecordTableEntry(u8 *, int, int);
void ClampInt_021e4fac(int *, int, int);
void LoadIntroductoryRoundEntry(RoundList *, int, int, int, int);
void AdvanceRoundSpeedCounter(RoundList *, int, int, int, int);
void LoadPresetRoundEntryA(RoundList *, int, int, int, int);
void LoadPresetRoundEntryB(RoundList *, int, int, int, int);
void LoadPresetRoundEntryC(RoundList *, int, int, int, int);
}

extern "C" void SelectBankRoundEntry(RoundList *list) {
  int round = *(int *)(list->scene + 0x411f8);
  switch (target_021a2c80) {
  case 0: {
    int index = round % 11;
    int cycle = round / 11;
    LoadIntroductoryRoundEntry(list, round, 11, index, cycle);
    break;
  }
  case 1: {
    int index = round % 13;
    int cycle = round / 13;
    AdvanceRoundSpeedCounter(list, round, 13, index, cycle);
    break;
  }
  case 2: {
    int index = round % 12;
    int cycle = round / 12;
    LoadPresetRoundEntryA(list, round, 12, index, cycle);
    break;
  }
  case 3: {
    int index = round % 12;
    int cycle = round / 12;
    LoadPresetRoundEntryB(list, round, 12, index, cycle);
    break;
  }
  case 4: {
    int index = round % 13;
    int cycle = round / 13;
    LoadPresetRoundEntryC(list, round, 13, index, cycle);
    break;
  }
  default:
    if (round != 0 && round % 5 == 0 && target_020c0b70 < 220) {
      list->speedChanged = 1;
      target_020c0b70 += 10;
    }
    break;
  }
  ClampInt_021e4fac(&target_020c0b70, 120, 220);
  if (round == 0 || (list->count && round % list->count == 0)) {
    list->count = 0;
    for (int i = (target_021a2c78 - 9) * 18; i < (target_021a2c78 - 8) * 18;
         i++) {
      if (GetSaveRecordTableEntry(target_021a2d24, 0, i)) {
        list->entries[list->count].kind = 0;
        list->entries[list->count++].id = i;
      }
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexArray(target_01ffe200, list->order, list->count);
  }
  int id;
  if (!list->special) {
    int n = round % list->count;
    list->selectedKind = list->entries[list->order[n]].kind;
    id = list->entries[list->order[n]].id;
    goto chosen;
  }
  {
    list->selectedKind = 1;
    id = target_021a2c80 + 90;
  }
chosen:
  list->selectedId = id;
}
