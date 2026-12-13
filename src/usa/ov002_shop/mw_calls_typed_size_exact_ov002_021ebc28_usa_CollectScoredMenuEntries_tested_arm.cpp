/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CollectScoredMenuEntries ov002_021ebc28_usa_CollectScoredMenuEntries_v0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

/* A per-item query on a save: (save, group, SaveKind, item). */
typedef int (*Query)(u8 *, int, int, int);

/* Collects a ShopRankEntry for every item that `available` accepts, first
 * the 90 own items (group 0), then the 90 built-in ones (group 1), with
 * the value `score` gives; returns how many it wrote to `entries`.
 * The unused arrays only reproduce constant data CodeWarrior emitted around
 * this function's tables in the file's .rodata; their copies are optimised
 * away. */
extern "C" int CollectScoredMenuEntries(void *scene, u8 *data, ShopRankEntry *entries, int kind, Query available,
                                        Query score) {
  int limits[2] = {SHOP_RANK_GROUP_ITEMS, SHOP_RANK_GROUP_ITEMS};
  int types[2] = {SHOP_RANK_GROUP_OWN, SHOP_RANK_GROUP_BUILTIN};
  signed char groups[2] = {SHOP_RANK_GROUP_OWN, SHOP_RANK_GROUP_BUILTIN};
  int k0[2] = {4653111, 87};
  int k1[2] = {546, 530};
  int k2[2] = {2, 9999};
  int k3[2] = {10, 2};
  int k4[2] = {0, 1};
  int k5[2] = {3866672, 6094930};
  int count = 0;
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < limits[i]; j++) {
      if (available(data, types[i], kind, j)) {
        ShopRankEntry *entry = entries + count;
        entry->group = groups[i];
        entry->index = j;
        entry->value = score(data, types[i], kind, j);
        count++;
      }
    }
  }
  return count;
}
