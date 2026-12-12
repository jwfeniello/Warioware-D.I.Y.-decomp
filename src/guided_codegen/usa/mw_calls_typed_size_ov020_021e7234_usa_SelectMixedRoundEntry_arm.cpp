/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMixedRoundEntry ov020_021e7234_usa_SelectMixedRoundEntry
#define GetSaveRecordTableEntry target_0202a41c
#define ClampInt_021e4fac target_021e4fac
#define ShuffleIndexArray target_021e5384
/* NAMES END */

#include "src/guided_codegen/usa/ov020_round_list.h"
extern "C" {
extern u8 target_021a2d24[], target_01ffe200[];
extern unsigned short target_021e76ec[];
extern int target_020c0b70;
int GetSaveRecordTableEntry(u8 *, int, int);
void ClampInt_021e4fac(int *, int, int), ShuffleIndexArray(u8 *, int *, int);
}
extern "C" void SelectMixedRoundEntry(RoundList *list) {
  int round = *(int *)(list->scene + 0x411f8);
  int index = round % 13, cycle = round / 13;
  if (round && index == 0) {
    if ((unsigned)(cycle - 1) <= 3)
      target_020c0b70 += 10;
    else
      target_020c0b70 += 24;
  } else if ((index == 4 || index == 8) && cycle <= 4) {
    list->speedChanged = 1;
    target_020c0b70 += 10;
  } else if (index == 12) {
    list->special = 1;
    target_020c0b70 -= 20;
  } else if (cycle >= 5)
    target_020c0b70 += 4;
  ClampInt_021e4fac(&target_020c0b70, 120, 240);
  if (round == 0 || (list->count && round % list->count == 0)) {
    list->count = 0;
    for (int i = 0; i < 90; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = i;
    }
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
  if (!list->special) {
    int n = round % list->count;
    list->selectedKind = list->entries[list->order[n]].kind;
    list->selectedId = list->entries[list->order[n]].id;
  } else {
    list->selectedKind = 1;
    list->selectedId = 90 + cycle % 5;
  }
}
