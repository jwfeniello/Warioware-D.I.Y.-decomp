/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectRankingBoothOption ov002_021e7f88_usa_SelectSingleMenuOption
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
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
extern int gShopOption;
void SetMenuPanelControlsVisibility(ShopScene *), SetMenuActionButtons(ShopScene *, int, int, MemberCallbackRecord),
    LayOutBoothOptions(ShopScene *, int), SetMenuCategoryControlVisibility(ShopScene *),
    SetEntryAnimation(MenuSprite *, int, int), ResetMenuOptionState(ShopScene *, MenuSprite *),
    SetMenuMessageTextIfReady(ShopScene *, int), SetControlVisibility(void *, int),
    MoveControlToControl(MenuSprite *, MenuSprite *), InitializeMenuSlotDisplay(ShopScene *),
    MoveSpriteToObjectPos(MenuSprite *, MenuSprite *, int, int), StartSlotWidgetSlide(ShopScene *, int),
    PushControlAnimationKeyframe(u8 *, int);
}

/* Selects the one option of booth 3, the sales rankings (optionSprites[2]):
 * as SelectMenuCategory, with message SHOP_MSG_RANKING_OPTION and the marker
 * optionSprites[1]. With `immediate` it first sets the action buttons
 * (set 3), the layout of booth 3 and shows the option list. */
extern "C" void SelectRankingBoothOption(ShopScene *scene, int choice, int immediate) {
  if (immediate) {
    SetMenuPanelControlsVisibility(scene);
    SetMenuActionButtons(scene, 1, 3, gNoCallback);
    LayOutBoothOptions(scene, 3);
    SetControlVisibility(&scene->optionList, 1);
    SetMenuCategoryControlVisibility(scene);
  }
  MenuSprite *sprites = scene->optionSprites;
  SetEntryAnimation(&sprites[SHOP_OPTION_FIRST], 0, 0);
  ResetMenuOptionState(scene, &sprites[SHOP_OPTION_FIRST]);
  gShopOption = choice;
  if (choice >= 0 && choice < 1) {
    SetMenuMessageTextIfReady(scene, choice + SHOP_MSG_RANKING_OPTION);
    SetControlVisibility(&scene->optionSprites[SHOP_OPTION_MARKER], 1);
    if (immediate) {
      MoveControlToControl(&scene->optionSprites[SHOP_OPTION_MARKER], &scene->optionSprites[gShopOption]);
      InitializeMenuSlotDisplay(scene);
    } else {
      MoveSpriteToObjectPos(&scene->optionSprites[SHOP_OPTION_MARKER], &scene->optionSprites[gShopOption], 8, 4);
      StartSlotWidgetSlide(scene, 1);
    }
    SetEntryAnimation(&scene->optionSprites[SHOP_OPTION_FIRST + gShopOption], 0, 1);
    /* Through a pointer to the array, as in SelectFourOptionMenuEntry: the
     * member form compiles differently. */
    MenuSprite *options = scene->optionSprites;
    PushControlAnimationKeyframe(options[SHOP_OPTION_FIRST + gShopOption].motion, 4);
  } else
    SetControlVisibility(&scene->optionSprites[SHOP_OPTION_MARKER], 0);
}
