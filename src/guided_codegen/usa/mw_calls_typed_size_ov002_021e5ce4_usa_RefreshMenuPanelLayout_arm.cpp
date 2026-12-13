/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshMenuPanelLayout ov002_021e5ce4_usa_RefreshMenuPanelLayout
#define SlideCaseIn target_02042694
#define gSaveManager target_021a2d24
#define RefreshMenuPanelEntries target_021e73a0
#define DrawMenuEntryBarChart target_02041490
#define LayoutMenuPanelByMode target_02041bbc
#define ShowStatPanel target_021eae70
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern MemberCallbackRecord gShopSteps[];
extern int gShopView;
extern u8 gSaveManager[];
void RefreshMenuPanelEntries(ShopScene *),
    DrawMenuEntryBarChart(ShopCase *, u8 *, void *, int), LayoutMenuPanelByMode(ShopCase *, int),
    SlideCaseIn(ShopCase *), ShowStatPanel(ShopScene *, int);
}

/* Lays the item panel out for its page (RefreshMenuPanelAndSetPos): clears
 * the sub screen's word 0x114, refreshes the panel's entries unless it was
 * just toggled, draws the bar chart of the item (work buffer 0; on the
 * shelf with the shelf's save) when SHOP_FLAG_10 is set and the second
 * page is shown, then lays the panel out by page and starts its
 * SlideCaseIn with ResetMenuSceneState
 * (SHOP_STEP_RESET_SCENE_STATE) as its callback. itemSprites[36] and [37]
 * move to y 0 or 192 by page; the stat rows are shown unless they are
 * already; SHOP_FLAG_20 and SHOP_FLAG_BADGE_SHOWN are cleared. */
extern "C" void RefreshMenuPanelLayout(ShopScene *scene) {
  SHOP_SCREEN_WORD(0x23C) = 0;
  if (!((ShopFlag2Bits *)&scene->flags2)->panelToggled)
    RefreshMenuPanelEntries(scene);
  if (((ShopFlagBits *)&scene->flags)->bit4 && ((ShopFlag2Bits *)&scene->flags2)->panelPage) {
    DrawMenuEntryBarChart(&scene->itemPanel, gSaveManager + 0x3000,
                          gShopView == SHOP_VIEW_SHELF ? (void *)scene->shelf.record : 0,
                          scene->shownEntry);
    ((ShopFlagBits *)&scene->flags)->bit4 = 0;
  }
  LayoutMenuPanelByMode(&scene->itemPanel, ((ShopFlag2Bits *)&scene->flags2)->panelPage);
  SlideCaseIn(&scene->itemPanel);
  MemberCallbackRecord p = gShopSteps[SHOP_STEP_RESET_SCENE_STATE];
  p.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&scene->itemPanel.callback = p;
  scene->itemSprites[36].motionY = 192 * ((ShopFlag2Bits *)&scene->flags2)->panelPage;
  scene->itemSprites[37].motionY = 192 * ((ShopFlag2Bits *)&scene->flags2)->panelPage;
  if (!((ShopFlagBits *)&scene->flags)->statsShown)
    ShowStatPanel(scene, 1);
  ((ShopFlagBits *)&scene->flags)->bit5 = 0;
  ((ShopFlagBits *)&scene->flags)->badgeShown = 0;
}
