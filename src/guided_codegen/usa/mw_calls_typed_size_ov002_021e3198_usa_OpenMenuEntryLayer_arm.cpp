/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterBooth ov002_021e3198_usa_OpenMenuEntryLayer
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define LoadTileResourceAt target_02008fac
#define gNoCallback target_020bfc00
#define StartMenuZoom target_021eb2c8
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetMenuActionButtons target_021e9c2c
#define ActivateButtonAndPlaySound target_02037bd4
#define ChangeView target_021e647c
#define RestartControlAnimation target_0200f274
#define gScreens target_020c94f4
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern int gShopBooth;
extern MemberCallbackRecord gNoCallback, gShopSteps[];
void QueueCanvasToVramDmaCopy(CanvasSurface *, int, int, int, int),
    LoadTileResourceAt(BgLayer *, int, BgLayer *), StartMenuZoom(ShopScene *, int, int, int),
    SetControlVisibility(SceneList *, int), SetAnimationActive(MenuSprite *, int),
    SetMenuActionButtons(ShopScene *, int, int, MemberCallbackRecord),
    ActivateButtonAndPlaySound(ShopScene *, int, int, int, int), ChangeView(ShopScene *, int, int),
    RestartControlAnimation(SceneList *, int);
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
  LoadTileResourceAt(layer, 0, &scene->boothTilemaps[gShopBooth]);
  LoadTileResourceAt(&gMainBg2, 0, layer);
  gScreens[SCREEN_MAIN].layers &= ~SCREEN_LAYER_BG2;
  gScreens[SCREEN_MAIN].layers |= SCREEN_LAYER_BG3;
  StartMenuZoom(scene, 4096, 2048, 1);
  SetControlVisibility(&scene->homeList, 0);
  SetAnimationActive(&scene->pairSprites[0], 0);
  SetMenuActionButtons(scene, 1, gShopBooth != 3 ? 2 : 3, gNoCallback);
  ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
  ChangeView(scene, 2, 0);
  RestartControlAnimation(&scene->base.control, 8);
  MemberCallbackRecord callback = gShopSteps[SHOP_STEP_CATEGORY_AND_LOAD];
  callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&scene->base.control.done = callback;
}
