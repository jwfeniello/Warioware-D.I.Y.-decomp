/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChoosePromptSingle main_02036164_usa_DismissPromptWindow
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define FillTilemapRange target_02008e20
#define DrawTiledWindow target_0200910c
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
void PlaySoundEffect(u8 *, int), FillTilemapRange(BgLayer *, int),
    DrawTiledWindow(BgLayer *, int, int, int, int, void *);
}

// Probably the press handler of the single-button windows (button 5 or 6):
// hides the buttons and promptControl, clears BG1 and redraws the bare window
// (without its text), calls confirmFirst, and starts closing the window
// (SCENE_STEP_CLOSE_SINGLE); plays sound PROMPT_SOUND_CHOSEN, then
// closeSound.
extern "C" void ChoosePromptSingle(SceneBase *scene) {
  BgLayer *layer;
  int x;
  int y;
  int width;
  int height;
  void *tiles;
  SetControlVisibility(&scene->promptButtons[PROMPT_SINGLE_A], 0);
  SetControlVisibility(&scene->promptButtons[PROMPT_SINGLE_B], 0);
  if (scene->promptControl)
    SetControlVisibility(scene->promptControl, 0);
  layer = &gMainBg1;
  height = scene->promptHeight;
  tiles = scene->promptTiles;
  y = scene->promptY;
  width = scene->promptWidth;
  x = scene->promptX;
  FillTilemapRange(layer, 0);
  if (width && height)
    DrawTiledWindow(layer, x, y, width, height, tiles);
  if (PROMPT_CALLBACK(scene->confirmFirst))
    (PROMPT_RECEIVER(scene)->*PROMPT_CALLBACK(scene->confirmFirst))(&scene->promptList);
  scene->promptList.timer = 0;
  SceneCallback next = gSceneSteps[SCENE_STEP_CLOSE_SINGLE];
  next.adjust -= SCENE_CALLBACK_ADJUST;
  scene->promptList.step = next;
  PlaySoundEffect(scene->sounds[0], PROMPT_SOUND_CHOSEN);
  PlaySoundEffect(scene->sounds[0], scene->closeSound);
}
