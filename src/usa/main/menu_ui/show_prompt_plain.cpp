#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gNoCallback;
u8 *G2_GetBG1CharPtr();
// (top, width, height, message, characters, font, background): draws a
// message into BG1 characters.
void DrawPromptWindowText(int, int, int, int, u8 *, u8 *, int);
void SetControlVisibility(void *, int), PlaySoundEffect(void *, int);
}

// Opens the window without buttons (SCENE_STEP_OPEN_PLAIN) with `control`
// as promptControl and no onOpen; otherwise the same as
// ConfigurePromptWindow_02038514.
extern "C" void
ShowPromptPlain(SceneBase *scene, void *control,
                               SceneCallback onClose) {
  scene->promptControl = control;
  scene->onClose = onClose;
  scene->onOpen = gNoCallback;
  scene->confirmFirst = gNoCallback;
  u8 *characters = G2_GetBG1CharPtr() + CANVAS_TILE_BYTES_4BPP * scene->textFirstTile;
  int message = scene->promptMessage;
  if (message)
    DrawPromptWindowText(scene->textTop, scene->textWidth,
                         scene->textHeight, message, characters,
                         gFont, scene->textBackground);
  SetControlVisibility(&scene->promptList, 1);
  scene->promptList.timer = 0;
  SceneCallback opening = gSceneSteps[SCENE_STEP_OPEN_PLAIN];
  opening.adjust -= SCENE_CALLBACK_ADJUST;
  scene->promptList.step = opening;
  PlaySoundEffect(scene->sounds[0], scene->openSound);
}
