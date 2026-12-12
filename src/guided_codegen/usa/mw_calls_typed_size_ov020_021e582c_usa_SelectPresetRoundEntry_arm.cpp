/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectPresetRoundEntry_021e582c ov020_021e582c_usa_SelectPresetRoundEntry
#define ShuffleIndexArray target_021e5384
#define LoadPresetRoundEntryA target_021e5b2c
/* NAMES END */

typedef unsigned char u8;
struct Entry {
  unsigned short kind, id;
};
struct RoundList {
  u8 *scene;
  u8 pad;
  u8 special;
  u8 unknown[2];
  int order[256];
  int count;
  Entry entries[256];
  int selectedKind, selectedId;
};
extern "C" {
extern int target_021a2c78;
extern u8 target_01ffe200[];
void ShuffleIndexArray(u8 *, int *, int);
void LoadPresetRoundEntryA(RoundList *, int, int, int, int);
extern const unsigned short target_021e7692[];
extern const unsigned short target_021e769c[];
extern const unsigned short target_021e765c[];
}

extern "C" void SelectPresetRoundEntry_021e582c(RoundList *list) {
  int round = *(int *)(list->scene + 0x411f8);
  int index = round % 12;
  int cycle = round / 12;
  int base = target_021a2c78 * 18;
  LoadPresetRoundEntryA(list, round, 12, index, cycle);
  if (index == 0 && cycle == 0) {
    list->count = 0;
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e7692[i] + base;
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexArray(target_01ffe200, list->order, list->count);
  } else if (index == 4 && cycle == 0) {
    list->count = 0;
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e769c[i] + base;
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexArray(target_01ffe200, list->order, list->count);
  } else if (index == 8 && cycle == 0) {
    list->count = 0;
    for (int i = 0; i < 4; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e765c[i] + base;
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexArray(target_01ffe200, list->order, list->count);
  } else if (index == 0) {
    list->count = 0;
    for (int i = base; i < base + 18; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = i;
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexArray(target_01ffe200, list->order, list->count);
  }
  int id;
  if (!list->special) {
    int n = index % list->count;
    list->selectedKind = list->entries[list->order[n]].kind;
    id = list->entries[list->order[n]].id;
    goto chosen;
  }
  {
    list->selectedKind = 1;
    id = target_021a2c78 + 90;
  }
chosen:
  list->selectedId = id;
}
