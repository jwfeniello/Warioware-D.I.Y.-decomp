/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildTopFiveMenuEntries ov002_021eba74_usa_BuildTopFiveMenuEntries
#define gSaveManager target_021a2d24
#define CompareScoreRecords target_021ebe98
#define IsRankableItem target_021ebd1c
#define GetGameSalesYesterday target_021ebdd8
#define AllocWithFlags target_02002730
#define CollectScoredMenuEntries target_021ebc28
#define QSort target_020ab0b0
#define CopyRankEntry target_021eb97c
#define FreeHeapLocked target_0200274c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern u8 gSaveManager[];
void IsRankableItem(), GetGameSalesYesterday(), CompareScoreRecords();
ShopRankEntry *AllocWithFlags(int, int);
unsigned CollectScoredMenuEntries(ShopScene *, u8 *, ShopRankEntry *, int, void (*)(), void (*)());
void QSort(ShopRankEntry *, unsigned, int, void (*)()),
    CopyRankEntry(ShopRankEntry *, ShopRankEntry *), FreeHeapLocked(ShopRankEntry *);
}

#define ENTRY_BUFFER_BYTES 0x21c0        /* 180 ShopRankEntry: both groups of 90 */

/* Fills topFive with the five best entries of `save` (gSaveManager when
 * null) by a fourth stat, SaveRecord.salesYesterday / salesYesterdayBuiltin (own / built-in
 * games): collects them into a heap buffer, sorts them with
 * CompareScoreRecords and copies the first five; an entry with value 0 is
 * marked empty (index -1), as are the places left over. Only for the game
 * kind (`kind` 0, SAVE_KIND_GAME); other kinds do nothing. */
extern "C" void BuildTopFiveMenuEntries(ShopScene *scene, int kind, u8 *save) {
  if (kind)
    return;
  if (!save)
    save = gSaveManager;
  ShopRankEntry *entries = AllocWithFlags(ENTRY_BUFFER_BYTES, 0);
  for (int i = 0; i < SHOP_TOP_FIVE; i++)
    scene->topFive[i].index = -1;
  unsigned count = CollectScoredMenuEntries(scene, save, entries, kind,
                                            IsRankableItem, GetGameSalesYesterday);
  QSort(entries, count, sizeof(ShopRankEntry), CompareScoreRecords);
  for (int i = 0; i < count && i < SHOP_TOP_FIVE; i++) {
    CopyRankEntry(&scene->topFive[i], entries + i);
    if (!scene->topFive[i].value)
      scene->topFive[i].index = -1;
  }
  if (entries)
    FreeHeapLocked(entries);
}
