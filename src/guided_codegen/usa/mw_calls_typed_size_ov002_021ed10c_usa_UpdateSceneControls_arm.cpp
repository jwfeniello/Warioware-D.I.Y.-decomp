/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartNameKeyboard ov002_021ed10c_usa_UpdateSceneControls
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"
extern "C" {
extern MemberCallbackRecord gShopSteps[];
void ShowControlWithParams(SceneFade *, int, int, int, int);
}

/* Starts the name keyboard: fades the screen out over 16 frames
 * (on the main screen: fade.engines = 0x10, the engines it covers) with
 * InitializeSceneNameEditor_021ecce8
 * (gShopSteps[117]) as the fade's done callback, and sets flags2 bit 2
 * (the name keyboard is open; ShowMenuScreenAndReleaseWidgets clears it). */
extern "C" void StartNameKeyboard(ShopScene *scene) {
  scene->fade.engines = 16;
  ShowControlWithParams(&scene->fade, 2, 16, 8, 1);
  {
    MemberCallbackRecord callback = gShopSteps[SHOP_STEP_OPEN_NAME_KEYBOARD];
    callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&scene->fade.done = callback;
  }
  scene->flags2 = (scene->flags2 | SHOP_FLAG2_NAME_KEYBOARD);
}
