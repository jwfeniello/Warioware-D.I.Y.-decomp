/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnnounceStageThemes ov002_021e5884_usa_OpenSelectedEntryPrompt
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define SizePromptToText target_020388fc
#define ShowPromptSingleA target_02038514
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern MemberCallbackRecord gNoCallback;
extern int gShopSlot;
extern u8 gMessageBank[];
void SetControlVisibility(MenuSprite *, int), MoveControlToControl(MenuSprite *, MenuSprite *),
    SizePromptToText(ShopScene *, BgLayer *, int, int, int, int, int, int),
    ShowPromptSingleA(ShopScene *, MemberCallbackRecord, MemberCallbackRecord);
int GetMessageString(u8 *, int);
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
  MoveControlToControl(&scene->stageTiles[22], &scene->stageTiles[gShopSlot]);
  SizePromptToText(scene, &scene->windowTilemap,
                   GetMessageString(gMessageBank, SHOP_MSG_THEMES_UNLOCKED), 0x300, 1,
                   MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND, 20);
  ShowPromptSingleA(scene, gNoCallback, gNoCallback);
}
