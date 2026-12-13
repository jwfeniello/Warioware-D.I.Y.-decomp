/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMainMenuBuilding ov001_021df634_usa_SwitchMenuOption
#define SetEntryAnimation target_02011960
#define LoadTwoResources target_0200136c
#define ActivateButtonAndPlaySound target_02037bd4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define LoadCharacterGraphicsFile target_020088e0
#define LoadScreenTilemap target_02009380
#define LoadPaletteFileToBuffer target_02007a6c
#define PlayMotionWithCallback target_0200ee5c
#define GetSpriteShapeSizeIndex target_02007eb0
#define gScreens target_020c94f4
#define gPalettes target_021a0a6c
/* NAMES END */
#include "wwdiy/main_menu.h"
typedef unsigned char u8;
extern "C" {
extern int gMainMenuSelection;
/* data_ov001_021e0f54: the files LoadTwoResources loads (Menu/MainMenu);
 * 021e0650, 021e0664 and 021e0678: per option, the zoomed picture's
 * characters, tilemap and palette for the sub screen's affine BGs. */
extern u8 target_021e0f54[], *target_021e0650[], *target_021e0664[], *target_021e0678[];
extern SceneCallback gMainMenuCallbacks[];
void ActivateButtonAndPlaySound(MainMenu *, SceneSprite *, int, int, int),
    SetEntryAnimation(SceneSprite *, int, int),
    MoveWidgetToAbsolutePositionAlt(SceneSprite *, int, int, int, int),
    LoadTwoResources(u8 *), LoadCharacterGraphicsFile(int, u8 *, int, int),
    LoadScreenTilemap(BgLayer *, u8 *, int, int),
    LoadPaletteFileToBuffer(PaletteBuffer *, u8 *, int, int, int),
    PlayMotionWithCallback(SceneSprite *, int, SceneCallback);
int GetSpriteShapeSizeIndex(int);
}

/* The sub screen's BG1 x scroll, which the picture scroll advances. */
#define PICTURE_SCROLL (gScreens[SCREEN_SUB].bgScroll[1][0])

/* A building touched (MAIN_MENU_CALLBACK_SELECT): unless it is already
 * selected, selects it, highlights it, moves the cursor to it, loads its
 * zoom graphics into the sub screen's BG2 and starts the picture
 * scroll on sub BG1 (MAIN_MENU_CALLBACK_SCROLL_PICTURE, run as the
 * button's step). A selection made while the scroll is in its second half
 * waits in pendingSelection and speeds the scroll up. The sign slides in
 * again and then shows the building (MAIN_MENU_CALLBACK_SHOW_SIGN). */
extern "C" void SelectMainMenuBuilding(MainMenu *menu, SceneSprite *button) {
  if (gMainMenuSelection == button->id)
    return;
  ActivateButtonAndPlaySound(menu, button, 0, 0, 0);
  menu->previousSelection = gMainMenuSelection;
  gMainMenuSelection = button->id;
  for (int i = MAIN_MENU_BUTTON_HIGHLIGHT; i <= MAIN_MENU_BUTTON_HIGHLIGHT + MAIN_MENU_OPTIONS - 1; i++)
    SetEntryAnimation(&menu->buttons[i], 0, 0);
  SetEntryAnimation(&menu->buttons[gMainMenuSelection + MAIN_MENU_BUTTON_HIGHLIGHT], 0, 1);
  MoveWidgetToAbsolutePositionAlt(&menu->buttons[MAIN_MENU_BUTTON_CURSOR], button->x, button->y,
                  8, 4);
  SetEntryAnimation(&menu->buttons[MAIN_MENU_BUTTON_CURSOR], 0, gMainMenuSelection);
  LoadTwoResources(target_021e0f54);
  LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2,
                            target_021e0650[gMainMenuSelection], 0, 1);
  LoadScreenTilemap(&gSubBg2, target_021e0664[gMainMenuSelection], 0, 0);
  LoadPaletteFileToBuffer(gPalettes + GetSpriteShapeSizeIndex(GRAPHICS_SUB_ENGINE | GRAPHICS_BG),
                  target_021e0678[gMainMenuSelection], 0, 0, 64);
  if (!menu->pictureLoaded) {
    /* Not yet halfway: (re)start the scroll unless it is running. */
    menu->pictureLoaded = 0;
    if (!PICTURE_SCROLL) {
      SceneCallback action = gMainMenuCallbacks[MAIN_MENU_CALLBACK_SCROLL_PICTURE];
      action.adjust -= SCENE_CALLBACK_ADJUST;
      MAIN_MENU_SPRITE_STEP(button) = action;
      menu->pictureFrames = 0;
    }
  } else {
    /* Past halfway: finish the remaining distance (and 256 more) in 8
     * frames, then scroll again for the new selection. */
    menu->pendingSelection = gMainMenuSelection;
    int offset = MAIN_MENU_PICTURE_END - PICTURE_SCROLL;
    int diff = (int)offset + 256;
    menu->pictureSpeed = diff / 8;
  }
  SceneCallback end = gMainMenuCallbacks[MAIN_MENU_CALLBACK_SHOW_SIGN];
  end.adjust -= SCENE_CALLBACK_ADJUST;
  PlayMotionWithCallback(menu->sign, 0, end);
}
