/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartCenterFadeOut ov005_0220276c_usa_ConfigureTransferTransition
#define StartDisplayFade target_02012198
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" void StartDisplayFade(SceneFade *, int mode, int frames, int, int);

/* Fades out the sub screen and/or the main (touch) screen; `done` runs when
 * they are dark. `slow` starts it 8 frames later, probably. */
extern "C" void StartCenterFadeOut(CenterScene *scene, SceneCallback done, int slow, unsigned char sub,
                                            unsigned char main) {
  scene->fade.engines = (sub ? GRAPHICS_SUB_ENGINE : 0) | (main ? GRAPHICS_MAIN_ENGINE : 0);
  StartDisplayFade(&scene->fade, SCENE_FADE_OUT, 16, slow ? 8 : 1, 1);
  SceneCallback action = done;
  action.adjust -= SCENE_CALLBACK_ADJUST;
  scene->fade.done = action;
}
