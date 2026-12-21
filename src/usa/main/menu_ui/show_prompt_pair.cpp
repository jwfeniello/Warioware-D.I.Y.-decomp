#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
extern "C" {
u8 *G2_GetBG1CharPtr();
// (top, width, height, message, characters, font, background): draws a
// message into BG1 characters.
void DrawPromptWindowText(int, int, int, int, u8 *, u8 *, int);
void SetControlVisibility(void *, int), PlaySoundEffect(void *, int);
}

// Opens the pair window (buttons 0 and 1): stores `control` as
// promptControl and the callbacks (`confirm` is used for both buttons),
// draws promptMessage into the window's BG1 characters, shows the prompt
// list, starts SCENE_STEP_OPEN_PAIR and plays openSound. The second button
// shows animation 0.
extern "C" void ShowPromptPair(
    SceneBase *scene, void *control, SceneCallback onFirst,
    SceneCallback onSecond, SceneCallback onOpen,
    SceneCallback confirm) {
  scene->promptControl = control;
  scene->onFirst = onFirst;
  scene->onSecond = onSecond;
  scene->onOpen = onOpen;
  scene->confirmFirst = confirm;
  scene->confirmOther = confirm;
  u8 *characters = G2_GetBG1CharPtr() + CANVAS_TILE_BYTES_4BPP * scene->textFirstTile;
  int message = scene->promptMessage;
  if (message)
    DrawPromptWindowText(scene->textTop, scene->textWidth,
                         scene->textHeight, message, characters,
                         gFont, scene->textBackground);
  SetControlVisibility(&scene->promptList, 1);
  scene->promptList.timer = 0;
  SceneCallback opening = gSceneSteps[SCENE_STEP_OPEN_PAIR];
  opening.adjust -= SCENE_CALLBACK_ADJUST;
  scene->promptList.step = opening;
  PlaySoundEffect(scene->sounds[0], scene->openSound);
  scene->promptButtons[PROMPT_PAIR_SECOND].id = 0;
}
