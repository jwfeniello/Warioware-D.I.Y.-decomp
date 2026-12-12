/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenPromptChoice2Window main_02036574_usa_OpenPromptWindow
#define SetControlVisibility target_0200ea20
#define SetCircleWindow target_02037f5c
#define SetEntryAnimation target_02011960
#define NNS_G2dMapScrToCharText target_0208b14c
/* NAMES END */
#include "wwdiy/scene.h"
typedef unsigned char u8;
// The prompt callbacks are C++ pointers to members of the receiver that
// take the prompt list; SceneCallback keeps them as plain words.
class PromptReceiver;
typedef void (PromptReceiver::*PromptCallback)(SceneList *);
#define PROMPT_CALLBACK(field) (*(PromptCallback *)&(field))
#define PROMPT_RECEIVER(scene) ((PromptReceiver *)(scene)->receiver)
extern "C" {
extern PromptCallback gSceneNoCallback;
// (scene, size, x, y, width, height, layer, tiles): draws the window into
// `layer` at `size` steps of its opening; nonzero once it is fully open.
int SetCircleWindow(SceneBase *, int, int, int, int, int, BgLayer *, void *);
void SetControlVisibility(void *, int);
// (screen, width, height, left, top, screen width, first character,
// palette): maps the text's characters into a BG screen.
void NNS_G2dMapScrToCharText(void *, int, int, int, int, int, int, int);
void SetEntryAnimation(SceneSprite *, int, int);
}

// Opens the prompt window one step a frame (SetCircleWindow with the prompt
// list's frame count). Once it is fully open: calls onOpen, maps the text
// into the window, shows promptControl, stops the step and shows choice
// buttons 1 and 2 near its bottom edge (SCENE_STEP_OPEN_CHOICE_2).
extern "C" void OpenPromptChoice2Window(SceneBase *scene) {
  BgLayer *layer = &gMainBg1;
  if (SetCircleWindow(scene, (scene->promptList.timer >> 12) + 1,
                      scene->promptX, scene->promptY,
                      scene->promptWidth,
                      scene->promptHeight, layer,
                      scene->promptTiles)) {
    if (PROMPT_CALLBACK(scene->onOpen))
      (PROMPT_RECEIVER(scene)->*PROMPT_CALLBACK(scene->onOpen))(&scene->promptList);
    NNS_G2dMapScrToCharText(layer->cells, scene->textWidth,
                    scene->textHeight,
                    scene->textX, scene->textY, PROMPT_SCREEN_WIDTH,
                    scene->textFirstTile, PROMPT_TEXT_PALETTE);
    if (scene->promptControl)
      SetControlVisibility(scene->promptControl, 1);
    PROMPT_CALLBACK(scene->promptList.step) = gSceneNoCallback;
    SetEntryAnimation(&scene->promptButtons[PROMPT_CHOICE_FIRST], 0, 0);
    SetEntryAnimation(&scene->promptButtons[PROMPT_CHOICE_SECOND], 0, 0);
    SetControlVisibility(&scene->promptButtons[PROMPT_CHOICE_FIRST], 1);
    SetControlVisibility(&scene->promptButtons[PROMPT_CHOICE_SECOND], 1);
    short bottom =
        ((scene->promptY + scene->promptHeight) * 8) - PROMPT_BUTTON_RISE;
    scene->promptButtons[PROMPT_CHOICE_FIRST].y = bottom;
    scene->promptButtons[PROMPT_CHOICE_SECOND].y = bottom;
  }
}
