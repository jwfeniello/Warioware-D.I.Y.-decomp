#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/ov005_center_transfer.h"
extern "C" {
extern SceneCallback gCenterSteps[];
}

/* Starts a step of the wireless exchange: `action` becomes requestStep and
 * runs every frame, except while a product is being loaded or packed or the
 * link has failed (WatchLinkErrors then shows the error), until it clears
 * itself; then the window closes. */
extern "C" void StartLinkStep(CenterScene *scene, SceneCallback action) {
  SceneCallback step = gCenterSteps[89] /* RunLinkStep */;
  step.adjust -= SCENE_CALLBACK_ADJUST;
  SetCenterStep(scene, 1, step);
  scene->requestStep = action;
  scene->timer = 0;
}
