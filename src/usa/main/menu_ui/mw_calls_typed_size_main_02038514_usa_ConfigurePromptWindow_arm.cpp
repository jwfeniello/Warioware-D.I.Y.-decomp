/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowPromptSingleA main_02038514_usa_ConfigurePromptWindow
#define gNoCallback target_020bfc00
#define G2_GetBG1CharPtr target_02091228
#define DrawPromptWindowText target_02037ebc
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define gFont target_021a0a38
#define gSceneSteps target_020c1478
/* NAMES END */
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

// Opens the single-button window with button 5 (SCENE_STEP_OPEN_SINGLE_A)
// and no promptControl: stores the callbacks, draws promptMessage into the
// window's BG1 characters, shows the prompt list, starts the opening step
// and plays openSound.
extern "C" void
ShowPromptSingleA(SceneBase *scene, SceneCallback onClose,
                               SceneCallback onOpen) {
  scene->promptControl = 0;
  scene->onClose = onClose;
  scene->onOpen = onOpen;
  scene->confirmFirst = gNoCallback;
  u8 *characters = G2_GetBG1CharPtr() + CANVAS_TILE_BYTES_4BPP * scene->textFirstTile;
  int message = scene->promptMessage;
  if (message)
    DrawPromptWindowText(scene->textTop, scene->textWidth,
                         scene->textHeight, message, characters,
                         gFont, scene->textBackground);
  SetControlVisibility(&scene->promptList, 1);
  scene->promptList.timer = 0;
  SceneCallback opening = gSceneSteps[SCENE_STEP_OPEN_SINGLE_A];
  opening.adjust -= SCENE_CALLBACK_ADJUST;
  scene->promptList.step = opening;
  PlaySoundEffect(scene->sounds[0], scene->openSound);
}
