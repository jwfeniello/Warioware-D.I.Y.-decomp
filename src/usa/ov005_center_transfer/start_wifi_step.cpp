#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gCenterSteps[];
void SetCenterStep(CenterScene *, int, SceneCallback);
}

/* Starts a step of Nintendo WFC: `action` becomes requestStep and runs every
 * frame, except while a product is being loaded or packed, the worker changes
 * its level or an error is pending, until it clears itself. */
extern "C" void StartWifiStep(CenterScene *scene, SceneCallback action) {
  SceneCallback step = gCenterSteps[84] /* RunWifiStep */;
  step.adjust -= SCENE_CALLBACK_ADJUST;
  SetCenterStep(scene, 1, step);
  scene->requestStep = action;
  scene->timer = 0;
}
