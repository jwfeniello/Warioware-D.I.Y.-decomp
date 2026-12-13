/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LayOutBoothOptions ov002_021ea520_usa_ApplyMenuCategoryLayout
#define SetControlVisibility target_0200ea20
#define gShopBoothOptionLayouts target_021f0acc
#define gShopBoothOptionMarkLayouts target_021ed9dc
#define SetSpritePosition_021e194c target_021e194c
#define SetWidgetListVisibility target_020116a4
#define SetMenuItemPosition1A target_021e1958
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

/* A member callback as two words. */
struct Pair {
  int values[2];
};
/* A 0x40-byte layout record of a booth option, read as: position, touch
 * size and at 0x18 the press callback. */
struct OptionLayout {
  short id, x, y;
  u8 width, height, pad[16];
  int press[2];                  /* 0x18 */
  u8 rest[32];
};
extern "C" {
/* data_ov002_021f0acc: [booth][option] the option sprites (categorySprites
 * [0]-[2]); data_ov002_021ed9dc: [booth][option] the option marks ([4]-[6]). */
extern OptionLayout gShopBoothOptionLayouts[][3], gShopBoothOptionMarkLayouts[][3];
extern int gShopEntryMode;
void SetControlVisibility(void *, int), SetWidgetListVisibility(SceneList *, int),
    SetSpritePosition_021e194c(MenuSprite *, int, int), SetMenuItemPosition1A(MenuSprite *, int, int);
}

/* Lays out the option sprites of booth `booth`: shows the category list,
 * places categorySprites[0]-[2] (position, touch size, press callback)
 * and [4]-[6] from the booth's layout records. In entry mode 2 and for
 * booth 2 (comics, two options) categorySprites[2] and [6] are hidden;
 * booth 3 hides [0]-[6] (it uses the option list instead). */
extern "C" void LayOutBoothOptions(u8 *self, int booth) {
  ShopScene *scene = (ShopScene *)self;
  SetControlVisibility(&scene->categoryList, 1);
  SetWidgetListVisibility(&scene->categoryList, 1);
  if (gShopEntryMode == 2) {
    SetControlVisibility(&scene->categorySprites[2], 0);
    SetControlVisibility(&scene->categorySprites[6], 0);
  }
  for (int i = 0; i < SHOP_BOOTH_OPTIONS; i++) {
    OptionLayout *entry = &gShopBoothOptionLayouts[booth][i];
    /* categorySprites[i] and its press callback (+0x6C) as byte offsets
     * from the scene taken as bytes (`self`): the member forms, or
     * offsets from a ShopScene pointer, compile differently. */
    MenuSprite *option = (MenuSprite *)(self + 0x4d2c + i * 368);
    SetSpritePosition_021e194c(option, gShopBoothOptionLayouts[booth][i].x, gShopBoothOptionLayouts[booth][i].y);
    SetMenuItemPosition1A(option, gShopBoothOptionLayouts[booth][i].width, gShopBoothOptionLayouts[booth][i].height);
    *(Pair *)(self + i * 368 + 0x4d98) = *(Pair *)gShopBoothOptionLayouts[booth][i].press;
    SetSpritePosition_021e194c((MenuSprite *)(self + 0x4d2c + (i + SHOP_CATEGORY_OPTIONS) * 368),
                               (&gShopBoothOptionMarkLayouts[booth][i])->x, (&gShopBoothOptionMarkLayouts[booth][i])->y);
  }
  switch (booth) {
  case 0:
  case 1:
    break;
  case 2:
    SetControlVisibility(&scene->categorySprites[2], 0);
    SetControlVisibility(&scene->categorySprites[6], 0);
    break;
  case 3:
    SetControlVisibility(&scene->categorySprites[0], 0);
    SetControlVisibility(&scene->categorySprites[1], 0);
    SetControlVisibility(&scene->categorySprites[2], 0);
    SetControlVisibility(&scene->categorySprites[3], 0);
    SetControlVisibility(&scene->categorySprites[4], 0);
    SetControlVisibility(&scene->categorySprites[5], 0);
    SetControlVisibility(&scene->categorySprites[6], 0);
    break;
  }
}
