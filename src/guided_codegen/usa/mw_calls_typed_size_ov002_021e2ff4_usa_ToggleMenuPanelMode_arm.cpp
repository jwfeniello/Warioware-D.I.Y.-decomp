/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleMenuPanelMode ov002_021e2ff4_usa_ToggleMenuPanelMode
#define ActivateButtonAndPlaySound target_02037bd4
#define ShowStatPanel target_021eae70
#define RestartControlAnimation target_0200f274
#define ResetMenuPanelLayout target_0204263c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern int gShopKind;
extern MemberCallbackRecord gShopSteps[];
void ActivateButtonAndPlaySound(ShopScene *, int, int, int, int);
void ShowStatPanel(ShopScene *, int), RestartControlAnimation(SceneList *, int),
    ResetMenuPanelLayout(ShopCase *);
}

/* Press callback of the panel's page button: presses it (animation 3 when
 * on the second page, else 1) and flips SHOP_FLAG2_PANEL_PAGE; in the game
 * booth refreshes the stat panel, sets SHOP_FLAG_20 and clears
 * SHOP_FLAG_BADGE_SHOWN. Marks the panel toggled, restarts the panel list
 * with RefreshMenuPanelAndSetPos (gShopSteps[SHOP_STEP_PANEL_AND_SET_POS]) as its done callback,
 * and resets the item panel. */
extern "C" void ToggleMenuPanelMode(ShopScene *scene, int button) {
  ActivateButtonAndPlaySound(scene, button, 0, ((ShopFlag2Bits *)&scene->flags2)->panelPage ? 3 : 1,
                  0);
  ((ShopFlag2Bits *)&scene->flags2)->panelPage = !((ShopFlag2Bits *)&scene->flags2)->panelPage;
  if (gShopKind == 0) {
    ShowStatPanel(scene, 0);
    scene->flags |= SHOP_FLAG_20;
    scene->flags &= ~SHOP_FLAG_BADGE_SHOWN;
  }
  ((ShopFlag2Bits *)&scene->flags2)->panelToggled = 1;
  RestartControlAnimation(&scene->panelList, 1);
  MemberCallbackRecord p = gShopSteps[SHOP_STEP_PANEL_AND_SET_POS];
  p.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&scene->panelList.done = p;
  ResetMenuPanelLayout(&scene->itemPanel);
}
