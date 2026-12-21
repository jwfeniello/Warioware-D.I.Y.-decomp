#include "wwdiy/mona_stage.h"

#define SetSpritePosition SetStageSpritePosition_ov021
extern "C" {
extern MonaShopPlace *gMonaProducts[];
void SetSpriteAnimationIndex(SpriteImage *, short), SetSpritePosition(StageSprite *, short, short);
}

/* Sets up the shop screen for product `product` (0-7): the pictures and
 * places of its ten sprites. */
extern "C" void MonaStage_ShowProduct(MonaStage *stage, int product) {
  if (product < 0)
    product = 0;
  if (product >= MONA_PRODUCTS)
    product = MONA_PRODUCTS - 1;
  MonaShopPlace *places = gMonaProducts[product];
  for (int i = 0; i < MONA_SHOP_SPRITES; ++i) {
    MonaShopPlace *place = places + i;
    StageSprite *sprite = &stage->shopSprites[i];
    SetSpriteAnimationIndex(&sprite->image, place->sequence);
    SetSpritePosition(sprite, place->x, place->y);
  }
}
