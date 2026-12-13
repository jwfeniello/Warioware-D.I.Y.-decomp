/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReturnToHomeView ov002_021e3400_usa_SetUpMenuSelectionScreen
#define gNoCallback target_020bfc00
#define LoadViewBackgrounds target_021e69a8
#define StartMenuZoom target_021eb2c8
#define SetWidgetListVisibility target_020116a4
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetExitButtonEnabled target_021e9b38
#define ActivateButtonAndPlaySound target_02037bd4
#define SetMenuEntryAnimationState target_021eb1ec
#define ChangeView target_021e647c
#define RestartControlAnimation target_0200f274
#define gScreens target_020c94f4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern MemberCallbackRecord gNoCallback, gShopSteps[];
void LoadViewBackgrounds(ShopScene *, int, int, int), StartMenuZoom(ShopScene *, int, int, int),
    SetWidgetListVisibility(SceneList *, int), SetControlVisibility(SceneList *, int),
    SetAnimationActive(MenuSprite *, int),
    SetExitButtonEnabled(ShopScene *, int, MemberCallbackRecord),
    ActivateButtonAndPlaySound(ShopScene *, int, int, int, int),
    SetMenuEntryAnimationState(ShopScene *, int, int), ChangeView(ShopScene *, int, int),
    RestartControlAnimation(SceneList *, int);
}

/* Press callback of a booth's back button (steps 43 and 127): goes back to
 * the open home view. Loads its main-screen backgrounds, turns on main BG0,
 * zooms the main screen out (to 0.5 from 1.0), hides the booth's option
 * lists and stops actionButtons[1], presses the button, fades out into
 * SHOP_VIEW_HOME_OPEN, and restarts the scene control's animation 8 with
 * SelectFourOptionMenuEntryVisual (SHOP_STEP_HOME_OPTIONS) as its done
 * callback. */
extern "C" void ReturnToHomeView(ShopScene *scene, int button) {
  LoadViewBackgrounds(scene, SHOP_VIEW_HOME_OPEN, 0, 1);
  gScreens[SCREEN_MAIN].layers |= SCREEN_LAYER_BG0;
  StartMenuZoom(scene, SHOP_ZOOM_1X / 2, SHOP_ZOOM_1X, 1);
  SetWidgetListVisibility(&scene->categoryList, 0);
  SetControlVisibility(&scene->optionList, 0);
  SetAnimationActive(&scene->actionButtons[1], 0);
  SetExitButtonEnabled(scene, 1, gNoCallback);
  ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
  SetMenuEntryAnimationState(scene, 0, 0);
  ChangeView(scene, SHOP_VIEW_HOME_OPEN, 0);
  RestartControlAnimation(&scene->base.control, 8);
  MemberCallbackRecord p = gShopSteps[SHOP_STEP_HOME_OPTIONS];
  p.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&scene->base.control.done = p;
}
