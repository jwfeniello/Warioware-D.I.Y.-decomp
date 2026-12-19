/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadRankedItem ov002_021e49c0_usa_ActivateSelectedMenuEntry
#define StartCreationLoad target_0202bff0
#define gSaveManager target_021a2d24
#define SetSelectedEntryPanelCallback target_021e5c04
#define gNoCallback target_020bfc00
#define gSaveWorkBuffer target_021a5d24
#define GetRankingEntry target_021eb42c
#define StartMotionDelay target_0200f274
#define SetMotionReverse target_0200ee2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

/* The group of a ranked entry as StartCreationLoad takes it: 0 the player's
 * own items, 1 the built-in ones. */
enum EntryGroup { ENTRY_GROUP_OWN, ENTRY_GROUP_BUILTIN };
/* A callback copied as two words. */
struct Point {
  int v[2];
};
extern "C" {
extern Point gNoCallback, gShopSteps[];
extern int gShopShelfPage, gShopEntryTab, gShopSlot, gShopKind;
/* data_021a5d24 = gSaveManager + 0x3000: SaveManager.workBuffers[0]. */
extern u8 gSaveManager[], gSaveWorkBuffer[];
ShopRankEntry *GetRankingEntry(ShopScene *, int, int, int);
int StartCreationLoad(u8 *, u8 *, int, int, int);
void StartMotionDelay(SceneList *, int), SetSelectedEntryPanelCallback(ShopScene *, int),
    SetMotionReverse(MenuSprite *, int), SetControlVisibility(MenuSprite *, int);
}

/* The save group a ranked item is loaded from: the player's shelves for
 * group 0, else the built-in items. */
static inline int getEntryGroup(int group) {
  return (int)(group == 0 ? ENTRY_GROUP_OWN : ENTRY_GROUP_BUILTIN);
}

/* Opens the ranked item at (gShopShelfPage, gShopEntryTab, gShopSlot)
 * (called by LoadItemUnderRankingCursor, step 78, with the control that runs the
 * step): stops the control's step, clears SHOP_FLAG2_PANEL_TOGGLED, sets
 * SHOP_FLAG_10, and when the entry exists starts loading it into work
 * buffer 0. If the load starts, the control polls it with
 * RefreshMenuRecordAvailability (SHOP_STEP_ITEM_AVAILABILITY) and list6954
 * restarts its animation 1, then StartItemPanelWait. Otherwise
 * SetSelectedEntryPanelCallback(scene, 0) runs when the stats are shown,
 * secondaryActionButtons[3] stops and the cursor (entrySprites[20]) is
 * hidden. */
extern "C" void LoadRankedItem(ShopScene *scene, ShopControl *control) {
  if (!control)
    return;
  *(Point *)&control->step = gNoCallback;
  scene->flags2 &= ~SHOP_FLAG2_PANEL_TOGGLED;
  scene->flags |= SHOP_FLAG_10;
  ShopRankEntry *entry = GetRankingEntry(scene, gShopShelfPage, gShopEntryTab, gShopSlot);
  if (!entry || entry->index == -1)
    return;
  if (StartCreationLoad(gSaveManager, gSaveWorkBuffer, gShopKind, getEntryGroup(entry->group),
                      entry->index)) {
    {
      Point p = gShopSteps[SHOP_STEP_ITEM_AVAILABILITY];
      p.v[1] -= SCENE_CALLBACK_ADJUST;
      *(Point *)&control->step = p;
    }
    StartMotionDelay(&scene->list6954, 1);
    {
      Point p = gShopSteps[SHOP_STEP_PANEL_AND_SET_POS_C];
      p.v[1] -= SCENE_CALLBACK_ADJUST;
      *(Point *)&scene->list6954.done = p;
    }
  } else {
    if (((ShopFlagBits *)&scene->flags)->statsShown)
      SetSelectedEntryPanelCallback(scene, 0);
    SetMotionReverse(&scene->secondaryActionButtons[3], 0);
    SetControlVisibility(&scene->entrySprites[20], 0);
  }
}
