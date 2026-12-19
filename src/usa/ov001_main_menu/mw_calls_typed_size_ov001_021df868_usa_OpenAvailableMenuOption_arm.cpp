/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenMainMenuBuilding ov001_021df868_usa_OpenAvailableMenuOption
#define gSound target_020ca010
#define gNoCallback target_020bfc00
#define ResetMenuSoundState target_02005f8c
#define ShowButtonStateAndPlaySound target_02037bd4
#define StartDisplayFade target_02012198
#define PlayMotionWithCallback target_0200ee5c
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/main_menu.h"
typedef unsigned char u8;
extern "C" {
extern int gMainMenuSelection, gMainMenuOpenFlag[];
extern u8 gBuildingOpen[], gSound[];
extern SceneCallback gMainMenuCallbacks[], gNoCallback;
void ResetMenuSoundState(u8 *, int), ShowButtonStateAndPlaySound(MainMenu *, SceneSprite *, int, int, int),
    StartDisplayFade(SceneFade *, int, int, int, int),
    PlayMotionWithCallback(SceneSprite *, int, SceneCallback);
}

/* The open button (MAIN_MENU_CALLBACK_OPEN): if the selected building is
 * open (its byte of SaveRecord.progressFlags is set), presses the button,
 * resets the menu sound (0x10), fades out while the sub screen zooms in
 * (MAIN_MENU_CALLBACK_ZOOM as the fade's step), then enters the building
 * (MAIN_MENU_CALLBACK_ENTER_OPTION). The sub screen shows BG0, BG2, BG3
 * and OBJ meanwhile. */
extern "C" void OpenMainMenuBuilding(MainMenu *menu, SceneSprite *button) {
  if (!gBuildingOpen[gMainMenuOpenFlag[gMainMenuSelection]])
    return;
  ResetMenuSoundState(gSound, 16);
  ShowButtonStateAndPlaySound(menu, button, 0, 1, 0);
  StartDisplayFade(&menu->fade, SCENE_FADE_OUT, 16, 1, 1);
  {
    SceneCallback action = gMainMenuCallbacks[MAIN_MENU_CALLBACK_ZOOM];
    action.adjust -= SCENE_CALLBACK_ADJUST;
    menu->fade.step = action;
  }
  {
    SceneCallback action = gMainMenuCallbacks[MAIN_MENU_CALLBACK_ENTER_OPTION];
    action.adjust -= SCENE_CALLBACK_ADJUST;
    menu->fade.done = action;
  }
  gScreens[SCREEN_SUB].layers = SCREEN_LAYER_BG0 | SCREEN_LAYER_BG2 | SCREEN_LAYER_BG3 | SCREEN_LAYER_OBJ;
  PlayMotionWithCallback(menu->sign, 0, gNoCallback);
  menu->zoomStep = 0;
}
