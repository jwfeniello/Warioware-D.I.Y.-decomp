/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputeArtScore ov029_021f2ab0_usa_ComputeWeightedRecordRating
#define SumObjectAnimationBytesForGroup target_02031c24
#define HwDivide64ThenConvert target_0208f6d8
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"
extern "C" {
int SumObjectAnimationBytesForGroup(ShopRatedGame *, int), HwDivide64ThenConvert(int, int);
}

/* The art score of `game`, 20.12 (0-1.0): the objects' animation counts of
 * groups 0-3 (SumObjectAnimationBytesForGroup) weighted 1, 2, 3 and 4 and
 * capped at 130, as a fraction of 130, times the share of three hours
 * spent in editFrames[0]. */
extern "C" int ComputeArtScore(ShopRatedGame *game) {
  int a = SumObjectAnimationBytesForGroup(game, 0);
  int b = SumObjectAnimationBytesForGroup(game, 1);
  int d = SumObjectAnimationBytesForGroup(game, 3);
  int c = SumObjectAnimationBytesForGroup(game, 2);
  int total = a + (c * 3 + d * 4 + b * 2);
  if (total > SHOP_RATING_ART_MAX)
    total = SHOP_RATING_ART_MAX;
  int amount = HwDivide64ThenConvert(total, SHOP_RATING_ART_MAX);
  unsigned frames = game->editFrames[SHOP_RATING_ART];
  int limited = frames < SHOP_RATING_EDIT_FRAMES ? frames : SHOP_RATING_EDIT_FRAMES;
  if (limited > SHOP_RATING_EDIT_FRAMES)
    limited = SHOP_RATING_EDIT_FRAMES;
  int time = HwDivide64ThenConvert(limited, SHOP_RATING_EDIT_FRAMES);
  return ((long long)time * amount + 2048) >> 12;
}
