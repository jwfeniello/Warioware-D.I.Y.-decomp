#include "wwdiy/company.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_system.h"
typedef unsigned char u8;

/* The scene's virtual base (resourceVtable's class) lies at the offset in
 * vtable[-3]; its word at +0x20 is probably the scene time in frames. */
#define VIRTUAL_BASE_TIME 0x20
#define SCENE_TIME(scene) \
  (*(int *)((signed char *)(scene) + *(int *)(*(int *)(scene) + -0xc) + VIRTUAL_BASE_TIME))
/* The board animation runs from -BOARD_CLOSE_FRAMES: it closes, then opens. */
#define BOARD_CLOSE_FRAMES 18

extern u8 gSound[];   /* probably the menu music player */

/* The problem room's Start button (problemSprites[4]), once: notes the
 * time (pageStartTime) and starts the board animation; at 20 and 80
 * frames AnimateMenuPageTransition plays the problem's sound and opens the
 * technique's game. */
void PressProblemStart(CompanyScene *scene, CompanySprite *button)
{
  if (scene->pageStartTime == 0) {
    ShowButtonStateAndPlaySound(scene, button, '\0', 1, 0);
    scene->pageStartTime = SCENE_TIME(scene);
    scene->pageFrame = -BOARD_CLOSE_FRAMES;
    StopMusic((u8 *)gSound, COMPANY_MUSIC_FADE_FRAMES);
  }
  return;
}
