/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartCenterFadeIn ov005_02202800_usa_StartTransferPromptAnimation
#define StartDisplayFade target_02012198
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
void StartDisplayFade(SceneFade *, int mode, int frames, int, int);
}

/* Fades in the screens that were faded out, with the controls unlocked; `done`
 * runs at the end. */
extern "C" void StartCenterFadeIn(CenterScene *scene, SceneCallback done) {
  scene->root.flags &= ~SCENE_CONTROL_LOCKED;
  StartDisplayFade(&scene->fade, SCENE_FADE_IN, 16, 1, 1);
  SceneCallback action = done;
  action.adjust -= SCENE_CALLBACK_ADJUST;
  scene->fade.done = action;
}
