/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectBoothOption ov002_021e7d4c_usa_SelectMenuCategory
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define SetMenuPanelControlsVisibility target_021e751c
#define SetMenuActionButtons target_021e9c2c
#define LayOutBoothOptions target_021ea520
#define SetMenuCategoryControlVisibility target_021ea710
#define ResetMenuOptionState target_021e6690
#define SetMenuMessageTextIfReady target_021eb284
#define MoveControlToControl target_0200ef78
#define InitializeMenuSlotDisplay target_021e5b10
#define MoveSpriteToObjectPos target_0200f144
#define StartSlotWidgetSlide target_021e59cc
#define PushControlAnimationKeyframe target_0200d840
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern MemberCallbackRecord gNoCallback;
extern ShopKindMessages gShopBoothOptionMessages;
extern int gShopBooth, gShopOption, gShopEntryMode, gShopKind;
void SetMenuPanelControlsVisibility(ShopScene *), SetMenuActionButtons(ShopScene *, int, int, MemberCallbackRecord),
    LayOutBoothOptions(ShopScene *, int), SetMenuCategoryControlVisibility(ShopScene *),
    SetEntryAnimation(MenuSprite *, int, int), ResetMenuOptionState(ShopScene *, MenuSprite *),
    SetMenuMessageTextIfReady(ShopScene *, int), SetControlVisibility(MenuSprite *, int),
    MoveControlToControl(MenuSprite *, MenuSprite *), InitializeMenuSlotDisplay(ShopScene *),
    MoveSpriteToObjectPos(MenuSprite *, MenuSprite *, int, int), StartSlotWidgetSlide(ShopScene *, int),
    PushControlAnimationKeyframe(u8 *, int);
}

/* Selects option `choice` (0-2) of the booth view of booths 0-2
 * (categorySprites[4]-[6]): sets gShopOption to it, shows its description
 * (message gShopBoothOptionMessages[gShopKind] + option, only in entry
 * mode 0), moves the marker (categorySprites[3]) onto categorySprites[option]
 * at once or over 8 frames, and updates the slot display. The marker shows
 * animation 1 for option 2 and 0 otherwise. A choice outside 0-2 hides the
 * marker. With `immediate` it first sets the action buttons (set 2) and the
 * booth's layout. */
extern "C" void SelectBoothOption(ShopScene *scene, int choice, int immediate) {
  if (immediate) {
    SetMenuPanelControlsVisibility(scene);
    SetMenuActionButtons(scene, 1, 2, gNoCallback);
    LayOutBoothOptions(scene, gShopBooth);
    SetMenuCategoryControlVisibility(scene);
  }
  for (int i = 0; i < SHOP_BOOTH_OPTIONS; i++) {
    MenuSprite *option = &scene->categorySprites[SHOP_CATEGORY_OPTIONS + i];
    SetEntryAnimation(option, gShopBooth, 0);
    ResetMenuOptionState(scene, option);
  }
  gShopOption = choice;
  if (choice >= 0 && choice < SHOP_BOOTH_OPTIONS) {
    if (!gShopEntryMode) {
      /* A copy of the whole table (the retail code copies it to the stack). */
      ShopKindMessages messages = gShopBoothOptionMessages;
      SetMenuMessageTextIfReady(scene, choice + messages.kind[gShopKind]);
    }
    SetControlVisibility(&scene->categorySprites[SHOP_CATEGORY_MARKER], 1);
    if (immediate) {
      MoveControlToControl(&scene->categorySprites[SHOP_CATEGORY_MARKER], &scene->categorySprites[gShopOption]);
      InitializeMenuSlotDisplay(scene);
    } else {
      MoveSpriteToObjectPos(&scene->categorySprites[SHOP_CATEGORY_MARKER], &scene->categorySprites[gShopOption], 8, 4);
      StartSlotWidgetSlide(scene, 1);
    }
    if (gShopOption == 2)
      SetEntryAnimation(&scene->categorySprites[SHOP_CATEGORY_MARKER], 1, gShopBooth);
    else
      SetEntryAnimation(&scene->categorySprites[SHOP_CATEGORY_MARKER], 0, 0);
    SetEntryAnimation(&scene->categorySprites[SHOP_CATEGORY_OPTIONS + gShopOption], gShopBooth, 1);
    /* Through a pointer to the array, as in SelectFourOptionMenuEntry: the
     * member form compiles differently. */
    MenuSprite *sprites = scene->categorySprites;
    PushControlAnimationKeyframe(sprites[SHOP_CATEGORY_OPTIONS + gShopOption].motion, 4);
  } else
    SetControlVisibility(&scene->categorySprites[SHOP_CATEGORY_MARKER], 0);
}
