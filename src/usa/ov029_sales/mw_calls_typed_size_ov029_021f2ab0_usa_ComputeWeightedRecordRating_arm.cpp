/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputeArtScore ov029_021f2ab0_usa_ComputeWeightedRecordRating
#define CountFramesOfObjectSize target_02031c24
#define FX_Div target_0208f6d8
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"
extern "C" {
int CountFramesOfObjectSize(ShopRatedGame *, int), FX_Div(int, int);
}

/* The art score of `game`, 20.12 (0-1.0): the objects' animation counts of
 * groups 0-3 (CountFramesOfObjectSize) weighted 1, 2, 3 and 4 and
 * capped at 130, as a fraction of 130, times the share of three hours
 * spent in editFrames[0]. */
extern "C" int ComputeArtScore(ShopRatedGame *game) {
  int a = CountFramesOfObjectSize(game, 0);
  int b = CountFramesOfObjectSize(game, 1);
  int d = CountFramesOfObjectSize(game, 3);
  int c = CountFramesOfObjectSize(game, 2);
  int total = a + (c * 3 + d * 4 + b * 2);
  if (total > SHOP_RATING_ART_MAX)
    total = SHOP_RATING_ART_MAX;
  int amount = FX_Div(total, SHOP_RATING_ART_MAX);
  unsigned frames = game->editFrames[SHOP_RATING_ART];
  int limited = frames < SHOP_RATING_EDIT_FRAMES ? frames : SHOP_RATING_EDIT_FRAMES;
  if (limited > SHOP_RATING_EDIT_FRAMES)
    limited = SHOP_RATING_EDIT_FRAMES;
  int time = FX_Div(limited, SHOP_RATING_EDIT_FRAMES);
  return ((long long)time * amount + 2048) >> 12;
}
