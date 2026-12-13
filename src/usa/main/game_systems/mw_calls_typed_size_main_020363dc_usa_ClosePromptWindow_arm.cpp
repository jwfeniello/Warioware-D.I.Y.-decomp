/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClosePromptPairFirst main_020363dc_usa_ClosePromptWindow
#define SetCircleWindow target_02037f5c
#define SetControlVisibility target_0200ea20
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
}

// Closes the prompt window one step a frame (SetCircleWindow with fewer steps
// each frame); after the last it hides the prompt list, stops its step and
// calls onFirst (SCENE_STEP_CLOSE_PAIR_FIRST: the pair window's first
// button).
extern "C" void ClosePromptPairFirst(SceneBase *scene) {
  int width, height;
  BgLayer *layer = &gMainBg1;
  int frame = (scene->promptList.timer >> 12) + 1;
  height = scene->promptHeight;
  width = scene->promptWidth;
  int y = scene->promptY;
  int x = scene->promptX;
  void *tiles = scene->promptTiles;
  int largest = width >= height ? width : height;
  int steps = largest / 2;
  SetCircleWindow(scene, steps - frame, x, y, width, height, layer, tiles);
  if (frame - 1 == steps) {
    SetControlVisibility(&scene->promptList, 0);
    PROMPT_CALLBACK(scene->promptList.step) = gSceneNoCallback;
    if (PROMPT_CALLBACK(scene->onFirst))
      (PROMPT_RECEIVER(scene)->*PROMPT_CALLBACK(scene->onFirst))(&scene->promptList);
  }
}
