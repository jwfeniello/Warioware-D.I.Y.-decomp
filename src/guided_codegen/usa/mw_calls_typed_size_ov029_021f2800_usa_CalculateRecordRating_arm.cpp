/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RateShippedGame ov029_021f2800_usa_CalculateRecordRating
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define CountUsedRecordSlots target_02028c68
#define ClampS8_021f2a70 target_021f2a70
#define gRandom target_01ffe200
#define gSaveManager target_021a2d24
#define ComputeArtScore target_021f2ab0
#define ComputeMusicScore target_021f2bf8
#define ComputeRulesScore target_021f2b58
#define GetStrongestRatingAspect target_021f2a8c
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/shop.h"
extern "C" {
extern u8 gRandom[], gSaveManager[];
int ComputeArtScore(ShopRatedGame *), ComputeMusicScore(ShopRatedGame *),
    ComputeRulesScore(ShopRatedGame *), GetStrongestRatingAspect(int, int, int),
    RandomRangeInclusive_01ff80b4(u8 *, int, int), CountUsedRecordSlots(u8 *);
void ClampS8_021f2a70(s8 *, int, int);
}
/* value * weight in 20.12, rounded. */
static inline int weighted(int value, int weight) {
  return ((long long)value * weight + 2048) >> 12;
}

/* The weights of the three scores in the rating: 8, 4 and 9 (20.12). */
#define ART_WEIGHT 32768
#define MUSIC_WEIGHT 16384
#define RULES_WEIGHT 36864

/* Rates `game` when it is shipped: works out the three scores (art, music,
 * rules, 0-1.0 each), stores the strongest in `aspect`, and the rating
 * 8 * art + 4 * music + 9 * rules (0-21) clamped to 0-19, then varied at
 * random: 19 stays 19 only on a 1-in-5 roll when the save has at least 80
 * used slots (CountUsedRecordSlots) and otherwise becomes 18, 16, 14, 12
 * or 10; 18 becomes 18, 17 or 16; 11-17 move by +1, 0 or -3; 0-10 by -1
 * to +1. A rating of 17 or less gains 1 when 60 or more slots are used.
 * The result, clamped to 0-19, goes to `rating`. */
extern "C" void RateShippedGame(ShopRatedGame *game) {
  u8 *rng = gRandom;
  u8 *save = gSaveManager;
  int art = ComputeArtScore(game), music = ComputeMusicScore(game),
      rules = ComputeRulesScore(game);
  game->aspect = GetStrongestRatingAspect(art, music, rules);
  s8 rating = (weighted(music, MUSIC_WEIGHT) +
               (weighted(art, ART_WEIGHT) + weighted(rules, RULES_WEIGHT))) >>
              12;
  ClampS8_021f2a70(&rating, 0, SHOP_RATING_TOP);
  if (rating == 19) {
    s8 roll = RandomRangeInclusive_01ff80b4(rng, 0, 4);
    if (roll == 0 && CountUsedRecordSlots(save) >= 80)
      rating = 19;
    else if (roll == 1)
      rating = 18;
    else if (roll == 2)
      rating = 16;
    else if (roll == 3)
      rating = 14;
    else if (roll == 4)
      rating = 12;
    else
      rating = 10;
  } else if (rating == 18) {
    s8 roll = RandomRangeInclusive_01ff80b4(rng, 0, 2);
    switch (roll) {
    case 0:
      rating = 18;
      break;
    case 1:
      rating = 17;
      break;
    case 2:
      rating = 16;
      break;
    }
  } else if (rating >= 11 && rating <= 17) {
    s8 roll = RandomRangeInclusive_01ff80b4(rng, 0, 2);
    switch (roll) {
    case 0:
      roll = 1;
      break;
    case 1:
      roll = 0;
      break;
    case 2:
      roll = -3;
      break;
    }
    rating += roll;
  } else if (rating >= 0 && rating <= 10)
    rating += (s8)RandomRangeInclusive_01ff80b4(rng, -1, 1);
  if (rating <= 17 && CountUsedRecordSlots(save) >= 60)
    rating++;
  ClampS8_021f2a70(&rating, 0, SHOP_RATING_TOP);
  game->rating = rating;
}
