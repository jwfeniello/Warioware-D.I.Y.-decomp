/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMenuEntryTab ov002_021e2114_usa_SelectMenuEntryTab
#define StartWidgetMotionDefault target_0200d75c
#define PlayEntrySoundEffect_021e66b0 target_021e66b0
#define MoveSpriteToObjectPos target_0200f144
#define SetEntryAnimation target_02011960
#define MoveControlToControl target_0200ef78
#define UpdateAnimationTimer target_0200d814
#define RefreshRankingTabs target_021e832c
#define DrawSalesRanking target_021e8550
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern MemberCallbackRecord gShopSteps[];
extern int gShopShelfPage, gShopSlot;
void PlayEntrySoundEffect_021e66b0(ShopScene *, MenuSprite *, int), MoveSpriteToObjectPos(MenuSprite *, MenuSprite *, int, int),
    SetEntryAnimation(MenuSprite *, int, int), MoveControlToControl(MenuSprite *, MenuSprite *),
    UpdateAnimationTimer(u8 *), StartWidgetMotionDefault(u8 *, int, int, int, int, int),
    RefreshRankingTabs(ShopScene *, int), DrawSalesRanking(ShopScene *);
}

/* Press callback of a tab sprite (tabSprites[3]-[5], ids 0-2): unless it is
 * the selected tab (kept in data_021a2c7c), selects it with the first
 * entry, moves the tab marker (tabSprites[6]) to it and shows the tab on
 * it, moves the cursor (entrySprites[20]) to the first entry, slides the
 * entry list in from 256 pixels right over 8 frames with step
 * SetScrollOffsetFromWidget (gShopSteps[SHOP_STEP_SCROLL_FROM_WIDGET]), and redraws the tabs and the
 * details. */
extern "C" void SelectMenuEntryTab(ShopScene *scene, MenuSprite *tab) {
  if (gShopShelfPage == tab->id)
    return;
  PlayEntrySoundEffect_021e66b0(scene, tab, 0);
  gShopShelfPage = tab->id;
  gShopSlot = 0;
  MoveSpriteToObjectPos(&scene->tabSprites[6], tab, 8, 4);
  SetEntryAnimation(&scene->tabSprites[6], 0, gShopShelfPage);
  MoveControlToControl(&scene->entrySprites[20], &scene->entrySprites[gShopSlot]);
  /* entryList + 0x24 (its motion), as one byte address: from &scene->entryList
   * it compiles differently. */
  u8 *motion = (u8 *)scene + 0x9088;
  *(short *)(motion + 20) = 0; /* the motion's x and y */
  *(short *)(motion + 22) = 0;
  UpdateAnimationTimer(motion);
  StartWidgetMotionDefault(motion, 0, -1, 256, 0, 4);
  StartWidgetMotionDefault(motion, 8, -1, 0, 0, 0);
  MemberCallbackRecord callback = gShopSteps[SHOP_STEP_SCROLL_FROM_WIDGET];
  callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&scene->entryList.step = callback;
  RefreshRankingTabs(scene, 0);
  DrawSalesRanking(scene);
}
