#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"

extern "C" {
extern MemberCallbackRecord gNoCallback;
void SizePromptToText(ShopScene *, BgLayer *, int, int, int, int, int, int),
    ShowPromptSingleA(ShopScene *, MemberCallbackRecord, MemberCallbackRecord);
}

/* Done callback of the page widget after AnimateMenuTileExit (step 138):
 * unlocks the scene control, clears the widget's callbackA4 and done,
 * shows stageTiles[22] on the selected stage's tile and opens a window
 * without buttons saying "You can now change the Shuffle stage theme for
 * D.I.Y. 1 through 5!". */
extern "C" void AnnounceStageThemes(ShopScene *scene, SceneWidget *widget) {
  scene->base.control.flags &= ~SCENE_CONTROL_LOCKED;
  *(MemberCallbackRecord *)&widget->callbackA4 = gNoCallback;
  *(MemberCallbackRecord *)&widget->done = gNoCallback;
  SetControlVisibility(&scene->stageTiles[22], 1);
  PlaceDisplayObjectAt(&scene->stageTiles[22], &scene->stageTiles[gShopSlot]);
  SizePromptToText(scene, &scene->windowTilemap,
                   GetMessageString(gMessageBank, SHOP_MSG_THEMES_UNLOCKED), 0x300, 1,
                   MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND, 20);
  ShowPromptSingleA(scene, gNoCallback, gNoCallback);
}
