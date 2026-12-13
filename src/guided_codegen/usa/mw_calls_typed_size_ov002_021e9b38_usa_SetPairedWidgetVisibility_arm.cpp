/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetExitButtonEnabled ov002_021e9b38_usa_SetPairedWidgetVisibility
#define InitMenuButtonFromLayout target_021e9a6c
#define SetWidgetListEnabled target_021e9ab0
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern int gShopEntryMode;
/* data_ov002_021efff0 / data_ov002_021f01cc: the layout record of the exit
 * button in entry mode 2 and in the other modes. */
extern u8 target_021efff0[], target_021f01cc[];
extern MemberCallbackRecord gShopSteps[];
void InitMenuButtonFromLayout(ShopScene *, MenuSprite *, u8 *),
    SetWidgetListEnabled(ShopScene *, SceneList *, int, MemberCallbackRecord),
    SetControlVisibility(MenuSprite *, int), SetAnimationActive(MenuSprite *, int);
}

/* Shows or hides the two sprites of the pair list. When `active`, the first
 * one (pairSprites[0]) is set up from the layout of the entry mode and
 * pressing it runs ExitShop (gShopSteps[SHOP_STEP_EXIT],
 * StartDefaultMenuCursorTransition), so it is probably the exit button.
 * The list is enabled or disabled with `callback`, and both sprites shown
 * and animated while `active`. */
extern "C" void SetExitButtonEnabled(ShopScene *scene, int active, MemberCallbackRecord callback) {
  if (active) {
    if (gShopEntryMode == 2)
      InitMenuButtonFromLayout(scene, &scene->pairSprites[0], target_021efff0);
    else
      InitMenuButtonFromLayout(scene, &scene->pairSprites[0], target_021f01cc);
    MemberCallbackRecord press = gShopSteps[SHOP_STEP_EXIT];
    press.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&scene->pairSprites[0].press = press;
  }
  SetWidgetListEnabled(scene, &scene->pairList, active, callback);
  for (int i = 0; i < 2; i++) {
    MenuSprite *sprite = &scene->pairSprites[i];
    SetControlVisibility(sprite, 1);
    SetAnimationActive(sprite, active);
  }
}
