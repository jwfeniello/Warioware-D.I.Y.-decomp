/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshRankingTabs ov002_021e832c_usa_UpdateMenuEntryTabsAndPreview
#define SetEntryAnimation target_02011960
#define SetSelectedEntryPanelCallback target_021e5c04
#define SetAnimationActive target_0200ee2c
#define StartStatRowsDelay target_021e6574
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define SetMenuSecondaryActionButtons target_021e9fe4
#define ResetMenuPanelLayout target_0204263c
#define GetRankingEntry target_021eb42c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern MemberCallbackRecord gNoCallback;
extern int gShopShelfPage, gShopEntryTab, gShopSlot;
void SetEntryAnimation(MenuSprite *, int, int), target_021e471c(ShopScene *, SceneList *),
    SetMenuSecondaryActionButtons(ShopScene *, int, int, MemberCallbackRecord),
    ResetMenuPanelLayout(ShopCase *), StartStatRowsDelay(ShopScene *),
    SetSelectedEntryPanelCallback(ShopScene *, int), SetAnimationActive(MenuSprite *, int),
    SetControlVisibility(MenuSprite *, int);
ShopRankEntry *GetRankingEntry(ShopScene *, int, int, int);
}

/* Redraws the sales ranking's tabs and the entry under the cursor: the list
 * tabs (tabSprites[0]-[2]) and period tabs ([3]-[5]) are shown unselected
 * except gShopShelfPage's and gShopEntryTab's; func_ov002_021e471c runs on
 * the tab list; flags bits 2 and 3 are cleared and panelDelay set to 20.
 * When rank gShopSlot holds an entry its index becomes shownEntry, the item
 * panel is reset and opened (SetSelectedEntryPanelCallback(1) when flags
 * bit 7 is set, otherwise StartStatRowsDelay), and
 * secondaryActionButtons[3] and the cursor are shown; otherwise both are
 * hidden (and the panel closed when bit 7 is set). With `animate` the
 * secondary action buttons get set 5 first. secondaryActionButtons[3] is
 * locked and panelSprites[1] stopped in both cases. */
extern "C" void RefreshRankingTabs(ShopScene *scene, int animate) {
  for (int i = 0; i <= 2; i++)
    SetEntryAnimation(&scene->tabSprites[i], 0, 0);
  SetEntryAnimation(&scene->tabSprites[gShopShelfPage], 0, 1);
  for (int i = SHOP_RANKING_PERIOD_TABS; i <= 5; i++)
    SetEntryAnimation(&scene->tabSprites[i], 0, 0);
  SetEntryAnimation(&scene->tabSprites[gShopEntryTab + SHOP_RANKING_PERIOD_TABS], 0, 1);
  target_021e471c(scene, &scene->tabList);
  SHOP_FLAG_BITS(scene)->bit2 = 0;
  SHOP_FLAG_BITS(scene)->itemReady = 0;
  scene->panelDelay = 20;
  if (animate)
    SetMenuSecondaryActionButtons(scene, 1, 5, gNoCallback);
  ShopRankEntry *entry = GetRankingEntry(scene, gShopShelfPage, gShopEntryTab, gShopSlot);
  if (entry && entry->index != -1) {
    scene->shownEntry = entry->index;
    ResetMenuPanelLayout(&scene->itemPanel);
    if (!SHOP_FLAG_BITS(scene)->statsShown)
      StartStatRowsDelay(scene);
    else
      SetSelectedEntryPanelCallback(scene, 1);
    SetAnimationActive(&scene->secondaryActionButtons[3], 1);
    SetControlVisibility(&scene->entrySprites[SHOP_RANKING_CURSOR], 1);
  } else {
    if (SHOP_FLAG_BITS(scene)->statsShown)
      SetSelectedEntryPanelCallback(scene, 0);
    SetAnimationActive(&scene->secondaryActionButtons[3], 0);
    SetControlVisibility(&scene->entrySprites[SHOP_RANKING_CURSOR], 0);
  }
  scene->secondaryActionButtons[3].flags |= SCENE_CONTROL_LOCKED;
  SetAnimationActive(&scene->panelSprites[1], 0);
}
