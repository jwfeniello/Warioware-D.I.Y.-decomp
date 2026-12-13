/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RollDailyGameSales ov029_021f26e0_usa_RollRecordRatingBonus
#define gRandom target_01ffe200
#define RandomRangeInclusive_01ff8090 target_01ff8090
#define ClampU16 target_021f27e4
#define gSaveManager target_021a2d24
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
#include "wwdiy/shop.h"
#include "wwdiy/save.h"
extern "C" {
extern SaveRecord gSaveManager;
extern u8 gShopSalesRolls[], gRandom[],
    gShopSalesChance[SHOP_RATING_ASPECTS][SHOP_RATING_LEVELS][SHOP_RATING_WEEKS];
unsigned RandomRangeInclusive_01ff8090(u8 *, int, int);
void ClampU16(u16 *, int, int);
}

/* One day's sales of `game`, `age` days after its release (0-83): rolls
 * gShopSalesRolls[saveDay % 84] times with a chance of
 * gShopSalesChance[aspect][rating][age / 7] minus a random 0-10 percent
 * (kept within 1-100) and returns how many rolls sold. The second argument
 * is not used. */
extern "C" unsigned char RollDailyGameSales(ShopRatedGame *game, int unused, int age) {
  u8 tries = gShopSalesRolls[gSaveManager.saveDay % SHOP_RATING_CYCLE_DAYS];
  int sales = 0;
  int penalty = RandomRangeInclusive_01ff8090(gRandom, 0, 10);
  u16 aspect = game->aspect;
  ClampU16(&aspect, 0, SHOP_RATING_ASPECTS - 1);
  u16 rating = game->rating;
  ClampU16(&rating, 0, SHOP_RATING_TOP);
  int chance = gShopSalesChance[aspect][rating][age / 7] - penalty;
  if (chance < 1)
    chance = 1;
  if (chance > 100)
    chance = 100;
  for (int i = 0; i < tries; i++) {
    if (RandomRangeInclusive_01ff8090(gRandom, 0, 99) < chance)
      ++sales;
  }
  return sales;
}
