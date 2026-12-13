/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SplitRankingByGroup ov002_021eb87c_usa_RankMenuEntriesByScore
#define CopyRankEntry target_021eb97c
#define MemClear target_020b68d0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
void CopyRankEntry(ShopRankEntry *, ShopRankEntry *);
}
extern "C" void MemClear(void *, unsigned);

#define NOT_RANKED 255

/* Splits `count` entries sorted by value (highest first) into the top
 * SHOP_RANKS of each group: own entries (group 0) are copied to `own`,
 * built-in ones (group 1) to `builtin`. When the rank byte tables are
 * given it also stores each entry's place (1-based, shared by equal
 * values) at its index in the table of its group, or 255 for a value of
 * 0. Does nothing without entries or tables. The scene is not used. */
extern "C" void SplitRankingByGroup(void *scene, ShopRankEntry *entries, unsigned count, ShopRankEntry *own,
                                       ShopRankEntry *builtin, u8 *ownRanks, u8 *builtinRanks) {
  if (!entries || !own || !builtin)
    return;
  int used[2];
  MemClear(used, sizeof(used));
  ShopRankEntry *lists[2] = {own, builtin};
  u8 *ranks[2] = {ownRanks, builtinRanks};
  int last = 0;
  u8 place = 1;
  for (int i = 0; i < count; i++) {
    ShopRankEntry *e = entries + i;
    int group = e->group;
    int index = e->index;
    int value = e->value;
    if (value) {
      if (used[group] < SHOP_RANKS) {
        CopyRankEntry(lists[group] + used[group], e);
        used[group]++;
      }
      if (value != last) {
        place = i + 1;
        last = value;
      }
      if (ranks[group])
        ranks[group][index] = place;
    } else if (ranks[group])
      ranks[group][index] = NOT_RANKED;
  }
}
