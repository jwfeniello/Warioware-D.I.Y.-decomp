/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpShelfView ov002_021e97e8_usa_ConfigureRecordMenuActions
#define SetAnimationActive target_0200ee2c
#define SetSelectedEntryPanelCallback target_021e5c04
#define gNoCallback target_020bfc00
#define gSaveWorkBuffer target_021a5d24
#define SetControlVisibility target_0200ea20
#define StartStatRowsDelay target_021e6574
#define IsValidArchiveHeader target_0202da58
#define SetMenuEntryAnimationState target_021eb1ec
#define SetMenuPanelControlsVisibility target_021e751c
#define SetWidgetListVisibility target_020116a4
#define SetCaseKind target_020422a8
#define ActivateButtonAndPlaySound target_02037bd4
#define ShowSelectedMenuMessage target_021e2c58
#define SetMenuSecondaryActionButtons target_021e9fe4
#define SetMenuActionButtons target_021e9c2c
#define RefreshRecordMenuActions target_021e2e2c
#define SeekControlAnimationToEnd target_0200e360
#define FinishListAnimations target_021ea6d4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern MemberCallbackRecord gNoCallback;
/* data_021a5d24: gSaveManager + 0x3000, work buffer 0 (wwdiy/save.h), where
 * the chosen creation is loaded. */
extern u8 gSaveWorkBuffer[];
extern int gShopKind, gShopOption, gShopEntryMode;
int IsValidArchiveHeader(u8 *);
void SetMenuEntryAnimationState(ShopScene *, int, int), SetMenuPanelControlsVisibility(ShopScene *),
    SetControlVisibility(void *, int), SetWidgetListVisibility(SceneList *, int),
    SetCaseKind(ShopCase *, int), ActivateButtonAndPlaySound(ShopScene *, MenuSprite *, int, int, int),
    ShowSelectedMenuMessage(ShopScene *, int),
    SetMenuSecondaryActionButtons(ShopScene *, int, int, MemberCallbackRecord),
    SetMenuActionButtons(ShopScene *, int, int, MemberCallbackRecord),
    RefreshRecordMenuActions(ShopScene *, Shelf *), SetAnimationActive(MenuSprite *, int),
    SeekControlAnimationToEnd(MenuSprite *), StartStatRowsDelay(ShopScene *),
    SetSelectedEntryPanelCallback(ShopScene *, int), FinishListAnimations(ShopScene *, SceneList *);
}

/* Sets up the shelf view (view 4). With `reset`: shows the panel list and
 * the shelf, unlocks the shelf, lays out the item panel for gShopKind,
 * presses panelSprites[0] (gShopOption, gShopKind) and shows the shelf's
 * message. With `setup`: the secondary action buttons (set 4) in entry mode
 * 0, otherwise the action buttons (set 4) and the shelf's actions; stops
 * panelSprites[1]. When work buffer 0 holds a valid creation the item
 * panel is opened (SetSelectedEntryPanelCallback(1) when flags bit 7 is
 * set, otherwise StartStatRowsDelay); otherwise it is closed and
 * the secondary action buttons 1-3 (and in entry mode 2 actionButtons[1])
 * stopped. Those buttons are locked in both cases. With `setup` the action
 * list of the entry mode is refreshed last. */
extern "C" void SetUpShelfView(ShopScene *scene, int reset, int setup) {
  if (reset) {
    SetMenuEntryAnimationState(scene, 1, 1);
    SetMenuPanelControlsVisibility(scene);
    SetControlVisibility(&scene->panelList, 1);
    SetWidgetListVisibility(&scene->panelList, 1);
    SetControlVisibility(&scene->shelf, 1);
    scene->shelf.list.flags &= ~SCENE_CONTROL_LOCKED;
    SetCaseKind(&scene->itemPanel, gShopKind);
    ActivateButtonAndPlaySound(scene, &scene->panelSprites[0], gShopOption, gShopKind, 0);
    ShowSelectedMenuMessage(scene, 0);
  }
  if (setup) {
    if (!gShopEntryMode)
      SetMenuSecondaryActionButtons(scene, 1, 4, gNoCallback);
    else {
      SetMenuActionButtons(scene, 1, 4, gNoCallback);
      RefreshRecordMenuActions(scene, &scene->shelf);
    }
    SetAnimationActive(&scene->panelSprites[1], 0);
    SeekControlAnimationToEnd(&scene->panelSprites[1]);
  }
  if ((int)gSaveWorkBuffer && IsValidArchiveHeader(gSaveWorkBuffer)) {
    if (!SHOP_FLAG_BITS(scene)->statsShown)
      StartStatRowsDelay(scene);
    else
      SetSelectedEntryPanelCallback(scene, 1);
  } else {
    SetSelectedEntryPanelCallback(scene, 0);
    SetAnimationActive(&scene->secondaryActionButtons[1], 0);
    SetAnimationActive(&scene->secondaryActionButtons[2], 0);
    SetAnimationActive(&scene->secondaryActionButtons[3], 0);
    if (gShopEntryMode == 2)
      SetAnimationActive(&scene->actionButtons[1], 0);
  }
  scene->secondaryActionButtons[1].flags |= SCENE_CONTROL_LOCKED;
  scene->secondaryActionButtons[2].flags |= SCENE_CONTROL_LOCKED;
  scene->secondaryActionButtons[3].flags |= SCENE_CONTROL_LOCKED;
  if (gShopEntryMode == 2)
    scene->actionButtons[1].flags |= SCENE_CONTROL_LOCKED;
  SetAnimationActive(&scene->panelSprites[1], 0);
  if (setup)
    FinishListAnimations(scene, gShopEntryMode == 0 ? &scene->secondaryActionList : &scene->actionList);
}
