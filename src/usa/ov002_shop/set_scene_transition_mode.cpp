#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/ov002_shop.h"

extern "C" {
extern MemberCallbackRecord gNoCallback;
extern u8 gTutorialScript[];
void HideShopControls(ShopScene *),
    SetMenuActionButtons(ShopScene *, int, int, MemberCallbackRecord);
}

/* Sets up view 6, the second board of booth 3 (ShopFrame.NSCR on the
 * board background; SelectMenuCategoryAndRefresh, InitRecordMenuScene):
 * action buttons set 6, the action list refreshed, "New information!"
 * (SHOP_MSG_NEW_INFO) in the message window once the tutorial script is
 * done, and gShopShelfPage set to `next` (the callers pass gShopShelfPage
 * or 0). What the board shows is not known yet. */
extern "C" void SetSceneTransitionMode(ShopScene *scene, int next) {
  HideShopControls(scene);
  SetMenuActionButtons(scene, 1, 6, gNoCallback);
  FinishListAnimations(scene, &scene->actionList);
  if (IsTutorialScriptDone(gTutorialScript))
    SetMessageWindowText(scene->base.messageWindow, GetMessageString(gMessageBank, SHOP_MSG_NEW_INFO));
  gShopShelfPage = next;
}
