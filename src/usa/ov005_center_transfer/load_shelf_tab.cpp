#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kFinishShelfTabChange gCenterSteps2[1]  /* 021e67b0 */

/* Once the loader is idle, shows the shelf of the kind chosen and fades in
 * again. */
extern "C" void LoadShelfTab(CenterScene *scene) {
  if (CanRunStep(scene) && scene->saveIdle) {
    OpenShelf(scene, 0, scene->sending, scene->kindTab, -1);
    StartDisplayFade(&scene->fade, SCENE_FADE_IN, 8, 1, 1);
    SceneCallback done = kFinishShelfTabChange;
    done.adjust -= SCENE_CALLBACK_ADJUST;
    scene->fade.done = done;
    SetCenterStep(scene, 0, gNoCallback);
  }
}
