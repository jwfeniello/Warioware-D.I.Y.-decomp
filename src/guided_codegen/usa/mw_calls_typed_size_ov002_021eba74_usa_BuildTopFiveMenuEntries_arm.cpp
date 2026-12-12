/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildTopFiveMenuEntries ov002_021eba74_usa_BuildTopFiveMenuEntries
#define gSaveManager target_021a2d24
#define GetMenuEntryStatusByKind target_021ebd1c
#define GetSaveTableEntryEF2OrFA8 target_021ebdd8
#define CompareScoreRecords target_021ebe98
#define AllocWithFlags target_02002730
#define CollectScoredMenuEntries target_021ebc28
#define QSort target_020ab0b0
#define CopySelectionEntry target_021eb97c
#define FreeHeapLocked target_0200274c
/* NAMES END */
typedef unsigned char u8;
struct Entry {
  signed char bank, index;
  unsigned short score;
  char text[44];
};
extern "C" {
extern u8 gSaveManager[];
void GetMenuEntryStatusByKind(), GetSaveTableEntryEF2OrFA8(), CompareScoreRecords();
Entry *AllocWithFlags(int, int);
unsigned CollectScoredMenuEntries(u8 *, u8 *, Entry *, int, void (*)(), void (*)());
void QSort(Entry *, unsigned, int, void (*)()),
    CopySelectionEntry(Entry *, Entry *), FreeHeapLocked(Entry *);
}

extern "C" void
BuildTopFiveMenuEntries(u8 *scene, int category, u8 *data) {
  if (category)
    return;
  if (!data)
    data = gSaveManager;
  Entry *entries = AllocWithFlags(0x21c0, 0);
  for (int i = 0; i < 5; i++)
    *(signed char *)(scene + i * 48 + 0x2dc85) = -1;
  unsigned count = CollectScoredMenuEntries(scene, data, entries, category,
                                   GetMenuEntryStatusByKind, GetSaveTableEntryEF2OrFA8);
  QSort(entries, count, 48, CompareScoreRecords);
  for (int i = 0; i < count && i < 5; i++) {
    CopySelectionEntry((Entry *)(scene + 0x2dc84 + i * 48), entries + i);
    if (!*(unsigned short *)(scene + i * 48 + 0x2dc86))
      *(signed char *)(scene + i * 48 + 0x2dc85) = -1;
  }
  if (entries)
    FreeHeapLocked(entries);
}
