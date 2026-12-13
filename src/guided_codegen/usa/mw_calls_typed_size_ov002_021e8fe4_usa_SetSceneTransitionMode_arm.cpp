/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneTransitionMode ov002_021e8fe4_usa_SetSceneTransitionMode
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define SetMenuPanelControlsVisibility target_021e751c
#define SetMenuActionButtons target_021e9c2c
#define FinishListAnimations target_021ea6d4
#define SetMessageWindowText target_02043ae4
#define IsTutorialScriptDone target_02034e88
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern MemberCallbackRecord gNoCallback;
extern u8 gTutorialScript[], gMessageBank[];
extern int gShopShelfPage;
void SetMenuPanelControlsVisibility(ShopScene *),
    SetMenuActionButtons(ShopScene *, int, int, MemberCallbackRecord),
    FinishListAnimations(ShopScene *, SceneList *), SetMessageWindowText(u8 *, int);
int IsTutorialScriptDone(u8 *), GetMessageString(u8 *, int);
}

/* Sets up view 6, the second board of booth 3 (ShopFrame.NSCR on the
 * board background; SelectMenuCategoryAndRefresh, InitRecordMenuScene):
 * action buttons set 6, the action list refreshed, "New information!"
 * (SHOP_MSG_NEW_INFO) in the message window once the tutorial script is
 * done, and gShopShelfPage set to `next` (the callers pass gShopShelfPage
 * or 0). What the board shows is not known yet. */
extern "C" void SetSceneTransitionMode(ShopScene *scene, int next) {
  SetMenuPanelControlsVisibility(scene);
  SetMenuActionButtons(scene, 1, 6, gNoCallback);
  FinishListAnimations(scene, &scene->actionList);
  if (IsTutorialScriptDone(gTutorialScript))
    SetMessageWindowText(scene->base.messageWindow, GetMessageString(gMessageBank, SHOP_MSG_NEW_INFO));
  gShopShelfPage = next;
}
