typedef unsigned char u8;
#include "wwdiy/shop.h"

/* The aspect (enum ShopRatingAspect) with the highest of the three scores;
 * on a tie the rules score wins over the others, and art over music. */
extern "C" int GetStrongestRatingAspect(int art, int music, int rules) {
  int winner;
  if (rules >= art) {
    if (rules >= music)
      winner = SHOP_RATING_RULES;
    else
      winner = SHOP_RATING_MUSIC;
  } else {
    if (art >= music)
      winner = SHOP_RATING_ART;
    else
      winner = SHOP_RATING_MUSIC;
  }
  return winner;
}
