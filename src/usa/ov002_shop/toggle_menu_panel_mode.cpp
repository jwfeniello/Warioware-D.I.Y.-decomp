#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"

extern "C" {
extern MemberCallbackRecord gShopSteps[];
void ShowButtonStateAndPlaySound(ShopScene *, int, int, int, int);
void ShowStatPanel(ShopScene *, int), HideCase(ShopCase *);
}

/* Press callback of the panel's page button: presses it (animation 3 when
 * on the second page, else 1) and flips SHOP_FLAG2_PANEL_PAGE; in the game
 * booth refreshes the stat panel, sets SHOP_FLAG_20 and clears
 * SHOP_FLAG_BADGE_SHOWN. Marks the panel toggled, restarts the panel list
 * with StartItemPanelWait (gShopSteps[SHOP_STEP_PANEL_AND_SET_POS]) as its done callback,
 * and resets the item panel. */
extern "C" void ToggleMenuPanelMode(ShopScene *scene, int button) {
  ShowButtonStateAndPlaySound(scene, button, 0, ((ShopFlag2Bits *)&scene->flags2)->panelPage ? 3 : 1,
                  0);
  ((ShopFlag2Bits *)&scene->flags2)->panelPage = !((ShopFlag2Bits *)&scene->flags2)->panelPage;
  if (gShopKind == 0) {
    ShowStatPanel(scene, 0);
    scene->flags |= SHOP_FLAG_20;
    scene->flags &= ~SHOP_FLAG_BADGE_SHOWN;
  }
  ((ShopFlag2Bits *)&scene->flags2)->panelToggled = 1;
  StartMotionDelay(&scene->panelList, 1);
  MemberCallbackRecord p = gShopSteps[SHOP_STEP_PANEL_AND_SET_POS];
  p.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&scene->panelList.done = p;
  HideCase(&scene->itemPanel);
}
