#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern int gShopBooth;
extern MemberCallbackRecord gNoCallback, gShopSteps[];
void QueueCanvasToVramDmaCopy(CanvasSurface *, int, int, int, int),
    CopyWholeTilemap(BgLayer *, int, BgLayer *), StartMenuZoom(ShopScene *, int, int, int),
    SetControlVisibility(SceneList *, int), SetMotionReverse(MenuSprite *, int),
    SetMenuActionButtons(ShopScene *, int, int, MemberCallbackRecord),
    ShowButtonStateAndPlaySound(ShopScene *, int, int, int, int), ChangeView(ShopScene *, int, int),
    StartMotionDelay(SceneList *, int);
}

/* Press callback that enters booth gShopBooth from the home view: sends
 * the booth's picture to VRAM targets 23 and 22 and its tilemap to main
 * BG3 and BG2, shows BG3 instead of BG2, starts the zoom from 0x1000 to
 * 0x800, hides the home list, stops pairSprites[0], sets the action
 * buttons (set 2, or 3 for booth 3), presses the button, shows the view-2
 * controls and runs the scene's control for 8 frames, then
 * SelectMenuCategoryAndLoad (gShopSteps[SHOP_STEP_CATEGORY_AND_LOAD]). */
extern "C" void EnterBooth(ShopScene *scene, int button) {
  BgLayer *layer = &gBgLayers[3];
  QueueCanvasToVramDmaCopy(&scene->boothImages[gShopBooth], 23, 0, 0, 16384);
  QueueCanvasToVramDmaCopy(&scene->boothImages[gShopBooth], 22, 0, 0, 16384);
  CopyWholeTilemap(layer, 0, &scene->boothTilemaps[gShopBooth]);
  CopyWholeTilemap(&gMainBg2, 0, layer);
  gScreens[SCREEN_MAIN].layers &= ~SCREEN_LAYER_BG2;
  gScreens[SCREEN_MAIN].layers |= SCREEN_LAYER_BG3;
  StartMenuZoom(scene, 4096, 2048, 1);
  SetControlVisibility(&scene->homeList, 0);
  SetMotionReverse(&scene->pairSprites[0], 0);
  SetMenuActionButtons(scene, 1, gShopBooth != 3 ? 2 : 3, gNoCallback);
  ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
  ChangeView(scene, 2, 0);
  StartMotionDelay(&scene->base.control, 8);
  MemberCallbackRecord callback = gShopSteps[SHOP_STEP_CATEGORY_AND_LOAD];
  callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&scene->base.control.done = callback;
}
