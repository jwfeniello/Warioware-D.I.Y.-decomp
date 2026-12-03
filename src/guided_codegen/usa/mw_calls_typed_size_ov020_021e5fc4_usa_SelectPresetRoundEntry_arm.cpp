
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
void target_021e5384(u8 *, int *, int);
void target_021e62c4(RoundList *, int, int, int, int);
extern const unsigned short target_021e76a6[];
extern const unsigned short target_021e7674[];
extern const unsigned short target_021e76e2[];
}

extern "C" void ov020_021e5fc4_usa_SelectPresetRoundEntry(RoundList *list) {
  int round = *(int *)(list->scene + 0x411f8);
  int index = round % 13;
  int cycle = round / 13;
  int base = target_021a2c78 * 18;
  target_021e62c4(list, round, 13, index, cycle);
  if (index == 0 && cycle == 0) {
    list->count = 0;
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e76a6[i] + base;
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    target_021e5384(target_01ffe200, list->order, list->count);
  } else if (index == 4 && cycle == 0) {
    list->count = 0;
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e7674[i] + base;
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    target_021e5384(target_01ffe200, list->order, list->count);
  } else if (index == 8 && cycle == 0) {
    list->count = 0;
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = target_021e76e2[i] + base;
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    target_021e5384(target_01ffe200, list->order, list->count);
  } else if (index == 0) {
    list->count = 0;
    for (int i = base; i < base + 18; i++) {
      list->entries[list->count].kind = 1;
      list->entries[list->count++].id = i;
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    target_021e5384(target_01ffe200, list->order, list->count);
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
