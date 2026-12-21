#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern int gShopOption, gShopBooth, gShopSlot, gShopShelfPage;
/* data_021a2b68: set by the screens that enter the shop (see gShopEntryMode);
 * data_0219f010 + 0xD3 is a flag of main that StartClosingFade clears. */
extern u8 target_021a2b68, target_0219f010[];
extern MemberCallbackRecord gShopSteps[];
void LoadRackTilemap(ShopScene *, int), SetEntryAnimation(MenuSprite *, int, int),
    SetControlVisibility(SceneList *, int), StartSlotWidgetSlide(ShopScene *, int),
    SetUpShopShelf(ShopScene *, int, int, int), ChangeView(ShopScene *, int, int),
    StartMenuZoom(ShopScene *, int, int, int),
    StartClosingFade(ShopScene *, MemberCallbackRecord, int),
    ShowButtonStateAndPlaySound(ShopScene *, int, int, int, int);
}

/* Press callback of a booth's chosen option (step 20); the main screen
 * zooms in (to 2.0) in each case:
 * - options 0 and 1: loads the option's rack tilemap, sets SHOP_FLAG_04,
 *   clears SHOP_FLAG2_PANEL_PAGE, starts the shelf at page 0, slot 0, and
 *   fades out into SHOP_VIEW_SHELF;
 * - option 2 of the game booth: fades out into view 7 (the stages) with
 *   the slot widget placed at (0, -192);
 * - option 2 of the record booth: starts the closing transition into
 *   HandleMenuBadgeSelection, which opens the record room (ov007).
 * Main BG2 is turned off first; the button is pressed last. */
extern "C" void OpenBoothOption(ShopScene *scene, int button) {
  gScreens[SCREEN_MAIN].layers &= ~SCREEN_LAYER_BG2;
  if (gShopOption != 2) {
    LoadRackTilemap(scene, gShopOption);
    scene->flags |= SHOP_FLAG_04;
    scene->flags2 &= ~SHOP_FLAG2_PANEL_PAGE;
    gShopSlot = 0;
    gShopShelfPage = 0;
    SetEntryAnimation(&scene->panelSprites[1], 0, 0);
    SetControlVisibility(&scene->categoryList, 0);
    StartSlotWidgetSlide(scene, 0);
    SetUpShopShelf(scene, 1, 0, 0);
    ChangeView(scene, SHOP_VIEW_SHELF, 0);
    StartMenuZoom(scene, SHOP_ZOOM_2X, SHOP_ZOOM_1X, 2);
    if (target_021a2b68)
      target_0219f010[0xD3] = 1;
  } else if (gShopBooth == 0) {
    SetControlVisibility(&scene->categoryList, 0);
    StartSlotWidgetSlide(scene, 0);
    ChangeView(scene, 7, 0);
    StartMenuZoom(scene, SHOP_ZOOM_2X, SHOP_ZOOM_1X, 2);
    scene->slotWidget.x = 0;
    scene->slotWidget.y = -192;
  } else if (gShopBooth == 1) {
    SetControlVisibility(&scene->categoryList, 0);
    StartMenuZoom(scene, SHOP_ZOOM_2X, SHOP_ZOOM_1X, 2);
    MemberCallbackRecord p = gShopSteps[SHOP_STEP_PLAY_STAGE_B];
    p.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    StartClosingFade(scene, p, 8);
  }
  ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
}
