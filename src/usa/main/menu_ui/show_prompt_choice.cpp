#include "wwdiy/menu_ui.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_lib_nitro.h"
#include "wwdiy/decls/main_system.h"
typedef unsigned char u8;
extern "C" {
// (top, width, height, message, characters, font, background): draws a
}

// Opens a choice window (buttons 2-4) with the given opening step: stores
// `control` as promptControl and the callbacks, sets closeSound to
// MENU_PROMPT_CLOSE_SOUND, draws promptMessage into the window's BG1
// characters, shows the prompt list, starts `opening`, plays openSound and
// unlocks the three choice buttons.
extern "C" void ShowPromptChoice(
    SceneBase *scene, SceneCallback opening, void *control,
    SceneCallback onFirst, SceneCallback onSecond,
    SceneCallback onThird, SceneCallback onOpen,
    SceneCallback confirmFirst, SceneCallback confirmOther) {
  scene->promptControl = control;
  scene->onFirst = onFirst;
  scene->onSecond = onSecond;
  scene->onThird = onThird;
  scene->onOpen = onOpen;
  scene->confirmFirst = confirmFirst;
  scene->confirmOther = confirmOther;
  scene->closeSound = MENU_PROMPT_CLOSE_SOUND;
  u8 *characters = G2_GetBG1CharPtr() + CANVAS_TILE_BYTES_4BPP * scene->textFirstTile;
  int message = scene->promptMessage;
  if (message)
    DrawPromptWindowText(scene->textTop, scene->textWidth,
                         scene->textHeight, message, characters,
                         gFont, scene->textBackground);
  SetControlVisibility(&scene->promptList, 1);
  scene->promptList.timer = 0;
  scene->promptList.step = opening;
  PlaySoundEffect(scene->sounds[0], scene->openSound);
  scene->promptButtons[PROMPT_CHOICE_FIRST].flags &= ~SCENE_CONTROL_LOCKED;
  scene->promptButtons[PROMPT_CHOICE_SECOND].flags &= ~SCENE_CONTROL_LOCKED;
  scene->promptButtons[PROMPT_CHOICE_THIRD].flags &= ~SCENE_CONTROL_LOCKED;
}
