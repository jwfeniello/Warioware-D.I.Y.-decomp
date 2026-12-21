#include "wwdiy/main_menu.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

void SetSpriteAnimationIndex();
void PlayMotionWithCallback();
extern SceneCallback gNoCallback;
extern short gMainMenuSignAnimations[];
extern s32 gMainMenuSelection;
void DrawMainMenuDescription();

/* Runs when the sign has slid in (MAIN_MENU_CALLBACK_SHOW_SIGN): shows the
 * building on the sign (the selection, or while a selection is pending the
 * one before it) and draws its description. */
void ShowMainMenuSign(MainMenu *menu)
{
  s32 option;
  if (menu->pendingSelection == MAIN_MENU_NO_SELECTION)
  {
    option = gMainMenuSelection;
  }
  else
  {
    option = menu->previousSelection;
  }
  PlayMotionWithCallback(menu->sign, 1, gNoCallback);
  SetSpriteAnimationIndex(menu->sign[0].image, gMainMenuSignAnimations[option]);
  DrawMainMenuDescription(menu);
}
