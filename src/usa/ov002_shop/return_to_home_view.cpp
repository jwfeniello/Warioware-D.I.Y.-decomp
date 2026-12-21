#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern MemberCallbackRecord gNoCallback, gShopSteps[];
void LoadViewBackgrounds(ShopScene *, int, int, int), StartMenuZoom(ShopScene *, int, int, int),
    SetWidgetListVisibility(SceneList *, int), SetControlVisibility(SceneList *, int),
    SetMotionReverse(MenuSprite *, int),
    SetExitButtonEnabled(ShopScene *, int, MemberCallbackRecord),
    ShowButtonStateAndPlaySound(ShopScene *, int, int, int, int),
    ShowBoothSigns(ShopScene *, int, int), ChangeView(ShopScene *, int, int),
    StartMotionDelay(SceneList *, int);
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
  SetMotionReverse(&scene->actionButtons[1], 0);
  SetExitButtonEnabled(scene, 1, gNoCallback);
  ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
  ShowBoothSigns(scene, 0, 0);
  ChangeView(scene, SHOP_VIEW_HOME_OPEN, 0);
  StartMotionDelay(&scene->base.control, 8);
  MemberCallbackRecord p = gShopSteps[SHOP_STEP_HOME_OPTIONS];
  p.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&scene->base.control.done = p;
}
