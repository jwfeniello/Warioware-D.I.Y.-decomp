/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetRankingEntry ov002_021eb42c_usa_GetRankedMenuRecord
#define GetRankedRecordValue2E315 target_021eb57c
#define GetRankedRecordValue2DD75 target_021eb5b0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
int GetRankedRecordValue2E315(ShopScene *, int, int), GetRankedRecordValue2DD75(ShopScene *, int, int);
}

/* Returns the entry at place `rank` (0-9) of sales ranking `list` (enum
 * ShopRankingList) for period `period`, or null for a rank outside 0-9:
 * builtinRanks[period][rank] for the built-in list, ownRanks[period][rank] for the
 * own list, and for the merged list (and any other value) the rank-th
 * entry of the two tables merged by value, a built-in entry first only
 * when its value is higher. The entry may be empty (index -1). */
extern "C" ShopRankEntry *GetRankingEntry(ShopScene *scene, int list, int period, int rank) {
  if (rank < 0 || rank >= SHOP_RANKS)
    return 0;
  switch (list) {
  case SHOP_RANKING_ALL:
  default: {
    int own;
    int builtin;
    int i;
    builtin = own = 0;
    for (i = 0; i <= rank; i++) {
      if (GetRankedRecordValue2E315(scene, period, builtin) > GetRankedRecordValue2DD75(scene, period, own)) {
        if (i == rank)
          return &scene->builtinRanks[period][builtin];
        builtin++;
      } else {
        if (i == rank)
          return &scene->ownRanks[period][own];
        own++;
      }
    }
    break;
  }
  case SHOP_RANKING_BUILTIN:
    return &scene->builtinRanks[period][rank];
  case SHOP_RANKING_OWN:
    return &scene->ownRanks[period][rank];
  }
  return 0;
}
