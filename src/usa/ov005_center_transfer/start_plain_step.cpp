#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gCenterSteps[];
void SetCenterStep(CenterScene *, int, SceneCallback);
}

/* Starts the plain kind of step: `action` becomes requestStep and runs every
 * frame, except while a product is being loaded or the pack thread works,
 * until it clears itself. StartLinkStep and StartWifiStep also stop for
 * errors of the wireless link or of Nintendo WFC. */
extern "C" void StartPlainStep(CenterScene *scene, SceneCallback action) {
  SceneCallback step = gCenterSteps[81] /* RunPlainStep */;
  step.adjust -= SCENE_CALLBACK_ADJUST;
  SetCenterStep(scene, 1, step);
  scene->requestStep = action;
  scene->timer = 0;
}
