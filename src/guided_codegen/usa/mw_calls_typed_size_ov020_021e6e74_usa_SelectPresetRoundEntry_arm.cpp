/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectPresetRoundEntry_021e6e74 ov020_021e6e74_usa_SelectPresetRoundEntry
#define ShuffleIndexArray target_021e5384
#define ClampInt_021e4fac target_021e4fac
#define GetSaveRecordTableEntry target_0202a41c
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
extern int target_020c0b70;
extern u8 target_021a2d24[];
extern const unsigned short target_021e76ec[];
int GetSaveRecordTableEntry(u8 *, int, int);
void ClampInt_021e4fac(int *, int, int);
}

extern "C" void SelectPresetRoundEntry_021e6e74(RoundList *list) {
  int round = *(int *)(list->scene + 0x411f8);
  if (round == 0)
    target_020c0b70 = 160;
  else
    target_020c0b70 += 5;
  ClampInt_021e4fac(&target_020c0b70, 120, 260);
  if (round == 0 || (list->count && round % list->count == 0)) {
    list->count = 0;
    for (int i = 0; i < 40; i++) {
      list->entries[list->count].kind = 1;
      int pos = list->count++;
      list->entries[pos].id = target_021e76ec[i];
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexArray(target_01ffe200, list->order, list->count);
  }
  int n = round % list->count;
  list->selectedKind = list->entries[list->order[n]].kind;
  list->selectedId = list->entries[list->order[n]].id;
}
