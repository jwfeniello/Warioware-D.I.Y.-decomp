/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectUnlockedRoundEntry ov020_021e6f9c_usa_SelectUnlockedRoundEntry
#define ShuffleIndexArray target_021e5384
#define GetSaveRecordTableEntry target_0202a41c
#define ClampInt_021e4fac target_021e4fac
/* NAMES END */
#include "src/guided_codegen/usa/ov020_round_list.h"
extern "C" {
extern u8 target_01ffe200[];
void ShuffleIndexArray(u8 *, int *, int);
extern int target_020c0b70;
extern u8 target_021a2d24[];
int GetSaveRecordTableEntry(u8 *, int, int);
void ClampInt_021e4fac(int *, int, int);
}
extern "C" void SelectUnlockedRoundEntry(RoundList *list) {
  int round = *(int *)(list->scene + 0x411f8);
  if (round && round % 5 == 0 && target_020c0b70 < 220) {
    list->speedChanged = 1;
    target_020c0b70 += 10;
  }
  ClampInt_021e4fac(&target_020c0b70, 120, 220);
  if (round == 0 || (list->count && round % list->count == 0)) {
    list->count = 0;
    for (int i = 0; i < 90; i++) {
      if (GetSaveRecordTableEntry(target_021a2d24, 0, i)) {
        list->entries[list->count].kind = 0;
        list->entries[list->count++].id = i;
      }
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexArray(target_01ffe200, list->order, list->count);
  }
  int n = round % list->count;
  list->selectedKind = list->entries[list->order[n]].kind;
  list->selectedId = list->entries[list->order[n]].id;
}
