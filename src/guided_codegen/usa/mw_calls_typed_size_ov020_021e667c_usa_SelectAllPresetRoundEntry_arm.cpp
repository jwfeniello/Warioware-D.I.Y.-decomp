/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectAllPresetRoundEntry ov020_021e667c_usa_SelectAllPresetRoundEntry
#define ShuffleIndexArray target_021e5384
#define ClampInt_021e4fac target_021e4fac
#define SelectMode1WithSound target_021e7674
#define AdvanceRoundSpeedCounter target_021e57ac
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
extern int target_020c0b70;
void ClampInt_021e4fac(int *, int, int);
extern const unsigned short target_021e7664[];
extern const unsigned short target_021e76c4[];
extern const unsigned short target_021e7692[];
extern const unsigned short target_021e7688[];
extern const unsigned short target_021e76a6[];
extern const unsigned short target_021e76d8[];
extern const unsigned short target_021e76ba[];
extern const unsigned short target_021e769c[];
extern const unsigned short target_021e767e[];
extern const unsigned short SelectMode1WithSound[];
extern const unsigned short target_021e76ce[];
extern const unsigned short target_021e76b0[];
extern const unsigned short target_021e765c[];
extern const unsigned short target_021e766c[];
extern const unsigned short target_021e76e2[];
}

extern "C" void SelectAllPresetRoundEntry(RoundList *list) {
  int round = *(int *)(list->scene + 0x411f8);
  int index = round % 13;
  int cycle = round / 13;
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
  if (index == 0 && cycle == 0) {
    list->count = 0;
    for (int i = 0; i < 4; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e7664[i] + 0;
    }
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e76c4[i] + 18;
    }
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e7692[i] + 36;
    }
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e7688[i] + 54;
    }
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e76a6[i] + 72;
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexArray(target_01ffe200, list->order, list->count);
  } else if (index == 0 && cycle == 1) {
    list->count = 0;
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e76d8[i] + 0;
    }
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e76ba[i] + 18;
    }
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e769c[i] + 36;
    }
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e767e[i] + 54;
    }
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = SelectMode1WithSound[i] + 72;
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexArray(target_01ffe200, list->order, list->count);
  } else if (index == 0 && cycle == 2) {
    list->count = 0;
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e76ce[i] + 0;
    }
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e76b0[i] + 18;
    }
    for (int i = 0; i < 4; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e765c[i] + 36;
    }
    for (int i = 0; i < 4; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e766c[i] + 54;
    }
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e76e2[i] + 72;
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexArray(target_01ffe200, list->order, list->count);
  } else if (index == 0 && cycle == 3) {
    list->count = 0;
    for (int i = 0; i < 90; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = i;
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexArray(target_01ffe200, list->order, list->count);
  } else if ((round - 39) % list->count == 0) {
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexArray(target_01ffe200, list->order, list->count);
  }
  if (!list->special) {
    if (cycle <= 2) {
      int n = index % list->count;
      list->selectedKind = list->entries[list->order[n]].kind;
      list->selectedId = list->entries[list->order[n]].id;
      return;
    }
    int n = (round - 39) % list->count;
    list->selectedKind = list->entries[list->order[n]].kind;
    list->selectedId = list->entries[list->order[n]].id;
    return;
  }
  list->selectedKind = 1;
  list->selectedId = cycle % 5 + 90;
}
