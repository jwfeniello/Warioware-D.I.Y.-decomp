/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputeRulesScore ov029_021f2b58_usa_ComputeCombinedRecordRating
#define HwDivide64ThenConvert target_0208f6d8
#define SumRecordFieldAAcrossObjects target_02031ca4
#define SumRecordFieldBAcrossObjects target_02031d24
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"
extern "C" {
int SumRecordFieldAAcrossObjects(ShopRatedGame *), SumRecordFieldBAcrossObjects(ShopRatedGame *),
    HwDivide64ThenConvert(int, int);
}

/* The rules score of `game`, 20.12 (0-1.0): the preview plays (capped at
 * 800) plus two sums over the objects (SumRecordFieldA/BAcrossObjects,
 * together capped at 270), as a fraction of 1070, times the share of three
 * hours spent in editFrames[2] (the microgame editor). */
extern "C" int ComputeRulesScore(ShopRatedGame *game) {
  unsigned count = game->previewPlays;
  int plays = count < SHOP_RATING_PREVIEW_PLAYS ? count : SHOP_RATING_PREVIEW_PLAYS;
  if (plays > SHOP_RATING_PREVIEW_PLAYS)
    plays = SHOP_RATING_PREVIEW_PLAYS;
  int first = SumRecordFieldAAcrossObjects(game);
  int sum = first + SumRecordFieldBAcrossObjects(game);
  if (sum > SHOP_RATING_RULE_COUNT_MAX)
    sum = SHOP_RATING_RULE_COUNT_MAX;
  int amount = HwDivide64ThenConvert(plays + sum, SHOP_RATING_PREVIEW_PLAYS + SHOP_RATING_RULE_COUNT_MAX);
  unsigned frames = game->editFrames[SHOP_RATING_RULES];
  int limited = frames < SHOP_RATING_EDIT_FRAMES ? frames : SHOP_RATING_EDIT_FRAMES;
  if (limited > SHOP_RATING_EDIT_FRAMES)
    limited = SHOP_RATING_EDIT_FRAMES;
  int time = HwDivide64ThenConvert(limited, SHOP_RATING_EDIT_FRAMES);
  return ((long long)time * amount + 2048) >> 12;
}
