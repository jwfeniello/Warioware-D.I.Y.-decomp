/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollMainMenuPicture ov001_021dfa00_usa_record_copies
#define gNoCallback target_020bfc00
#define QueueCanvasToVram target_01ff87cc
#define LoadTileResourceAt target_02008fac
#define PlayMotionWithCallback target_0200ee5c
#define gScreens target_020c94f4
#define gSubBg1 target_021a0b34
/* NAMES END */
#include "wwdiy/main_menu.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern SceneCallback gNoCallback;
extern SceneCallback gMainMenuCallbacks[];
extern s32 gMainMenuSelection;
void QueueCanvasToVram();
void LoadTileResourceAt();
void PlayMotionWithCallback();

/* The sub screen's BG1 x scroll, which the picture scroll advances. */
#define PICTURE_SCROLL (gScreens[SCREEN_SUB].bgScroll[1][0])

/* The picture scroll, run as the touched button's step
 * (MAIN_MENU_CALLBACK_SCROLL_PICTURE): scrolls sub BG1 by pictureSpeed a
 * frame. Halfway (MAIN_MENU_PICTURE_SWAP) it loads the building's picture
 * and tilemap into sub BG1 (the selection, or while a selection is pending
 * the one before it) and goes back to the normal speed. At the end
 * (MAIN_MENU_PICTURE_END) it stops, or with a selection pending starts
 * over for it and slides the sign in again (MAIN_MENU_CALLBACK_SHOW_SIGN_AGAIN
 * when the sign's animation ends). */
void ScrollMainMenuPicture(MainMenu *menu, SceneSprite *button) {
  SceneCallback callback;

  s32 option;

  PICTURE_SCROLL += menu->pictureSpeed;
  menu->pictureFrames += 1;
  if ((menu->pictureLoaded == 0) && ((s32)PICTURE_SCROLL >= MAIN_MENU_PICTURE_SWAP)) {
    if (menu->pendingSelection == MAIN_MENU_NO_SELECTION) {
      option = gMainMenuSelection;
    } else {
      option = (s32)menu->previousSelection;
    }
    QueueCanvasToVram(&menu->pictures[option], GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1, 0);
    LoadTileResourceAt(&gSubBg1, 0, &menu->pictureTilemaps[option]);
    menu->pictureLoaded = 1;
    menu->pictureSpeed = MAIN_MENU_PICTURE_SPEED;
  }
  if ((s32)PICTURE_SCROLL >= MAIN_MENU_PICTURE_END) {
    if (menu->pendingSelection == MAIN_MENU_NO_SELECTION) {
      PICTURE_SCROLL = 0;
      MAIN_MENU_SPRITE_STEP(button) = gNoCallback;
      menu->pictureLoaded = 0;
      return;
    }
    menu->pictureLoaded = 0;
    menu->pictureFrames = 0;
    PICTURE_SCROLL = 0;
    menu->pendingSelection = MAIN_MENU_NO_SELECTION;
    callback = gMainMenuCallbacks[MAIN_MENU_CALLBACK_SHOW_SIGN_AGAIN];
    callback.words[1] -= SCENE_CALLBACK_ADJUST;
    PlayMotionWithCallback(menu->sign, 0, callback);
  }
}
