/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadRankingNames ov002_021eb9d4_usa_RefreshMenuEntryTextTables
#define LoadRankingEntryNames target_021ebb80
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" int LoadRankingEntryNames(ShopScene *, ShopRankEntry *, int, int);

/* Fills in the names of every entry of the rank tables: LoadRankingEntryNames
 * for ownRanks[period][rank] (last argument 0, own) and builtinRanks[period][rank]
 * (1, built-in). Returns 1 as soon as one call returns nonzero, probably
 * when the tables have to be ranked again (RefreshMenuEntryDisplay then
 * sorts again and repeats), else 0. */
extern "C" int LoadRankingNames(ShopScene *scene) {
  for (int i = 0; i < SHOP_RANKING_PERIODS; i++) {
    for (int j = 0; j < SHOP_RANKS; j++) {
      if (LoadRankingEntryNames(scene, &scene->ownRanks[i][j], 0, SHOP_RANK_GROUP_OWN))
        return 1;
      if (LoadRankingEntryNames(scene, &scene->builtinRanks[i][j], 0, SHOP_RANK_GROUP_BUILTIN))
        return 1;
    }
  }
  return 0;
}
