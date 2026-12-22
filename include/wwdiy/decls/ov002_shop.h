/* Routines and globals of ov002_shop that several of its sources share.
 *
 * Declared here once for the sources that use them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_OV002_SHOP_H
#define WWDIY_DECLS_OV002_SHOP_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Data, by address. */
/* data_ov002_021ed43c {0, 32, 64, 96, 127}: volume by index;
 * data_ov002_021ed434 {-64, -32, 0, 32, 64}: pan by index. */
extern u8 gShopVolumeByIndex[]; /* 0x021ed43c */ /* volume by index, {0, 32, 64, 96, 127} */

/* Routines, by address. */
int IsValidSlotIndex(int stage); /* 0x021de4e0 */

void SelectRankingBoothOption(void *scene, int choice, int immediate); /* 0x021e7f88 */
void OpenSalesRanking(void *self, int list, int period, int rank); /* 0x021e812c */
void OpenStageMenu(void *self, int stage); /* 0x021e907c */
void FinishListAnimations(void *scene, void *list); /* 0x021ea6d4 */
void ClampInt_021eaaec(int *value, int min, int max); /* 0x021eaaec */
void IsRankableItem(); /* 0x021ebd1c */
void CompareScoreRecords(); /* 0x021ebe98 */

#ifdef __cplusplus
}
#endif

#endif
