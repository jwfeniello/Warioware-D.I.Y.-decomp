
#include "src/guided_codegen/usa/ov020_round_list.h"
extern "C" {
extern u8 target_021a2d24[], target_01ffe200[];
extern const unsigned short target_021e76ec[];
extern int target_020c0b70;
int target_0202a41c(u8 *, int, int);
void target_021e4fac(int *, int, int), target_021e5384(u8 *, int *, int);
}

extern "C" void ov020_021e7480_usa_SelectMixedPresetEntry(RoundList *list) {
  int round = *(int *)(list->scene + 0x411f8);
  if (round == 0)
    target_020c0b70 = 160;
  else
    target_020c0b70 += 4;
  target_021e4fac(&target_020c0b70, 120, 240);
  if (round == 0 || (list->count && round % list->count == 0)) {
    list->count = 0;
    for (int i = 0; i < 40; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e76ec[i];
    }
    for (int i = 0; i < 90; i++) {
      if (target_0202a41c(target_021a2d24, 0, i)) {
        list->entries[list->count].kind = 0;
        list->entries[list->count++].id = i;
      }
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    target_021e5384(target_01ffe200, list->order, list->count);
  }
  int n = round % list->count;
  list->selectedKind = list->entries[list->order[n]].kind;
  list->selectedId = list->entries[list->order[n]].id;
}
